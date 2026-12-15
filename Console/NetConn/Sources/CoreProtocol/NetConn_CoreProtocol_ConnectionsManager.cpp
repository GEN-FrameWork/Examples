/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CoreProtocol_ConnectionsManager.cpp
* 
* @class      NETCONN_COREPROTOCOL_CONNECTIONSMANAGER
* @brief      Net Connection Core Protocol Connections Manager class (DIOCoreProtocol example)
* @ingroup    EXAMPLES
* 
* @copyright  EndoraSoft. All rights reserved.
* 
* @cond
* Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
* documentation files(the "Software"), to deal in the Software without restriction, including without limitation
* the rights to use, copy, modify, merge, publish, distribute, sublicense, and/ or sell copies of the Software,
* and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
* 
* The above copyright notice and this permission notice shall be included in all copies or substantial portions of
* the Software.
* 
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
* THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
* @endcond
* 
* --------------------------------------------------------------------------------------------------------------------*/

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"
#include "XTranslation.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "NetConn_CoreProtocol_ConnectionsManager.h"

#include "XFactory.h"
#include "XPublisher.h"
#include "XRand.h"
#include "XSleep.h"

#include "DIOFactory.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamUARTConfig.h"
#include "DIOStream.h"

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "CipherCredentialsLoader.h"
#endif

#include "XFile.h"
#include "XPath.h"
#include "XPathsManager.h"
#include "XBuffer.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Serialization.h"
#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"
#include "DIOCoreProtocol_ConnectionsManager.h"

#include "NetConn_CoreProtocol_RegisterData.h"

#include "NetConn.h"
#include "NetConn_TranslateID.h"
#include "NetConn_CFG.h"
#include "NetConn_AgentState.h"
#include "NetConn_TestUpdateClass.h"

#include "HashSHA2.h"



