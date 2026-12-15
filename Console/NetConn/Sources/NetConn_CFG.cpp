/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CFG.cpp
* 
* @class      NETCONN_CFG
* @brief      Net Connection CFG class (DIOCoreProtocol example)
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



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "NetConn_CFG.h"

#include "XLog.h"

#include "NetConn.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

NETCONN_CFG* NETCONN_CFG::instance = NULL;



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CFG::GetIsInstanced()
* @brief      Checks if the singleton instance is created.
* @ingroup    EXAMPLES
*
* @return     bool : true if the condition is met; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::GetIsInstanced()
{
  return instance!=NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_CFG& NETCONN_CFG::GetInstance(bool ini)
* @brief      Gets the singleton instance.
* @ingroup    EXAMPLES
*
* @param[in]  ini : true to initialize configuration from file; false to use the current values.
*
* @return     NETCONN_CFG& : Reference to the requested object.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_CFG& NETCONN_CFG::GetInstance(bool ini)
{
  if(!instance) instance = GEN_NEW NETCONN_CFG(ini?APPLICATION_NAMEFILE:NULL);

  return (*instance);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CFG::DelInstance()
* @brief      Deletes the singleton instance.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::DelInstance()
{
  if(instance)
    {
      delete instance;
      instance = NULL;

      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CFG::DoVariableMapping()
* @brief      Maps configuration variables.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::DoVariableMapping()
{
  if(!APPFLOWCFG::DoVariableMapping())
    {
      return false;
    }

  //-----------------------------------------------------
  // CoreProtocol (transport + wire format + TLS)

  // ALL_LINE remarks for a section must use unique relativeypos (1..N). ypos=0 collides on Save:
  // XFileINI reloads them as 1..N, AjustRemarks fails to match and appends duplicates.
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL("--------------------------------------------------------------------------------------------------------------------------------------------"), 0, 1);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" CoreProtocol connection, wire format, TLS and device auth"), 0, 2);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" isserver / transporttype / transportconfig = role and socket or UART endpoint"), 0, 3);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" serializationformat = json | binary | msgpack | xml"), 0, 4);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" usetls = yes wraps TCPIP with DIOSTREAMTLS; server uses SERVERMULTISOCKET"), 0, 5);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" authmode = none | mtls | challenge (mutually exclusive device authentication)"), 0, 6);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" certificate / privatekey = server leaf PEM; clientcertificate / clientprivatekey = mTLS client leaf"), 0, 7);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" trustedroot = CA PEM (client verifies server; server verifies client when authmode=mtls)"), 0, 8);

  AddValue(XFILECFG_VALUETYPE_BOOLEAN, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_ISSERVER, &coreprotocol_isserver, NL("Is server active"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TRANSPORTTYPE, &coreprotocol_transporttype, NL("Transport type"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TRANSPORTCONFIG, &coreprotocol_transportconfig, NL("Transport config"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_SERIALIZATIONFORMAT, &coreprotocol_serializationformat, NL("Wire format: json, binary, msgpack or xml"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_BOOLEAN, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_USETLS, &coreprotocol_usetls, NL("Wrap TCPIP with DIOSTREAMTLS"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_AUTHMODE, &coreprotocol_authmode, NL("Device auth: none, mtls or challenge"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CERTIFICATE, &coreprotocol_certificate, NL("Server certificate PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_PRIVATEKEY, &coreprotocol_privatekey, NL("Server private key PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_PRIVATEKEYPASSWORD, &coreprotocol_privatekeypassword, NL("Optional private key password"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TRUSTEDROOT, &coreprotocol_trustedroot, NL("Trusted root/CA PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CLIENTCERTIFICATE, &coreprotocol_clientcertificate, NL("mTLS client certificate PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CLIENTPRIVATEKEY, &coreprotocol_clientprivatekey, NL("mTLS client private key PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CFG::DoDefault()
* @brief      Loads default configuration values.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::DoDefault()
{
  if(!APPFLOWCFG::DoDefault()) 
    {
      return false;
    }

  //------------------------------------------------------------------------------

  GEN_XTRACE_NET_CFG_DEFAULT_01

  //------------------------------------------------------------------------------

  coreprotocol_isserver               = true;  
  coreprotocol_transporttype          = NL("TCPIP");
  coreprotocol_transportconfig        = NL("192.168.1.3:1234");
  coreprotocol_serializationformat    = NL("json");
  coreprotocol_usetls                 = true;
  coreprotocol_authmode               = NL("challenge");
  coreprotocol_certificate            = NL("certificates/server.crt");
  coreprotocol_privatekey             = NL("certificates/server.key");
  coreprotocol_privatekeypassword     = NL("");
  coreprotocol_trustedroot            = NL("certificates/ca.crt");
  coreprotocol_clientcertificate      = NL("certificates/client.crt");
  coreprotocol_clientprivatekey       = NL("certificates/client.key");

  //------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CFG::CoreProtocol_IsServer()
* @brief      Core protocol is server.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::CoreProtocol_IsServer()
{
  return coreprotocol_isserver;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetTransportType()
* @brief      Core protocol get transport type.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetTransportType()
{
  return &coreprotocol_transporttype;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetTransportConfig()
* @brief      Core protocol get transport config.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetTransportConfig()
{
  return &coreprotocol_transportconfig;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetSerializationFormat()
* @brief      Core protocol get serialization format.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetSerializationFormat()
{
  return &coreprotocol_serializationformat;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_CFG::CoreProtocol_IsTLS()
* @brief      Core protocol is TLS.
* @ingroup    EXAMPLES
*
* @return     bool : true when TCPIP should be wrapped with DIOSTREAMTLS.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::CoreProtocol_IsTLS()
{
  return coreprotocol_usetls;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetAuthMode()
* @brief      Core protocol get auth mode.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetAuthMode()
{
  return &coreprotocol_authmode;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetCertificate()
* @brief      Core protocol get certificate.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetCertificate()
{
  return &coreprotocol_certificate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetPrivateKey()
* @brief      Core protocol get private key.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetPrivateKey()
{
  return &coreprotocol_privatekey;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetPrivateKeyPassword()
* @brief      Core protocol get private key password.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetPrivateKeyPassword()
{
  return &coreprotocol_privatekeypassword;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetTrustedRoot()
* @brief      Core protocol get trusted root.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetTrustedRoot()
{
  return &coreprotocol_trustedroot;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetClientCertificate()
* @brief      Core protocol get client certificate.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetClientCertificate()
{
  return &coreprotocol_clientcertificate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetClientPrivateKey()
* @brief      Core protocol get client private key.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetClientPrivateKey()
{
  return &coreprotocol_clientprivatekey;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_CFG::NETCONN_CFG(XCHAR* namefile)
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @param[in]  namefile : Configuration file name.
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_CFG::NETCONN_CFG(XCHAR* namefile) : APPFLOWCFG(namefile)
{
  Clean();

 if(namefile)
   {
     Ini<NETCONN_CFG>();
   }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_CFG::~NETCONN_CFG()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_CFG::~NETCONN_CFG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_CFG::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_CFG::Clean()
{
  coreprotocol_isserver               = false;  
  coreprotocol_transporttype          = NL("");
  coreprotocol_transportconfig        = NL("");
  coreprotocol_serializationformat    = NL("json");
  coreprotocol_usetls                 = false;
  coreprotocol_authmode               = NL("none");
  coreprotocol_certificate            = NL("");
  coreprotocol_privatekey             = NL("");
  coreprotocol_privatekeypassword     = NL("");
  coreprotocol_trustedroot            = NL("");
  coreprotocol_clientcertificate      = NL("");
  coreprotocol_clientprivatekey       = NL("");
}
