/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CoreProtocol_ConnectionsManager.cpp
* 
* @class      NETCONN_COREPROTOCOL_CONNECTIONSMANAGER
* @brief      NetConn CoreProtocol connections manager (mounts protocol modules).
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
#include "DIOStreamTCPIPServer.h"
#include "DIOStreamUARTConfig.h"
#include "DIOStream.h"
#include "DIOStreamConfig.h"
#include "XTrace.h"

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "CipherCredentialsLoader.h"
#endif

#include "XFile.h"
#include "XPath.h"
#include "XPathsManager.h"
#include "XBuffer.h"
#include "XFactory.h"
#include "XThread.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Connection.h"
#include "DIOCoreProtocol_Serialization.h"
#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"
#include "DIOCoreProtocol_ConnectionsManager.h"

#include "DIOCoreProtocol_RegisterData.h"

#include "NetConn.h"
#include "NetConn_TranslateID.h"
#include "NetConn_CFG.h"
#include "DIOCoreProtocol_Serialization.h"

#include "HashSHA2.h"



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
  if(ownsviewerrelay)
    {
      GEN_DELETE viewerrelay;
    }
  viewerrelay = NULL;

  viewerrelayqueue.DeleteContents();

  for(XDWORD c=0; c<connectionprotocols.GetSize(); c++)
    {
      NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = connectionprotocols.GetElement(c);
      GEN_DELETE list;
    }
  connectionprotocols.DeleteAll();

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

  DIOCOREPROTOCOL_CIPHERMODE ciphermode = DIOCOREPROTOCOL_CIPHERMODE_NONE;
  bool                       isserial   = (APPFLOW_CFG.CoreProtocol_GetTransportType() &&
                                           !APPFLOW_CFG.CoreProtocol_GetTransportType()->Compare(NL("SERIAL"), true));

  if(APPFLOW_CFG.CoreProtocol_GetCipherMode() && !APPFLOW_CFG.CoreProtocol_GetCipherMode()->IsEmpty())
    {
      if(!protocolCFG.CipherMode_FromString(APPFLOW_CFG.CoreProtocol_GetCipherMode()->Get(), ciphermode))
        {
          return false;
        }
    }

  if((authmode == DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS) && (ciphermode != DIOCOREPROTOCOL_CIPHERMODE_TLS))
    {
      return false;
    }

  if((ciphermode == DIOCOREPROTOCOL_CIPHERMODE_TLS) && isserial)
    {
      return false;
    }

  protocolCFG.SetAuthenticationMode(authmode);
  protocolCFG.SetCipherMode(ciphermode);

  // Header compression is unused: framing needs a self-delimiting serialization root.
  protocolCFG.SetIsCompressHeader(false);
  protocolCFG.SetIsCompressContent(true);

  protocolCFG.SetTimeOutNoResponse(30);
  // Keep disconnected connection objects briefly so accept-thread / SendMsg / Client1 rejoin settle.
  protocolCFG.SetTimeToEliminateConnectionDisconnect(10);

  protocolCFG.SetTimeSyncEnable(APPFLOW_CFG.CoreProtocol_GetTimeSyncEnable());
  protocolCFG.SetTimeSyncInterval((APPFLOW_CFG.CoreProtocol_GetTimeSyncInterval() > 0) ? (XDWORD)APPFLOW_CFG.CoreProtocol_GetTimeSyncInterval() : 3600);

  // channelmode omitted or duplex = previous behaviour; half = half-duplex medium policy (any link that is not full-duplex).
  protocolCFG.SetChannelMode(DIOCOREPROTOCOL_CHANNELMODE_DUPLEX);
  if(APPFLOW_CFG.CoreProtocol_GetChannelMode() && !APPFLOW_CFG.CoreProtocol_GetChannelMode()->Compare(NL("half"), true))
    {
      protocolCFG.SetChannelMode(DIOCOREPROTOCOL_CHANNELMODE_HALF);
    }

  if(APPFLOW_CFG.CoreProtocol_GetHalfTimeOutBusFree() > 0)
    {
      protocolCFG.SetHalfTimeOutBusFree((XDWORD)APPFLOW_CFG.CoreProtocol_GetHalfTimeOutBusFree());
    }

  if(APPFLOW_CFG.CoreProtocol_GetHalfTimeOutSendData() > 0)
    {
      protocolCFG.SetHalfTimeOutSendData((XDWORD)APPFLOW_CFG.CoreProtocol_GetHalfTimeOutSendData());
    }

  if(APPFLOW_CFG.CoreProtocol_GetHalfMaxRetries() >= 0)
    {
      protocolCFG.SetHalfMaxRetries((XDWORD)APPFLOW_CFG.CoreProtocol_GetHalfMaxRetries());
    }

  if(APPFLOW_CFG.CoreProtocol_GetHalfMaxFrameSize() > 0)
    {
      protocolCFG.SetHalfMaxFrameSize((XDWORD)APPFLOW_CFG.CoreProtocol_GetHalfMaxFrameSize());
    }

  // ------------------------------------------------------------------------------------------------------

  if(!APPFLOW_CFG.CoreProtocol_GetTransportType()->Compare(NL("TCPIP"), true))
    {
      DIOSTREAMTCPIPCONFIG*  diostreamTCPIPCFG = NULL;
      DIOSTREAM*             diostreamTCPIP    = NULL;
  
      #ifdef DIO_STREAMTLS_ACTIVE
      if(ciphermode == DIOCOREPROTOCOL_CIPHERMODE_TLS)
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
          // Concurrent CLIENT1/CLIENT2/VIEWER + PQC handshake needs headroom; NetConn still retries if peer is down.
          diostreamTLSCFG->SetConnectionTimeout(5);
          diostreamTLSCFG->SetHandshakeTimeout(15);
          diostreamTLSCFG->CipherSuites_AddRecommendedProfile();

          // Key exchange: post-quantum hybrids first, classical fallback (both ends are GEN).
          diostreamTLSCFG->SupportedGroups_Delete();
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768);
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_SECP256R1MLKEM768);
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_SECP384R1MLKEM1024);
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519);
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_SECP256R1);
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_SECP384R1);
          diostreamTLSCFG->SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_SECP521R1);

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

          if(!ApplyTLSCredentials(diostreamTLSCFG, isserver, authmode == DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS))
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

      // Prefer compact binary on UART when fastcipher adds AEAD overhead.
      if(ciphermode == DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER)
        {
          protocolCFG.SetSerializationFormat(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY);
          protocolCFG.SetIsCompressContent(false);
        }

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

  // Parent Ini Open()s registered DIOSTREAMs once. Do not Open here first: TLS client Open()
  // would Close+handshake twice, and SERVERMULTISOCKET would CreateStream twice.
  status = DIOCOREPROTOCOL_CONNECTIONSMANAGER::Ini(); 
  if(!status)
    {
      return false;
    }

  // Protects session-state Serialize/Deserialize vs Show_ConnectionsStatus on the UI thread.
  sessionstates_xmutex = GEN_XFACTORY.Create_Mutex();
  if(!sessionstates_xmutex)
    {
      return false;
    }

  // ------------------------------------------------------------------------------------------------------

  return true;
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

  if(sessionstates_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(sessionstates_xmutex);
      sessionstates_xmutex = NULL;
    }
    
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_SLOT::NETCONN_COREPROTOCOL_SLOT()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_SLOT::NETCONN_COREPROTOCOL_SLOT()
{
  protocol1 = NULL;
  protocol2 = NULL;
  owned     = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS()
{
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::~NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS()
* @brief      Destructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::~NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS()
{
  Clear();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XVECTOR<NETCONN_COREPROTOCOL_SLOT*>* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::GetSlots()
* @brief      Gets the protocol slot list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XVECTOR<NETCONN_COREPROTOCOL_SLOT*>* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::GetSlots()
{
  return &slots;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_SLOT* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::FindByID(XCHAR* protocol_id)
* @brief      Finds a slot by protocol id.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_SLOT* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::FindByID(XCHAR* protocol_id)
{
  if(!protocol_id)
    {
      return NULL;
    }

  for(XDWORD c=0; c<slots.GetSize(); c++)
    {
      NETCONN_COREPROTOCOL_SLOT* slot = slots.Get(c);
      if(slot && !slot->protocol_id.Compare(protocol_id, true))
        {
          return slot;
        }
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL1* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::GetProtocol1()
* @brief      Gets protocol-1 from the list when present.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL1* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::GetProtocol1()
{
  NETCONN_COREPROTOCOL_SLOT* slot = FindByID(NETCONN_COREPROTOCOL_PROTOCOL_ID_1);
  return slot ? slot->protocol1 : NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL2* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::GetProtocol2()
* @brief      Gets protocol-2 from the list when present.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL2* NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::GetProtocol2()
{
  NETCONN_COREPROTOCOL_SLOT* slot = FindByID(NETCONN_COREPROTOCOL_PROTOCOL_ID_2);
  return slot ? slot->protocol2 : NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::AddProtocol1(...)
* @brief      Adds or replaces protocol-1 in the connection list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::AddProtocol1(NETCONN_COREPROTOCOL1* protocol1, bool takeownership)
{
  if(!protocol1)
    {
      return false;
    }

  NETCONN_COREPROTOCOL_SLOT* existing = FindByID(NETCONN_COREPROTOCOL_PROTOCOL_ID_1);
  if(existing)
    {
      if(existing->owned)
        {
          GEN_DELETE existing->protocol1;
        }
      existing->protocol1 = protocol1;
      existing->protocol2 = NULL;
      existing->owned     = takeownership;
      return true;
    }

  NETCONN_COREPROTOCOL_SLOT* slot = GEN_NEW NETCONN_COREPROTOCOL_SLOT();
  if(!slot)
    {
      return false;
    }

  slot->protocol_id = NETCONN_COREPROTOCOL_PROTOCOL_ID_1;
  slot->protocol1   = protocol1;
  slot->owned       = takeownership;

  if(!slots.Add(slot))
    {
      GEN_DELETE slot;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::AddProtocol2(...)
* @brief      Adds or replaces protocol-2 in the connection list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::AddProtocol2(NETCONN_COREPROTOCOL2* protocol2, bool takeownership)
{
  if(!protocol2)
    {
      return false;
    }

  NETCONN_COREPROTOCOL_SLOT* existing = FindByID(NETCONN_COREPROTOCOL_PROTOCOL_ID_2);
  if(existing)
    {
      if(existing->owned)
        {
          GEN_DELETE existing->protocol2;
        }
      existing->protocol1 = NULL;
      existing->protocol2 = protocol2;
      existing->owned     = takeownership;
      return true;
    }

  NETCONN_COREPROTOCOL_SLOT* slot = GEN_NEW NETCONN_COREPROTOCOL_SLOT();
  if(!slot)
    {
      return false;
    }

  slot->protocol_id = NETCONN_COREPROTOCOL_PROTOCOL_ID_2;
  slot->protocol2   = protocol2;
  slot->owned       = takeownership;

  if(!slots.Add(slot))
    {
      GEN_DELETE slot;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::Clear()
* @brief      Releases owned protocol instances and clears the list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS::Clear()
{
  for(XDWORD c=0; c<slots.GetSize(); c++)
    {
      NETCONN_COREPROTOCOL_SLOT* slot = slots.Get(c);
      if(slot && slot->owned)
        {
          GEN_DELETE slot->protocol1;
          GEN_DELETE slot->protocol2;
        }
      GEN_DELETE slot;
    }

  slots.DeleteAll();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnableProtocol1()
* @brief      Enables protocol-1 sessions on this manager.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnableProtocol1()
{
  protocol1_enabled = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnableProtocol2()
* @brief      Enables protocol-2 sessions on this manager.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnableProtocol2()
{
  protocol2_enabled = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::IsProtocolEnabled(XCHAR* protocol_id)
* @brief      Checks whether a protocol id is enabled on this manager.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::IsProtocolEnabled(XCHAR* protocol_id)
{
  if(!protocol_id)
    {
      return false;
    }

  XSTRING id;
  id = protocol_id;

  if(!id.Compare(NETCONN_COREPROTOCOL_PROTOCOL_ID_1, true))
    {
      return protocol1_enabled;
    }

  if(!id.Compare(NETCONN_COREPROTOCOL_PROTOCOL_ID_2, true))
    {
      return protocol2_enabled;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SetViewerRelay(NETCONN_COREPROTOCOL_IVIEWERRELAY* viewerrelay, bool takeownership)
* @brief      Sets optional server-side viewer relay interceptor (NULL = default pass-through on change).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SetViewerRelay(NETCONN_COREPROTOCOL_IVIEWERRELAY* viewerrelay, bool takeownership)
{
  if(ownsviewerrelay)
    {
      GEN_DELETE this->viewerrelay;
    }

  this->viewerrelay     = viewerrelay;
  this->ownsviewerrelay = takeownership;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetConnectionProtocolID(DIOCOREPROTOCOL_CONNECTION* connection, XSTRING& protocol_id)
* @brief      Reads protocol_id stored on the connection (from header negotiation / local set).
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection to inspect.
* @param[out] protocol_id : Extracted protocol id.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetConnectionProtocolID(DIOCOREPROTOCOL_CONNECTION* connection, XSTRING& protocol_id)
{
  if(!connection || !connection->GetProtocolID() || connection->GetProtocolID()->IsEmpty())
    {
      return false;
    }

  protocol_id = connection->GetProtocolID()->Get();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::IsViewerConnection(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Checks whether the connection wire protocol_id is viewer (multi-schema sink).
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection to inspect.
*
* @return     bool : true when protocol_id is viewer; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::IsViewerConnection(DIOCOREPROTOCOL_CONNECTION* connection)
{
  XSTRING protocol_id;
  if(!GetConnectionProtocolID(connection, protocol_id))
    {
      return false;
    }

  return !protocol_id.Compare(NETCONN_COREPROTOCOL_PROTOCOL_ID_VIEWER, true);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::CommandResponse(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Dispatches command responses to the session modules on this connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::CommandResponse(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event || !event->GetConnection())
    {
      return false;
    }

  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = GetConnectionProtocols(event->GetConnection());
  if(!list || !list->GetSlots())
    {
      return false;
    }

  // Prefer header.protocol_id when present; otherwise walk the connection list.
  if(event->GetMsg() && event->GetMsg()->GetHeader() && event->GetMsg()->GetHeader()->GetProtocolID() &&
     !event->GetMsg()->GetHeader()->GetProtocolID()->IsEmpty())
    {
      NETCONN_COREPROTOCOL_SLOT* slot = list->FindByID(event->GetMsg()->GetHeader()->GetProtocolID()->Get());
      if(slot)
        {
          if(slot->protocol1 && slot->protocol1->HandleCommand(event))
            {
              return true;
            }
          if(slot->protocol2 && slot->protocol2->HandleCommand(event))
            {
              return true;
            }
        }
    }

  for(XDWORD c=0; c<list->GetSlots()->GetSize(); c++)
    {
      NETCONN_COREPROTOCOL_SLOT* slot = list->GetSlots()->Get(c);
      if(!slot)
        {
          continue;
        }

      if(slot->protocol1 && slot->protocol1->HandleCommand(event))
        {
          return true;
        }

      if(slot->protocol2 && slot->protocol2->HandleCommand(event))
        {
          return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::UpdateClassResponse(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Dispatches UpdateClass responses to the session modules on this connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::UpdateClassResponse(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event || !event->GetConnection())
    {
      return false;
    }

  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = GetConnectionProtocols(event->GetConnection());
  if(!list || !list->GetSlots())
    {
      return false;
    }

  if(event->GetMsg() && event->GetMsg()->GetHeader() && event->GetMsg()->GetHeader()->GetProtocolID() &&
     !event->GetMsg()->GetHeader()->GetProtocolID()->IsEmpty())
    {
      NETCONN_COREPROTOCOL_SLOT* slot = list->FindByID(event->GetMsg()->GetHeader()->GetProtocolID()->Get());
      if(slot)
        {
          if(slot->protocol1 && slot->protocol1->HandleUpdateClass(event))
            {
              return true;
            }
          if(slot->protocol2 && slot->protocol2->HandleUpdateClass(event))
            {
              return true;
            }
        }
    }

  for(XDWORD c=0; c<list->GetSlots()->GetSize(); c++)
    {
      NETCONN_COREPROTOCOL_SLOT* slot = list->GetSlots()->Get(c);
      if(!slot)
        {
          continue;
        }

      if(slot->protocol1 && slot->protocol1->HandleUpdateClass(event))
        {
          return true;
        }

      if(slot->protocol2 && slot->protocol2->HandleUpdateClass(event))
        {
          return true;
        }
    }

  return false;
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

  if(connection && connection->GetProtocolID() && !connection->GetProtocolID()->IsEmpty())
    {
      protocol->SetProtocolID(connection->GetProtocolID()->Get());
    }

  // Commands are registered by each protocol module inside PrepareConnection.
  if(!protocolCFG.GetIsServer() && connection)
    {
      // Pass the protocol being created: connection->GetCoreProtocol() is still NULL here.
      PrepareProtocolsForConnection(connection, protocol, false);
    }

  return protocol;  
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::PrepareProtocolsForConnection(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses)
* @brief      Binds protocol-1 and/or protocol-2 session modules for this connection (viewer binds both).
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection that receives session modules.
* @param[in]  protocol : Protocol instance that receives commands and UpdateClass_Add.
* @param[in]  ownssessionclasses : true when the session module owns states it creates.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::PrepareProtocolsForConnection(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses)
{
  XSTRING protocol_id;
  if(!connection || !protocol || !GetConnectionProtocolID(connection, protocol_id))
    {
      return false;
    }

  bool sinkonly = IsViewerConnection(connection);

  if(!protocol_id.Compare(NETCONN_COREPROTOCOL_PROTOCOL_ID_VIEWER, true))
    {
      bool status = true;

      if(IsProtocolEnabled(NETCONN_COREPROTOCOL_PROTOCOL_ID_1))
        {
          status = PrepareProtocol1(connection, protocol, ownssessionclasses, true) && status;
        }

      if(IsProtocolEnabled(NETCONN_COREPROTOCOL_PROTOCOL_ID_2))
        {
          status = PrepareProtocol2(connection, protocol, ownssessionclasses, true) && status;
        }

      return status;
    }

  if(!protocol_id.Compare(NETCONN_COREPROTOCOL_PROTOCOL_ID_1, true))
    {
      return PrepareProtocol1(connection, protocol, ownssessionclasses, sinkonly);
    }

  if(!protocol_id.Compare(NETCONN_COREPROTOCOL_PROTOCOL_ID_2, true))
    {
      return PrepareProtocol2(connection, protocol, ownssessionclasses, sinkonly);
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::PrepareProtocol1(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
* @brief      Creates or reuses the protocol-1 session and prepares it.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection that receives the session module.
* @param[in]  protocol : Protocol instance that receives commands and update classes.
* @param[in]  ownssessionclasses : true when the session module owns states it creates.
* @param[in]  sinkonly : true when the connection only receives.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::PrepareProtocol1(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
{
  if(!IsProtocolEnabled(NETCONN_COREPROTOCOL_PROTOCOL_ID_1))
    {
      return false;
    }

  NETCONN_COREPROTOCOL1* session = GetProtocol1(connection);
  if(!session)
    {
      session = GEN_NEW NETCONN_COREPROTOCOL1();
      if(!session)
        {
          return false;
        }

      if(!SetProtocol1(connection, session, true))
        {
          GEN_DELETE session;
          return false;
        }
    }

  return session->PrepareConnection(connection, protocol, ownssessionclasses, sinkonly);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::PrepareProtocol2(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
* @brief      Creates or reuses the protocol-2 session and prepares it.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection that receives the session module.
* @param[in]  protocol : Protocol instance that receives commands and update classes.
* @param[in]  ownssessionclasses : true when the session module owns states it creates.
* @param[in]  sinkonly : true when the connection only receives.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::PrepareProtocol2(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
{
  if(!IsProtocolEnabled(NETCONN_COREPROTOCOL_PROTOCOL_ID_2))
    {
      return false;
    }

  NETCONN_COREPROTOCOL2* session = GetProtocol2(connection);
  if(!session)
    {
      session = GEN_NEW NETCONN_COREPROTOCOL2();
      if(!session)
        {
          return false;
        }

      if(!SetProtocol2(connection, session, true))
        {
          GEN_DELETE session;
          return false;
        }
    }

  return session->PrepareConnection(connection, protocol, ownssessionclasses, sinkonly);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::BindConnectionProtocolSchema(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      After registration, bind P1/P2 UpdateClasses for the negotiated wire protocol_id.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::BindConnectionProtocolSchema(DIOCOREPROTOCOL_CONNECTION* connection)
{
  if(!connection || !connection->GetCoreProtocol())
    {
      return false;
    }

  return PrepareProtocolsForConnection(connection, connection->GetCoreProtocol(), true);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Received_AllUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Applies producer UpdateClass on the server, then relays to viewers (with optional interception).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Received_AllUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  // Skip nested SyncViewersFromProducers from SetEvent(READY) inside base: it would hold the
  // session-state lock across viewer sends and delay the producer confirm. This override relays.
  suppress_viewer_sync = true;

  // Hold the lock only around base deserialize (and the suppressed Sync path).
  LockSessionStates();
  bool status = DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllUpdateClassMessages(connection, message);
  UnLockSessionStates();

  suppress_viewer_sync = false;

  if(!status || !protocolCFG.GetIsServer() || !connection || !message || !message->GetHeader())
    {
      return status;
    }

  // Viewer connections are sinks only; never relay viewer→viewer.
  if(IsViewerConnection(connection))
    {
      return status;
    }

  XCHAR* classname = message->GetHeader()->GetOperationParam()->Get();
  if(!classname || !connection->GetCoreProtocol())
    {
      return status;
    }

  DIOCOREPROTOCOL_UPDATECLASS* updateclass = connection->GetCoreProtocol()->UpdateClass_Get(classname);
  if(updateclass && updateclass->GetClassPtr())
    {
      RelayUpdateClassToViewers(connection, classname, updateclass->GetClassPtr());
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::InterceptViewerUpdate(...)
* @brief      Default/pass-through interception: optional viewerrelay, otherwise always allow send.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::InterceptViewerUpdate(XCHAR* classname,
                                                                   DIOCOREPROTOCOL_CONNECTION* producerconnection,
                                                                   DIOCOREPROTOCOL_CONNECTION* viewerconnection,
                                                                   XSERIALIZABLE* sourcedata,
                                                                   XSERIALIZABLE* viewerdata)
{
  if(viewerrelay)
    {
      return viewerrelay->InterceptViewerUpdate(classname, producerconnection, viewerconnection, sourcedata, viewerdata);
    }

  // No interception installed → send by default when server data changes.
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnqueueViewerUpdate(DIOCOREPROTOCOL_CONNECTION* viewerconnection, XCHAR* classname, XBUFFER& content)
* @brief      Queues (or coalesces) one viewer UpdateClass for half-duplex-safe sending.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnqueueViewerUpdate(DIOCOREPROTOCOL_CONNECTION* viewerconnection, XCHAR* classname, XBUFFER& content)
{
  if(!viewerconnection || !classname)
    {
      return false;
    }

  LockSessionStates();

  for(XDWORD c=0; c<viewerrelayqueue.GetSize(); c++)
    {
      NETCONN_COREPROTOCOL_VIEWERRELAYQUEUEITEM* item = viewerrelayqueue.Get(c);
      if(item && (item->viewerconnection == viewerconnection) && !item->classname.Compare(classname, true))
        {
          item->content.Empty();
          item->content.CopyFrom(content);
          UnLockSessionStates();
          return true;
        }
    }

  NETCONN_COREPROTOCOL_VIEWERRELAYQUEUEITEM* item = GEN_NEW NETCONN_COREPROTOCOL_VIEWERRELAYQUEUEITEM();
  if(!item)
    {
      UnLockSessionStates();
      return false;
    }

  item->viewerconnection = viewerconnection;
  item->classname        = classname;
  item->content.CopyFrom(content);

  bool status = viewerrelayqueue.Add(item);
  if(!status)
    {
      GEN_DELETE item;
    }

  UnLockSessionStates();
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SendViewerUpdate(DIOCOREPROTOCOL_CONNECTION* viewerconnection, XCHAR* classname, XBUFFER& content)
* @brief      Sends one UpdateClass now, or queues it if the viewer half-duplex slot is busy.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SendViewerUpdate(DIOCOREPROTOCOL_CONNECTION* viewerconnection, XCHAR* classname, XBUFFER& content)
{
  if(!viewerconnection || !classname)
    {
      return false;
    }

  // Always queue: inline UpdateClass_Do from ThreadConnections (inside producer UpdateClass
  // receive → Relay) raced connection eliminate / TLS I/O on Client1 reconnect (server AV
  // right after teststate confirm). Main loop ProcessViewerRelayQueue drains the queue.
  return EnqueueViewerUpdate(viewerconnection, classname, content);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ProcessViewerRelayQueue()
* @brief      Drains queued viewer UpdateClasses: at most one send per free viewer connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ProcessViewerRelayQueue()
{
  if(!protocolCFG.GetIsServer())
    {
      return false;
    }

  bool status = false;
  XDWORD index = 0;

  while(true)
    {
      DIOCOREPROTOCOL_CONNECTION* viewerconnection = NULL;
      XSTRING                     classname;
      XBUFFER                     content;

      LockSessionStates();

      if(index >= viewerrelayqueue.GetSize())
        {
          UnLockSessionStates();
          break;
        }

      NETCONN_COREPROTOCOL_VIEWERRELAYQUEUEITEM* item = viewerrelayqueue.Get(index);
      if(!item || !item->viewerconnection)
        {
          viewerrelayqueue.Delete(item);
          GEN_DELETE item;
          UnLockSessionStates();
          continue;
        }

      bool stillconnected = false;
      for(XDWORD c=0; c<Connections_GetAll()->GetSize(); c++)
        {
          if(Connections_GetAll()->Get(c) == item->viewerconnection)
            {
              stillconnected = true;
              break;
            }
        }

      if(!stillconnected || !item->viewerconnection->Status_IsOperational() || !IsViewerConnection(item->viewerconnection))
        {
          viewerrelayqueue.Delete(item);
          GEN_DELETE item;
          UnLockSessionStates();
          continue;
        }

      if(item->viewerconnection->HalfDuplex_HasPendingRequest())
        {
          index++;
          UnLockSessionStates();
          continue;
        }

      viewerconnection = item->viewerconnection;
      classname        = item->classname.Get();
      content.CopyFrom(item->content);
      viewerrelayqueue.Delete(item);
      GEN_DELETE item;

      UnLockSessionStates();

      XUUID id_message;
      if(viewerconnection->UpdateClass_Do(&id_message, classname.Get(), &content))
        {
          status = true;
        }
       else
        {
          // Re-queue at end if the send could not start (half-duplex raced).
          // Item was already removed; same index now points at the next pending entry.
          EnqueueViewerUpdate(viewerconnection, classname.Get(), content);
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::RelayUpdateClassToViewers(DIOCOREPROTOCOL_CONNECTION* producerconnection, XCHAR* classname, XSERIALIZABLE* sourcedata)
* @brief      Relays one UpdateClass to every operational viewer (copy → intercept → send/queue).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::RelayUpdateClassToViewers(DIOCOREPROTOCOL_CONNECTION* producerconnection, XCHAR* classname, XSERIALIZABLE* sourcedata)
{
  if(!protocolCFG.GetIsServer() || !producerconnection || !classname || !sourcedata)
    {
      return false;
    }

  DIOCOREPROTOCOL_SERIALIZATIONFORMAT format = protocolCFG.GetSerializationFormat();
  bool status = false;

  // Snapshot under connections mutex: AutomaticOperations may DeleteAllDisconnected mid-loop
  // (Client1 kill+rejoin) and invalidate Connections_GetAll() indices/pointers.
  XVECTOR<DIOCOREPROTOCOL_CONNECTION*> viewers;
  if(Connections_GetXMutex())
    {
      Connections_GetXMutex()->Lock();
    }
  for(XDWORD c=0; c<Connections_GetAll()->GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* candidate = Connections_GetAll()->Get(c);
      if(candidate && IsViewerConnection(candidate) && candidate->Status_IsOperational())
        {
          viewers.Add(candidate);
        }
    }
  if(Connections_GetXMutex())
    {
      Connections_GetXMutex()->UnLock();
    }

  for(XDWORD c=0; c<viewers.GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION*             viewerconnection = viewers.Get(c);
      NETCONN_COREPROTOCOL1*                  viewer1          = GetProtocol1(viewerconnection);
      NETCONN_COREPROTOCOL2*                  viewer2          = GetProtocol2(viewerconnection);

      if(!viewerconnection || (!viewer1 && !viewer2))
        {
          continue;
        }

      if(!viewerconnection->Status_IsOperational())
        {
          continue;
        }

      XSTRING classnamecmp;
      classnamecmp = classname;

      XSERIALIZABLE* viewerdata = NULL;
      if(!classnamecmp.Compare(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, true) && viewer1)
        {
          viewerdata = viewer1->GetTestState();
        }
       else if(!classnamecmp.Compare(NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE, true) && viewer1)
        {
          viewerdata = viewer1->GetAgentState();
        }
       else if(!classnamecmp.Compare(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, true) && viewer2)
        {
          viewerdata = viewer2->GetSensorState();
        }
       else if(!classnamecmp.Compare(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, true) && viewer2)
        {
          viewerdata = viewer2->GetDeviceState();
        }

      if(!viewerdata)
        {
          continue;
        }

      XBUFFER content;

      // Lock only while touching session states; release before any wire send.
      LockSessionStates();

      bool prepared = false;
      if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(format, sourcedata, content))
        {
          if(DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(format, viewerdata, content))
            {
              if(InterceptViewerUpdate(classname, producerconnection, viewerconnection, sourcedata, viewerdata))
                {
                  content.Empty();
                  if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(format, viewerdata, content))
                    {
                      viewerdata->SetHasBeenChanged(false);
                      prepared = true;
                    }
                }
            }
        }

      UnLockSessionStates();

      if(prepared && SendViewerUpdate(viewerconnection, classname, content))
        {
          status = true;
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SyncViewersFromProducers()
* @brief      Full snapshot of all producer schemas into every viewer (initial READY / catch-up).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SyncViewersFromProducers()
{
  if(!protocolCFG.GetIsServer() || suppress_viewer_sync)
    {
      return false;
    }

  NETCONN_COREPROTOCOL1*      producer1 = NULL;
  NETCONN_COREPROTOCOL2*      producer2 = NULL;
  DIOCOREPROTOCOL_CONNECTION* producerconnection1 = NULL;
  DIOCOREPROTOCOL_CONNECTION* producerconnection2 = NULL;
  bool                        status = false;

  for(XDWORD c=0; c<Connections_GetAll()->GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = Connections_GetAll()->Get(c);
      if(!connection || !connection->Status_IsOperational() || IsViewerConnection(connection))
        {
          continue;
        }

      if(!producer1)
        {
          producer1 = GetProtocol1(connection);
          if(producer1)
            {
              producerconnection1 = connection;
            }
        }

      if(!producer2)
        {
          producer2 = GetProtocol2(connection);
          if(producer2)
            {
              producerconnection2 = connection;
            }
        }
    }

  if(producer1 && producerconnection1)
    {
      if(producer1->GetTestState())
        {
          if(RelayUpdateClassToViewers(producerconnection1, NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, producer1->GetTestState()))
            {
              status = true;
            }
        }

      if(producer1->GetAgentState())
        {
          if(RelayUpdateClassToViewers(producerconnection1, NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE, producer1->GetAgentState()))
            {
              status = true;
            }
        }
    }

  if(producer2 && producerconnection2)
    {
      if(producer2->GetSensorState())
        {
          if(RelayUpdateClassToViewers(producerconnection2, NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, producer2->GetSensorState()))
            {
              status = true;
            }
        }

      if(producer2->GetDeviceState())
        {
          if(RelayUpdateClassToViewers(producerconnection2, NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, producer2->GetDeviceState()))
            {
              status = true;
            }
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::LockSessionStates()
* @brief      Locks session-state mutex (UpdateClass mutate vs UI read).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::LockSessionStates()
{
  if(!sessionstates_xmutex)
    {
      return false;
    }

  sessionstates_xmutex->Lock();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::UnLockSessionStates()
* @brief      Unlocks session-state mutex.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::UnLockSessionStates()
{
  if(!sessionstates_xmutex)
    {
      return false;
    }

  sessionstates_xmutex->UnLock();
  return true;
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


#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_Allow(DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XSTRING& origin, XSTRING& destination)
* @brief      Allow NetConn demo transfers of netconn.ini / netconn.bak under ROOT assets
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection pointer to use.
* @param[in]  isask : True when handling FILEASK.
* @param[in]  origin : Origin path.
* @param[in]  destination : Destination path.
*
* @return     bool : true if the transfer is allowed; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_Allow(DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XSTRING& origin, XSTRING& destination)
{
  XPATH   originpath;
  XPATH   destinationpath;
  XSTRING originname;
  XSTRING destinationname;
  bool    originok = false;
  bool    destok   = false;

  if(!DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_Allow(connection, isask, origin, destination))
    {
      return false;
    }

  originpath      = origin.Get();
  destinationpath = destination.Get();

  if(!originpath.GetNamefileExt(originname) || originname.IsEmpty())
    {
      originname = origin;
    }

  if(!destinationpath.GetNamefileExt(destinationname) || destinationname.IsEmpty())
    {
      destinationname = destination;
    }

  originok = (!originname.Compare(NETCONN_FILETRANSFER_ORIGIN, true) || !originname.Compare(NETCONN_FILETRANSFER_DESTINATION, true));
  destok   = (!destinationname.Compare(NETCONN_FILETRANSFER_ORIGIN, true) || !destinationname.Compare(NETCONN_FILETRANSFER_DESTINATION, true));

  return (originok && destok);
}
#endif /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */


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
                                                                                        DIOCOREPROTOCOL_REGISTERDATA* registerdata = GEN_NEW DIOCOREPROTOCOL_REGISTERDATA();
                                                                                        if(registerdata)
                                                                                          {
                                                                                            connection->SetRegisterData(registerdata);
                                                                                          }
                                                                                      }

                                                                                    if(!NETCONN::IsServer() && netconn)
                                                                                      {
                                                                                        switch(NETCONN::GetProtocolType())
                                                                                          {
                                                                                            case NETCONN_COREPROTOCOL_PROTOCOLTYPE_2      : connection->SetProtocolID(NETCONN_COREPROTOCOL_PROTOCOL_ID_2);
                                                                                                                                            break;

                                                                                            case NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER : connection->SetProtocolID(NETCONN_COREPROTOCOL_PROTOCOL_ID_VIEWER);
                                                                                                                                            break;

                                                                                             default                                      : connection->SetProtocolID(NETCONN_COREPROTOCOL_PROTOCOL_ID_1);
                                                                                                                                            break;
                                                                                          }

                                                                                        if((NETCONN::GetProtocolType() == NETCONN_COREPROTOCOL_PROTOCOLTYPE_1) ||
                                                                                           (NETCONN::GetProtocolType() == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER) ||
                                                                                           (NETCONN::GetProtocolType() == 0))
                                                                                          {
                                                                                            NETCONN_COREPROTOCOL1* protocol1 = GEN_NEW NETCONN_COREPROTOCOL1();
                                                                                            if(protocol1)
                                                                                              {
                                                                                                if(!protocol1->AttachStates(netconn->GetAgentState(), netconn->GetTestState()) ||
                                                                                                   !SetProtocol1(connection, protocol1, true))
                                                                                                  {
                                                                                                    GEN_DELETE protocol1;
                                                                                                  }
                                                                                              }
                                                                                          }

                                                                                        if((NETCONN::GetProtocolType() == NETCONN_COREPROTOCOL_PROTOCOLTYPE_2) ||
                                                                                           (NETCONN::GetProtocolType() == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER))
                                                                                          {
                                                                                            NETCONN_COREPROTOCOL2* protocol2 = GEN_NEW NETCONN_COREPROTOCOL2();
                                                                                            if(protocol2)
                                                                                              {
                                                                                                if(!protocol2->AttachStates(netconn->GetSensorState(), netconn->GetDeviceState()) ||
                                                                                                   !SetProtocol2(connection, protocol2, true))
                                                                                                  {
                                                                                                    GEN_DELETE protocol2;
                                                                                                  }
                                                                                              }
                                                                                          }
                                                                                      }

                                                                                    XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, TL(NETCONN_TRANSLATEID_NETCONN_COREPROTOCOL_CONNECTIONSMANAGER_NET_CONN_CREATE_CONNECTION));
                                                                                  }
                                                                              }
                                                                              break;


      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE      : { DIOCOREPROTOCOL_CONNECTION* connection = event->GetConnection();                                                                                                 
                                                                                if(connection)          
                                                                                  {
                                                                                    if(NETCONN::IsServer() &&
                                                                                       (event->GetNextStatus() == DIOCOREPROTOCOL_CONNECTION_STATUS_REGISTERED))
                                                                                      {
                                                                                        BindConnectionProtocolSchema(connection);
                                                                                      }

                                                                                    if(NETCONN::IsServer() &&
                                                                                       ((event->GetNextStatus() == DIOCOREPROTOCOL_CONNECTION_STATUS_READY) ||
                                                                                        (event->GetNextStatus() == DIOCOREPROTOCOL_CONNECTION_STATUS_ACTIVE)))
                                                                                      {
                                                                                        SyncViewersFromProducers();
                                                                                      }

                                                                                    // Client producer: once, when first reaching Ready/Active from handshake,
                                                                                    // mark UI classes dirty so FLAG_FORCHANGE pushes TestState/Sensor promptly.
                                                                                    if(!NETCONN::IsServer() && netconn &&
                                                                                       ((event->GetNextStatus() == DIOCOREPROTOCOL_CONNECTION_STATUS_READY) ||
                                                                                        (event->GetNextStatus() == DIOCOREPROTOCOL_CONNECTION_STATUS_ACTIVE)) &&
                                                                                       (event->GetActualStatus() < DIOCOREPROTOCOL_CONNECTION_STATUS_READY))
                                                                                      {
                                                                                        if(netconn->GetTestState())
                                                                                          {
                                                                                            netconn->GetTestState()->SetHasBeenChanged(true);
                                                                                          }
                                                                                        if(netconn->GetAgentState())
                                                                                          {
                                                                                            netconn->GetAgentState()->SetHasBeenChanged(true);
                                                                                          }
                                                                                        if(netconn->GetSensorState())
                                                                                          {
                                                                                            netconn->GetSensorState()->SetHasBeenChanged(true);
                                                                                          }
                                                                                        if(netconn->GetDeviceState())
                                                                                          {
                                                                                            netconn->GetDeviceState()->SetHasBeenChanged(true);
                                                                                          }
                                                                                      }

                                                                                    if(event->GetNextStatus() == DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED)
                                                                                      {
                                                                                        ReleaseConnectionProtocols(connection);
                                                                                      }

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
* @fn         NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnsureConnectionProtocols(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Gets or creates the per-connection protocol list.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::EnsureConnectionProtocols(DIOCOREPROTOCOL_CONNECTION* connection)
{
  if(!connection)
    {
      return NULL;
    }

  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = connectionprotocols.Get(connection);
  if(list)
    {
      return list;
    }

  list = GEN_NEW NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS();
  if(!list)
    {
      return NULL;
    }

  if(!connectionprotocols.Add(connection, list))
    {
      GEN_DELETE list;
      return NULL;
    }

  return list;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetConnectionProtocols(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Gets the protocol list attached to a connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetConnectionProtocols(DIOCOREPROTOCOL_CONNECTION* connection)
{
  if(!connection)
    {
      return NULL;
    }

  return connectionprotocols.Get(connection);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL1* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetProtocol1(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Gets the protocol-1 session module attached to a connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL1* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetProtocol1(DIOCOREPROTOCOL_CONNECTION* connection)
{
  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = GetConnectionProtocols(connection);
  return list ? list->GetProtocol1() : NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL2* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetProtocol2(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Gets the protocol-2 session module attached to a connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL2* NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::GetProtocol2(DIOCOREPROTOCOL_CONNECTION* connection)
{
  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = GetConnectionProtocols(connection);
  return list ? list->GetProtocol2() : NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SetProtocol1(...)
* @brief      Attaches (or replaces) protocol-1 in the connection protocol list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SetProtocol1(DIOCOREPROTOCOL_CONNECTION* connection, NETCONN_COREPROTOCOL1* protocol1, bool takeownership)
{
  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = EnsureConnectionProtocols(connection);
  if(!list)
    {
      return false;
    }

  return list->AddProtocol1(protocol1, takeownership);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SetProtocol2(...)
* @brief      Attaches (or replaces) protocol-2 in the connection protocol list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::SetProtocol2(DIOCOREPROTOCOL_CONNECTION* connection, NETCONN_COREPROTOCOL2* protocol2, bool takeownership)
{
  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = EnsureConnectionProtocols(connection);
  if(!list)
    {
      return false;
    }

  return list->AddProtocol2(protocol2, takeownership);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ReleaseConnectionProtocols(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Releases the protocol list for a connection.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ReleaseConnectionProtocols(DIOCOREPROTOCOL_CONNECTION* connection)
{
  NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* list = connectionprotocols.Get(connection);
  if(!list)
    {
      return false;
    }

  // Drop UpdateClass entries before deleting session modules: classptr aliases agent/test/sensor
  // states owned by protocol1/2. Leaving them dangling caused ACCESS VIOLATION on Client1
  // reconnect (server still matched UpdateClass against freed state during eliminate window).
  if(connection && connection->GetCoreProtocol())
    {
      connection->GetCoreProtocol()->UpdateClass_DeleteAll();
    }

  connectionprotocols.Delete(connection);
  GEN_DELETE list;
  return true;
}


#ifdef DIO_STREAMTLS_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::LoadFileBuffer(XCHAR* relativeorabsolute, XBUFFER& out)
* @brief      Load a PEM/binary file from ROOT assets or an absolute path into out.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::LoadFileBuffer(XCHAR* relativeorabsolute, XBUFFER& out)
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
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ApplyLocalCredentials(...)
* @brief      Load a PEM certificate/private key pair into local TLS credentials.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ApplyLocalCredentials(DIOSTREAMTLSCONFIG* config, XCHAR* certificatepath, XCHAR* privatekeypath, XCHAR* password, bool validateserverleaf)
{
  XBUFFER certdata;
  XBUFFER keydata;

  if(!config || !certificatepath || !certificatepath[0] || !privatekeypath || !privatekeypath[0])
    {
      return false;
    }

  if(!LoadFileBuffer(certificatepath, certdata) || !LoadFileBuffer(privatekeypath, keydata))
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
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ApplyTrustedRoots(...)
* @brief      Load CA PEM into trusted roots (server verify) or client-trusted roots (mTLS).
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ApplyTrustedRoots(DIOSTREAMTLSCONFIG* config, XCHAR* trustedrootpath, bool forclientauth)
{
  if(!config || !trustedrootpath || !trustedrootpath[0])
    {
      return false;
    }

  XBUFFER rootdata;
  if(!LoadFileBuffer(trustedrootpath, rootdata))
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
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ApplyTLSCredentials(...)
* @brief      Load certificate/private key/trusted root from [coreprotocol] into the TLS config.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::ApplyTLSCredentials(DIOSTREAMTLSCONFIG* config, bool isserver, bool mtls)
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
         !ApplyLocalCredentials(config, certificatepath->Get(), privatekeypath->Get(), passwordcstr, true))
        {
          return false;
        }

      if(mtls)
        {
          if(!trustedrootpath || trustedrootpath->IsEmpty() ||
             !ApplyTrustedRoots(config, trustedrootpath->Get(), true))
            {
              return false;
            }

          config->SetClientAuthenticationMode(DIOSTREAMTLS_CLIENTAUTHENTICATION_MODE_REQUIRED);
        }

      return true;
    }

  if(trustedrootpath && !trustedrootpath->IsEmpty())
    {
      if(!ApplyTrustedRoots(config, trustedrootpath->Get(), false))
        {
          return false;
        }
    }

  if(mtls)
    {
      if(!clientcertificatepath || !clientprivatekeypath ||
         !ApplyLocalCredentials(config, clientcertificatepath->Get(), clientprivatekeypath->Get(), passwordcstr, false))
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


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::Clean()
{
  protocol1_enabled            = false;
  protocol2_enabled            = false;
  viewerrelay                  = NULL;
  ownsviewerrelay              = false;
  sessionstates_xmutex         = NULL;
  suppress_viewer_sync         = false;
  diostream_recover_attempts   = 0;
  diostream_last_log_attempt   = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static XCHAR* NetConn_DIOStream_TypeName(DIOSTREAMTYPE type)
* @brief      Label for DIOSTREAMTYPE (status UI only).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static XCHAR* NetConn_DIOStream_TypeName(DIOSTREAMTYPE type)
{
  switch(type)
    {
      case DIOSTREAMTYPE_UART      : return NL("UART");
      case DIOSTREAMTYPE_USB       : return NL("USB");
      case DIOSTREAMTYPE_ICMP      : return NL("ICMP");
      case DIOSTREAMTYPE_UDP       : return NL("UDP");
      case DIOSTREAMTYPE_TCPIP     : return NL("TCPIP");
      case DIOSTREAMTYPE_BLUETOOTH : return NL("BT");
      case DIOSTREAMTYPE_SPI       : return NL("SPI");
      case DIOSTREAMTYPE_I2C       : return NL("I2C");
      default                       : return NL("stream");
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool NetConn_DIOStream_ServerMultiSocketPipelineLive
* @brief      True when TCP/TLS SERVERMULTISOCKET already has accept work in flight.
* @note       NetConn-only policy: once Open() created child streams or listen handle is set,
*             Close/Open recover must not run (heap race). Does not change GEN DIOSTREAM Close().
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool NetConn_DIOStream_ServerMultiSocketPipelineLive(DIOSTREAM* diostream, DIOSTREAMCONFIG* config)
{
  // Note: DIOSTREAMCONFIG::IsServer() is true only for DIOSTREAMMODE_SERVER, not SERVERMULTISOCKET.
  // NetConn must key off GetMode() so TCP/TLS listen is not treated as a dial-up client.
  if(!diostream || !config || (config->GetMode() != DIOSTREAMMODE_SERVERMULTISOCKET))
    {
      return false;
    }

  DIOSTREAMTCPIPCONFIG* tcpipcfg = dynamic_cast<DIOSTREAMTCPIPCONFIG*>(config);
  if(tcpipcfg && (tcpipcfg->GetHandleMultiServer() != -1))
    {
      return true;
    }

  DIOSTREAMTCPIPSERVER* server = dynamic_cast<DIOSTREAMTCPIPSERVER*>(diostream);
  if(server && (server->GetNumMultiSocketStreams() > 0))
    {
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::DIOStream_IsReady()
* @brief      True when a configured DIOSTREAM is connected (any physical type).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::DIOStream_IsReady()
{
  // CoreProtocol session already up (Connected..Instability): transport is usable even if
  // the parent DIOSTREAM status briefly disagrees (TLS client Auth vs IsConnected race).
  // Recover Close here was aborting live Authenticated sessions.
  {
    XVECTOR<DIOCOREPROTOCOL_CONNECTION*>* connections = Connections_GetAll();
    if(connections)
      {
        for(XDWORD c=0; c<connections->GetSize(); c++)
          {
            DIOCOREPROTOCOL_CONNECTION* connection = connections->Get(c);
            if(connection && connection->Status_IsSessionAlive())
              {
                return true;
              }
          }
      }
  }

  XMAP<DIOSTREAMCONFIG*, DIOSTREAM*>* streams = DIOStream_GetAll();
  if(!streams)
    {
      return false;
    }

  for(XDWORD c=0; c<streams->GetSize(); c++)
    {
      DIOSTREAM*       diostream = streams->GetElement(c);
      DIOSTREAMCONFIG* config    = streams->GetKey(c);
      if(!diostream)
        {
          continue;
        }

      if(diostream->IsConnected())
        {
          return true;
        }

      // TCP/TLS SERVERMULTISOCKET: listen pipeline (or bound handle) counts as ready
      // with no peer yet — NetConn must not thrash Close/Open on the accept thread.
      if(NetConn_DIOStream_ServerMultiSocketPipelineLive(diostream, config))
        {
          return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::DIOStream_GetStatusText(XSTRING& text)
* @brief      Console status for NetConn-configured DIOSTREAM instances.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::DIOStream_GetStatusText(XSTRING& text)
{
  XMAP<DIOSTREAMCONFIG*, DIOSTREAM*>* streams = DIOStream_GetAll();
  if(!streams || !streams->GetSize())
    {
      text = NL("no transport");
      return false;
    }

  text.Empty();

  for(XDWORD c=0; c<streams->GetSize(); c++)
    {
      DIOSTREAM*       diostream = streams->GetElement(c);
      DIOSTREAMCONFIG* config    = streams->GetKey(c);
      if(!diostream)
        {
          continue;
        }

      XSTRING piece;
      XCHAR*  name = NetConn_DIOStream_TypeName(config ? config->GetType() : diostream->GetType());

      if(diostream->IsConnected())
        {
          piece.Format(NL("%s:connected"), name);
        }
       else if(config && (config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET))
        {
          DIOSTREAMTCPIPCONFIG* tcpipcfg = dynamic_cast<DIOSTREAMTCPIPCONFIG*>(config);
          if(tcpipcfg && (tcpipcfg->GetHandleMultiServer() != -1))
            {
              piece.Format(NL("%s:listening"), name);
            }
           else if(NetConn_DIOStream_ServerMultiSocketPipelineLive(diostream, config))
            {
              piece.Format(NL("%s:starting"), name);
            }
           else
            {
              piece.Format(NL("%s:down(retry %u)"), name, diostream_recover_attempts);
            }
        }
       else if(diostream->GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION)
        {
          piece.Format(NL("%s:connecting"), name);
        }
       else
        {
          piece.Format(NL("%s:down(retry %u)"), name, diostream_recover_attempts);
        }

      if(!text.IsEmpty())
        {
          text += NL(" | ");
        }
      text += piece;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::DIOStream_TryRecover()
* @brief      NetConn non-blocking DIOSTREAM Close/Open retry (UART/TCPIP/future types).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_CONNECTIONSMANAGER::DIOStream_TryRecover()
{
  XMAP<DIOSTREAMCONFIG*, DIOSTREAM*>* streams = DIOStream_GetAll();
  if(!streams || !streams->GetSize())
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] DIOStream recover: no streams registered"));
      return false;
    }

  if(DIOStream_IsReady())
    {
      diostream_recover_attempts = 0;
      return true;
    }

  bool any_action = false;

  for(XDWORD c=0; c<streams->GetSize(); c++)
    {
      DIOSTREAM*       diostream = streams->GetElement(c);
      DIOSTREAMCONFIG* config    = streams->GetKey(c);
      if(!diostream)
        {
          continue;
        }

      if(diostream->IsConnected())
        {
          continue;
        }

      // Never Close a transport that still has a live CoreProtocol session on it.
      {
        DIOCOREPROTOCOL_CONNECTION* live = Connections_Get(diostream);
        if(live && live->Status_IsSessionAlive())
          {
            continue;
          }
      }

      // SERVERMULTISOCKET: never Close/Open after Open() — GEN accept thread owns child
      // stream configs; NetConn Close+Open caused _CrtIsValidHeapPointer. UART/TCP client keep Close+Open.
      // (Do not use IsServer(): GEN returns false for SERVERMULTISOCKET.)
      if(config && (config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET))
        {
          if(NetConn_DIOStream_ServerMultiSocketPipelineLive(diostream, config))
            {
              continue;
            }

          any_action = true;
          diostream_recover_attempts++;

          if((diostream_recover_attempts == 1) || ((diostream_recover_attempts % 5) == 0))
            {
              if(diostream_last_log_attempt != diostream_recover_attempts)
                {
                  diostream_last_log_attempt = diostream_recover_attempts;
                  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[NetConn] DIOStream server Open-only recover attempt %u"), diostream_recover_attempts);
                }
            }

          diostream->Open();
          continue;
        }

      // Dial in progress: wait for connect/handshake budget before force-reopen.
      // TLS Open is sync and can run connectiontimeout+handshaketimeout; cutting it early
      // caused clients-before-server thrash / ACCESS VIOLATION with concurrent peers.
      if(diostream->GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION)
        {
          XTIMER* xtimerconnection = diostream->GetXTimerConnection();
          XDWORD  waitms           = 3000;

          if(config && config->IsTLS())
            {
              waitms = 20000;
            }

          if(xtimerconnection && (xtimerconnection->GetMeasureMilliSeconds() < waitms))
            {
              continue;
            }
        }

      any_action = true;
      diostream_recover_attempts++;

      if((diostream_recover_attempts == 1) || ((diostream_recover_attempts % 5) == 0))
        {
          if(diostream_last_log_attempt != diostream_recover_attempts)
            {
              diostream_last_log_attempt = diostream_recover_attempts;
              XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[NetConn] DIOStream recover attempt %u status=%d (no link / no peer)"), diostream_recover_attempts, (int)diostream->GetStatus());
            }
        }

      // Client/UART recover: avoid Close when already down (TLS Open closes itself if needed).
      // Clients-before-server was thrashing Close+Open during peer TLS accept.
      if(diostream->GetStatus() != DIOSTREAMSTATUS_DISCONNECTED)
        {
          diostream->Close();
          diostream->SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
        }

      if(diostream->GetXTimerConnection())
        {
          diostream->GetXTimerConnection()->Reset();
        }

      diostream->Open();
    }

  return DIOStream_IsReady();
}