#ifdef DIO_STREAMTLS_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CoreProtocol_LoadFileBuffer(XCHAR* relativeorabsolute, XBUFFER& out)
* @brief      Load a PEM/binary file from ROOT assets or an absolute path into out.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool NETCONN_CoreProtocol_LoadFileBuffer(XCHAR* relativeorabsolute, XBUFFER& out)
{
  if(!relativeorabsolute || !relativeorabsolute[0])
    {
      return false;
    }

  out.Empty();

  XPATH xpath;
  bool  absolute = false;

  // Absolute Windows (C:\...) or POSIX (/...) paths skip ROOT assets prefix.
  if((relativeorabsolute[0] == _C('/')) || (relativeorabsolute[0] == _C('\\')))
    {
      absolute = true;
    }
   else if(relativeorabsolute[1] == _C(':'))
    {
      absolute = true;
    }

  if(absolute)
    {
      xpath = relativeorabsolute;
    }
   else
    {
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpath);
      xpath.Slash_Add();
      xpath += relativeorabsolute;
    }

  XFILE* file = GEN_XFACTORY.Create_File();
  if(!file)
    {
      return false;
    }

  bool status = false;

  if(file->Open(xpath, true))
    {
      XDWORD size = (XDWORD)file->GetSize();
      if(size && out.Resize(size))
        {
          status = file->Read(out.Get(), size);
        }

      file->Close();
    }

  GEN_XFACTORY.Delete_File(file);

  if(!status)
    {
      out.Empty();
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CoreProtocol_ApplyLocalCredentials(DIOSTREAMTLSCONFIG* config, XCHAR* certificatepath, XCHAR* privatekeypath, XCHAR* password)
* @brief      Load a PEM certificate/private key pair into local TLS credentials.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool NETCONN_CoreProtocol_ApplyLocalCredentials(DIOSTREAMTLSCONFIG* config, XCHAR* certificatepath, XCHAR* privatekeypath, XCHAR* password, bool validateserverleaf)
{
  XBUFFER certdata;
  XBUFFER keydata;

  if(!config || !certificatepath || !certificatepath[0] || !privatekeypath || !privatekeypath[0])
    {
      return false;
    }

  if(!NETCONN_CoreProtocol_LoadFileBuffer(certificatepath, certdata) ||
     !NETCONN_CoreProtocol_LoadFileBuffer(privatekeypath, keydata))
    {
      return false;
    }

  XVECTOR<XBUFFER*> certificatechain;
  CIPHERKEY*        privatekey = NULL;

  if(!CIPHERCREDENTIALSLOADER::Credentials_Load(certdata, keydata, password, certificatechain, privatekey))
    {
      return false;
    }

  bool status = true;

  for(XDWORD c=0; c<certificatechain.GetSize(); c++)
    {
      XBUFFER* certificate = certificatechain.Get(c);
      if(!certificate || !config->LocalCertificate_Add((*certificate)))
        {
          status = false;
          break;
        }
    }

  if(status)
    {
      status = config->SetLocalPrivateKey(privatekey);
    }

  CIPHERCREDENTIALSLOADER::Certificates_Delete(certificatechain);
  CIPHERCREDENTIALSLOADER::PrivateKey_Delete(privatekey);

  if(!status || !config->HasLocalCredentials())
    {
      return false;
    }

  // LocalCredentials_Validate() enforces serverAuth leaf policy; skip for mTLS client leaves.
  if(validateserverleaf && !config->LocalCredentials_Validate())
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CoreProtocol_ApplyTrustedRoots(DIOSTREAMTLSCONFIG* config, XCHAR* trustedrootpath, bool forclientauth)
* @brief      Load CA PEM into trusted roots (server verify) or client-trusted roots (mTLS).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool NETCONN_CoreProtocol_ApplyTrustedRoots(DIOSTREAMTLSCONFIG* config, XCHAR* trustedrootpath, bool forclientauth)
{
  if(!config || !trustedrootpath || !trustedrootpath[0])
    {
      return false;
    }

  XBUFFER rootdata;
  if(!NETCONN_CoreProtocol_LoadFileBuffer(trustedrootpath, rootdata))
    {
      return false;
    }

  XVECTOR<XBUFFER*> roots;
  if(!CIPHERCREDENTIALSLOADER::Certificates_Load(rootdata, roots))
    {
      return false;
    }

  bool status = true;
  for(XDWORD c=0; c<roots.GetSize(); c++)
    {
      XBUFFER* root = roots.Get(c);
      if(!root)
        {
          status = false;
          break;
        }

      if(forclientauth)
        {
          if(!config->ClientTrustedRoot_Add((*root)))
            {
              status = false;
              break;
            }
        }
       else
        {
          if(!config->TrustedRoot_Add((*root)))
            {
              status = false;
              break;
            }
        }
    }

  CIPHERCREDENTIALSLOADER::Certificates_Delete(roots);
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CoreProtocol_ApplyTLSCredentials(DIOSTREAMTLSCONFIG* config, bool isserver, bool mtls)
* @brief      Load certificate/private key/trusted root from [coreprotocol] into the TLS config.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool NETCONN_CoreProtocol_ApplyTLSCredentials(DIOSTREAMTLSCONFIG* config, bool isserver, bool mtls)
{
  if(!config)
    {
      return false;
    }

  XSTRING* certificatepath       = APPFLOW_CFG.CoreProtocol_GetCertificate();
  XSTRING* privatekeypath        = APPFLOW_CFG.CoreProtocol_GetPrivateKey();
  XSTRING* password              = APPFLOW_CFG.CoreProtocol_GetPrivateKeyPassword();
  XSTRING* trustedrootpath       = APPFLOW_CFG.CoreProtocol_GetTrustedRoot();
  XSTRING* clientcertificatepath = APPFLOW_CFG.CoreProtocol_GetClientCertificate();
  XSTRING* clientprivatekeypath  = APPFLOW_CFG.CoreProtocol_GetClientPrivateKey();
  XCHAR*   passwordcstr          = (password && !password->IsEmpty())?password->Get():NULL;

  if(isserver)
    {
      if(!certificatepath || !privatekeypath ||
         !NETCONN_CoreProtocol_ApplyLocalCredentials(config, certificatepath->Get(), privatekeypath->Get(), passwordcstr, true))
        {
          return false;
        }

      if(mtls)
        {
          if(!trustedrootpath || trustedrootpath->IsEmpty() ||
             !NETCONN_CoreProtocol_ApplyTrustedRoots(config, trustedrootpath->Get(), true))
            {
              return false;
            }

          config->SetClientAuthenticationMode(DIOSTREAMTLS_CLIENTAUTHENTICATION_MODE_REQUIRED);
        }

      return true;
    }

  if(trustedrootpath && !trustedrootpath->IsEmpty())
    {
      if(!NETCONN_CoreProtocol_ApplyTrustedRoots(config, trustedrootpath->Get(), false))
        {
          return false;
        }
    }

  if(mtls)
    {
      if(!clientcertificatepath || !clientprivatekeypath ||
         !NETCONN_CoreProtocol_ApplyLocalCredentials(config, clientcertificatepath->Get(), clientprivatekeypath->Get(), passwordcstr, false))
        {
          return false;
        }
    }

  if(config->GetRemoteURL() && !config->GetRemoteURL()->IsEmpty())
    {
      config->GetServerName()->Set(config->GetRemoteURL()->Get());
    }

  return true;
}
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::NETCONN_COREPROTOCOL_CONNECTIONSMANAGER()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::NETCONN_COREPROTOCOL_CONNECTIONSMANAGER() 
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::~NETCONN_COREPROTOCOL_CONNECTIONSMANAGER()
* @brief      Destructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::~NETCONN_COREPROTOCOL_CONNECTIONSMANAGER()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Ini(bool isserver)
* @brief      Ini.
* @ingroup    EXAMPLES
*
* @param[in]  isserver : true when the connection manager works as server; false when it works as client.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Ini(bool isserver)
{  
  bool status = false;

  // ------------------------------------------------------------------------------------------------------

  protocolCFG.SetIsServer(isserver);

  DIOCOREPROTOCOL_SERIALIZATIONFORMAT serializationformat = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;

  if(APPFLOW_CFG.CoreProtocol_GetSerializationFormat())
    {
      DIOCOREPROTOCOL_SERIALIZATION::FormatFromString((*APPFLOW_CFG.CoreProtocol_GetSerializationFormat()), serializationformat);
    }

  protocolCFG.SetSerializationFormat(serializationformat);

  DIOCOREPROTOCOL_AUTHENTICATIONMODE authmode = DIOCOREPROTOCOL_AUTHENTICATIONMODE_NONE;
  if(APPFLOW_CFG.CoreProtocol_GetAuthMode())
    {
      XSTRING* authmodestr = APPFLOW_CFG.CoreProtocol_GetAuthMode();
      if(!authmodestr->Compare(NL("mtls"), true))
        {
          authmode = DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS;
        }
       else if(!authmodestr->Compare(NL("challenge"), true))
        {
          authmode = DIOCOREPROTOCOL_AUTHENTICATIONMODE_CHALLENGE;
        }
    }

  if((authmode == DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS) && !APPFLOW_CFG.CoreProtocol_IsTLS())
    {
      return false;
    }

  protocolCFG.SetAuthenticationMode(authmode);

  // Header compression is unused: framing needs a self-delimiting serialization root.
  protocolCFG.SetIsCompressHeader(false);
  protocolCFG.SetIsCompressContent(true);

  protocolCFG.SetTimeOutNoResponse(30);
  protocolCFG.SetTimeToEliminateConnectionDisconnect(1);

  // ------------------------------------------------------------------------------------------------------

  if(!APPFLOW_CFG.CoreProtocol_GetTransportType()->Compare(NL("TCPIP"), true))
    {
      DIOSTREAMTCPIPCONFIG*  diostreamTCPIPCFG = NULL;
      DIOSTREAM*             diostreamTCPIP    = NULL;
  
      #ifdef DIO_STREAMTLS_ACTIVE
      if(APPFLOW_CFG.CoreProtocol_IsTLS())
        {
          DIOSTREAMTLSCONFIG* diostreamTLSCFG = GEN_NEW DIOSTREAMTLSCONFIG();
          if(!diostreamTLSCFG)
            {
              return false;
            }

          // Server: accept many TLS clients via SERVERMULTISOCKET. Client: single TLS socket.
          diostreamTLSCFG->SetMode(isserver?DIOSTREAMMODE_SERVERMULTISOCKET:DIOSTREAMMODE_CLIENT);
          diostreamTLSCFG->SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3);
          diostreamTLSCFG->SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3);
          diostreamTLSCFG->CipherSuites_AddRecommendedProfile();
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519);

          // Required by LocalCredentials_Validate() and CertificateVerify (same set as APPFLOWWEBSERVER).
          diostreamTLSCFG->SignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_RSA_PSS_RSAE_SHA256);
          diostreamTLSCFG->SignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ED25519);
          diostreamTLSCFG->SignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ECDSA_SECP256R1_SHA256);
          diostreamTLSCFG->SignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ECDSA_SECP384R1_SHA384);
          diostreamTLSCFG->SignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ECDSA_SECP521R1_SHA512);
          diostreamTLSCFG->CertificateSignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_RSA_PSS_RSAE_SHA256);
          diostreamTLSCFG->CertificateSignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_RSA_PKCS1_SHA256);
          diostreamTLSCFG->CertificateSignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ED25519);
          diostreamTLSCFG->CertificateSignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ECDSA_SECP256R1_SHA256);
          diostreamTLSCFG->CertificateSignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ECDSA_SECP384R1_SHA384);
          diostreamTLSCFG->CertificateSignatureScheme_Add(DIOSTREAMTLS_MSG_SIGNATURESCHEME_ECDSA_SECP521R1_SHA512);

          diostreamTLSCFG->SetFromString(APPFLOW_CFG.CoreProtocol_GetTransportConfig()->Get());
          if(isserver)
            {
              diostreamTLSCFG->GetRemoteURL()->Set(_L(""));
            }

          if(!NETCONN_CoreProtocol_ApplyTLSCredentials(diostreamTLSCFG, isserver, authmode == DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS))
            {
              GEN_DELETE diostreamTLSCFG;
              return false;
            }

          diostreamTCPIP = GEN_DIOFACTORY.CreateStreamIO(diostreamTLSCFG);
          if(!diostreamTCPIP)
            {
              GEN_DELETE diostreamTLSCFG;
              return false;
            }

          if(!DIOStream_Add(diostreamTLSCFG, diostreamTCPIP))
            {
              GEN_DELETE diostreamTLSCFG;
              GEN_DELETE diostreamTCPIP;
              return false;
            }

        }
       else
      #endif
        {
      diostreamTCPIPCFG = GEN_NEW DIOSTREAMTCPIPCONFIG();
      if(!diostreamTCPIPCFG)
        {
          return false;
        }

      diostreamTCPIPCFG->SetMode(isserver?DIOSTREAMMODE_SERVERMULTISOCKET:DIOSTREAMMODE_CLIENT);
  
      diostreamTCPIPCFG->SetFromString(APPFLOW_CFG.CoreProtocol_GetTransportConfig()->Get());
      if(isserver) diostreamTCPIPCFG->GetRemoteURL()->Set(_L("")); 

      diostreamTCPIP = GEN_DIOFACTORY.CreateStreamIO(diostreamTCPIPCFG);
      if(!diostreamTCPIP) 
        {
          delete diostreamTCPIPCFG;
          return false;
        }

      if(!DIOStream_Add(diostreamTCPIPCFG, diostreamTCPIP))
        {
          delete diostreamTCPIPCFG;
          delete diostreamTCPIP;

          return false;
        }
        }
    }
  
  // ------------------------------------------------------------------------------------------------------

  if(!APPFLOW_CFG.CoreProtocol_GetTransportType()->Compare(NL("SERIAL"), true))
    {
      protocolCFG.SetIsEncapsulatedBase64(true);

      protocolCFG.BusMode_Activate(true);

      DIOSTREAMUARTCONFIG*  diostreamUARTCFG = NULL;
      DIOSTREAM*            diostreamUART    = NULL;
  
      diostreamUARTCFG = GEN_NEW DIOSTREAMUARTCONFIG();
      if(!diostreamUARTCFG)
        {
          return false;
        }

      diostreamUARTCFG->SetMode(isserver?DIOSTREAMMODE_SERVER:DIOSTREAMMODE_CLIENT);

      //XSYSTEM_PLATFORM platform = GEN_XSYSTEM.GetPlatform();
      //diostreamUARTCFG->SetFromString(NL("COM3,9600,8,N,1,NONE"));        
      //diostreamUARTCFG->SetFromString(NL("/dev/ttyUSB0,9600,8,N,1,NONE"));  
        
      diostreamUARTCFG->SetFromString(APPFLOW_CFG.CoreProtocol_GetTransportConfig()->Get());

      diostreamUART = GEN_DIOFACTORY.CreateStreamIO(diostreamUARTCFG);
      if(!diostreamUART) 
        {
          delete diostreamUARTCFG;
          return false;
        }

      if(!DIOStream_Add(diostreamUARTCFG, diostreamUART))
        {
          delete diostreamUARTCFG;
          delete diostreamUART;

          return false;
        }
    }
  
  // ------------------------------------------------------------------------------------------------------

  status = DIOCOREPROTOCOL_CONNECTIONSMANAGER::Ini(); 

  // ------------------------------------------------------------------------------------------------------

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::End()
* @brief      End.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::End()
{
  bool status =  false;

  status = DIOCOREPROTOCOL_CONNECTIONSMANAGER::End();

  DIOStream_DeleteAll();
    
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCOREPROTOCOL* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::CreateProtocol(DIOCOREPROTOCOL_CONNECTION* connection, DIOSTREAM* diostream)
* @brief      Creates a protocol instance.
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection value used by the operation.
* @param[in]  diostream : Stream used by the protocol.
*
* @return     DIOCOREPROTOCOL* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::CreateProtocol(DIOCOREPROTOCOL_CONNECTION* connection, DIOSTREAM* diostream)
{
  DIOCOREPROTOCOL* protocol = GEN_NEW DIOCOREPROTOCOL(&protocolCFG, diostream);
  
  if(!protocol)
    {
      return NULL;
    }

  protocol->Commands_Add(NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION, NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_GETVERSION, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_BOTH);
  protocol->Commands_Add(NETCONN_COREPROTOCOL_COMMAND_TYPE_OTHERCOMMAND , NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_OTHERCOMMAND , DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT);

  NETCONN_COREPROTOCOL_REGISTERDATA* registerdata = NETCONN_COREPROTOCOL_REGISTERDATA::GetFromConnection(connection);
  if(registerdata)
    {   
      protocol->UpdateClass_Add(NL("agentstate"), registerdata->GetAgentState(), true, 180);
      protocol->UpdateClass_Add(NL("testupdateclass"), registerdata->GetTestUpdateClass(), true, 0, DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE);
    }

  return protocol;  
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GenerateAuthenticationResponse(XBUFFER& autentication_challange, XBUFFER& autentication_response)
* @brief      NetConn shared authentication function F (SHA-256(challenge || label)).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GenerateAuthenticationResponse(XBUFFER& autentication_challange, XBUFFER& autentication_response)
{
  static const XBYTE label[] = { 'N','E','T','C','O','N','N','-','C','O','R','E','P','R','O','T','O','C','O','L','-','F' };

  autentication_response.Empty();

  if(autentication_challange.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE)
    {
      return false;
    }

  XBUFFER input;
  if(!input.Add(autentication_challange) || !input.Add((XBYTE*)label, sizeof(label)))
    {
      return false;
    }

  HASHSHA2 sha2(HASHSHA2TYPE_256);
  if(!sha2.Do(input) || !sha2.GetResult() || (sha2.GetResult()->GetSize() < DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
    {
      return false;
    }

  return autentication_response.Add(sha2.GetResult()->Get(), DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::HandleEvent_CoreProtocolConnectionsManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handle event core protocol connections manager.
* @note       INTERNAL  (Only Information)
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::HandleEvent_CoreProtocolConnectionsManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event) 
    {
      return;
    }

  switch(event->GetEventType())
    {
      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_CREATECONNECTION  : { DIOCOREPROTOCOL_CONNECTION* connection = event->GetConnection();                                                                                                 
                                                                                if(connection)          
                                                                                  {
                                                                                    if(!connection->GetRegisterData())
                                                                                      {
                                                                                        NETCONN_COREPROTOCOL_REGISTERDATA* registerdata = GEN_NEW NETCONN_COREPROTOCOL_REGISTERDATA();
                                                                                        if(registerdata)
                                                                                          {
                                                                                            if(NETCONN::IsServer())
                                                                                              {
                                                                                                registerdata->SetAgentState(GEN_NEW NETCONN_AGENTSTATE(), true);
                                                                                                registerdata->SetTestUpdateClass(GEN_NEW NETCONN_TESTUPDATECLASS(), true);
                                                                                              }
                                                                                             else if(netconn)
                                                                                              {
                                                                                                registerdata->SetAgentState(netconn->GetAgentState(), false);
                                                                                                registerdata->SetTestUpdateClass(netconn->GetTestUpdateClass(), false);
                                                                                              }

                                                                                            connection->SetRegisterData(registerdata);
                                                                                          }
                                                                                      }

                                                                                    XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, TL(NETCONN_TRANSLATEID_NETCONN_COREPROTOCOL_CONNECTIONSMANAGER_NET_CONN_CREATE_CONNECTION));
                                                                                  }
                                                                              }
                                                                              break;


      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE      : { DIOCOREPROTOCOL_CONNECTION* connection = event->GetConnection();                                                                                                 
                                                                                if(connection)          
                                                                                  {
                                                                                    XSTRING actualstatusstring;
                                                                                    XSTRING nextstatusstring;

                                                                                    connection->Status_GetString(event->GetActualStatus(), actualstatusstring);
                                                                                    connection->Status_GetString(event->GetNextStatus(), nextstatusstring);

                                                                                    XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, TL(NETCONN_TRANSLATEID_NETCONN_COREPROTOCOL_CONNECTIONSMANAGER_NET_CONN_CHANGE_CONNECTION_STATUS), actualstatusstring.Get(), nextstatusstring.Get());
                                                                                  }
                                                                              }
                                                                              break;

      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG           :
      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG          : { DIOCOREPROTOCOL_CONNECTION* connection = event->GetConnection();                                                                                                 
                                                                                if(connection)          
                                                                                  {
                                                                                    DIOCOREPROTOCOL*         protocol = connection->GetCoreProtocol();
                                                                                    DIOCOREPROTOCOL_MESSAGE* message  = event->GetMsg(); 
                                                                                    if(message && protocol)
                                                                                      {    
                                                                                        DIOCOREPROTOCOL_HEADER* header  = message->GetHeader();
                                                                                        XBUFFER*                content = message->GetContent();

                                                                                        if(protocol && header && content)
                                                                                          {                                                                                            
                                                                                            switch(event->GetEventType())
                                                                                              {
                                                                                                case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG   : protocol->ShowDebug(false, header, (*content), message->GetSizeAllMessage(), false);        
                                                                                                                                                                break;
    
                                                                                                case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG  : protocol->ShowDebug(true, header, (*content), message->GetSizeAllMessage(), false);  
                                                                                                                                                                break;  
                                                                                              }                                                                                                     
                                                                                          }
                                                                                      }
                                                                                  }

                                                                              }
                                                                              break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Clean()
{
  
}



