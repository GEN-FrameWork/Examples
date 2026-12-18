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
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" ciphermode = none | tls | fastcipher (tls = TCPIP only)"), 0, 5);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" authmode = none | mtls | challenge (mutually exclusive device authentication)"), 0, 6);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" certificate / privatekey = server leaf PEM; clientcertificate / clientprivatekey = mTLS client leaf"), 0, 7);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" trustedroot = CA PEM (client verifies server; server verifies client when authmode=mtls)"), 0, 8);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" timesyncenable / timesyncinterval = client/viewer UTC clock sync at connect + interval (not idle Heartbeat)"), 0, 9);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" channelmode = duplex (default, previous behaviour) | half (half-duplex medium: LBT, CRC, retries)"), 0, 10);
  AddRemark(NETCONN_CFG_SECTION_COREPROTOCOL, NL(" half_* keys apply only when channelmode=half (timeouts, retries, max frame size)"), 0, 11);

  AddValue(XFILECFG_VALUETYPE_BOOLEAN, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_ISSERVER, &coreprotocol_isserver, NL("Is server active"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TRANSPORTTYPE, &coreprotocol_transporttype, NL("Transport type"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TRANSPORTCONFIG, &coreprotocol_transportconfig, NL("Transport config"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_SERIALIZATIONFORMAT, &coreprotocol_serializationformat, NL("Wire format: json, binary, msgpack or xml"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CIPHERMODE, &coreprotocol_ciphermode, NL("Cipher mode: none, tls or fastcipher"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_AUTHMODE, &coreprotocol_authmode, NL("Device auth: none, mtls or challenge"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CERTIFICATE, &coreprotocol_certificate, NL("Server certificate PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_PRIVATEKEY, &coreprotocol_privatekey, NL("Server private key PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_PRIVATEKEYPASSWORD, &coreprotocol_privatekeypassword, NL("Optional private key password"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TRUSTEDROOT, &coreprotocol_trustedroot, NL("Trusted root/CA PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CLIENTCERTIFICATE, &coreprotocol_clientcertificate, NL("mTLS client certificate PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CLIENTPRIVATEKEY, &coreprotocol_clientprivatekey, NL("mTLS client private key PEM path"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_BOOLEAN, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TIMESYNCENABLE, &coreprotocol_timesyncenable, NL("Client/viewer UTC clock sync at connect + interval"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_TIMESYNCINTERVAL, &coreprotocol_timesyncinterval, NL("Seconds between client clock re-syncs"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_STRING, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_CHANNELMODE, &coreprotocol_channelmode, NL("Channel mode: duplex (default) or half"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_HALF_TIMEOUTBUSFREE, &coreprotocol_half_timeoutbusfree, NL("HALF listen-before-talk timeout (seconds)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_HALF_TIMEOUTSENDDATA, &coreprotocol_half_timeoutsenddata, NL("HALF flush timeout (seconds)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_HALF_MAXRETRIES, &coreprotocol_half_maxretries, NL("HALF extra send retries after first attempt"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT, NETCONN_CFG_SECTION_COREPROTOCOL, NETCONN_CFG_COREPROTOCOL_HALF_MAXFRAMESIZE, &coreprotocol_half_maxframesize, NL("HALF max content bytes per frame before chunking"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  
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
  coreprotocol_ciphermode             = NL("tls");
  coreprotocol_authmode               = NL("challenge");
  coreprotocol_certificate            = NL("certificates/server.crt");
  coreprotocol_privatekey             = NL("certificates/server.key");
  coreprotocol_privatekeypassword     = NL("");
  coreprotocol_trustedroot            = NL("certificates/ca.crt");
  coreprotocol_clientcertificate      = NL("certificates/client.crt");
  coreprotocol_clientprivatekey       = NL("certificates/client.key");
  coreprotocol_timesyncenable         = true;
  coreprotocol_timesyncinterval       = 3600;
  coreprotocol_channelmode            = NL("duplex");
  coreprotocol_half_timeoutbusfree    = 30;
  coreprotocol_half_timeoutsenddata   = 180;
  coreprotocol_half_maxretries        = 3;
  coreprotocol_half_maxframesize      = 200;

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
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetCipherMode()
* @brief      Core protocol get cipher mode.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : none, tls or fastcipher.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetCipherMode()
{
  return &coreprotocol_ciphermode;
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
* @fn         bool NETCONN_CFG::CoreProtocol_GetTimeSyncEnable()
* @brief      Core protocol get time sync enable.
* @ingroup    EXAMPLES
*
* @return     bool : true when client UTC clock sync from Heartbeat is enabled.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_CFG::CoreProtocol_GetTimeSyncEnable()
{
  return coreprotocol_timesyncenable;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int NETCONN_CFG::CoreProtocol_GetTimeSyncInterval()
* @brief      Core protocol get time sync interval.
* @ingroup    EXAMPLES
*
* @return     int : Seconds between client clock re-syncs.
*
*---------------------------------------------------------------------------------------------------------------------*/
int NETCONN_CFG::CoreProtocol_GetTimeSyncInterval()
{
  return coreprotocol_timesyncinterval;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_CFG::CoreProtocol_GetChannelMode()
* @brief      Core protocol get channel mode.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : duplex (default) or half.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_CFG::CoreProtocol_GetChannelMode()
{
  return &coreprotocol_channelmode;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int NETCONN_CFG::CoreProtocol_GetHalfTimeOutBusFree()
* @brief      Core protocol get half time out bus free.
* @ingroup    EXAMPLES
*
* @return     int : HALF listen-before-talk timeout in seconds.
*
*---------------------------------------------------------------------------------------------------------------------*/
int NETCONN_CFG::CoreProtocol_GetHalfTimeOutBusFree()
{
  return coreprotocol_half_timeoutbusfree;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int NETCONN_CFG::CoreProtocol_GetHalfTimeOutSendData()
* @brief      Core protocol get half time out send data.
* @ingroup    EXAMPLES
*
* @return     int : HALF flush timeout in seconds.
*
*---------------------------------------------------------------------------------------------------------------------*/
int NETCONN_CFG::CoreProtocol_GetHalfTimeOutSendData()
{
  return coreprotocol_half_timeoutsenddata;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int NETCONN_CFG::CoreProtocol_GetHalfMaxRetries()
* @brief      Core protocol get half max retries.
* @ingroup    EXAMPLES
*
* @return     int : HALF extra send retries after the first attempt.
*
*---------------------------------------------------------------------------------------------------------------------*/
int NETCONN_CFG::CoreProtocol_GetHalfMaxRetries()
{
  return coreprotocol_half_maxretries;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int NETCONN_CFG::CoreProtocol_GetHalfMaxFrameSize()
* @brief      Core protocol get half max frame size.
* @ingroup    EXAMPLES
*
* @return     int : HALF max content bytes per frame before chunking.
*
*---------------------------------------------------------------------------------------------------------------------*/
int NETCONN_CFG::CoreProtocol_GetHalfMaxFrameSize()
{
  return coreprotocol_half_maxframesize;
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
  coreprotocol_ciphermode             = NL("none");
  coreprotocol_authmode               = NL("none");
  coreprotocol_certificate            = NL("");
  coreprotocol_privatekey             = NL("");
  coreprotocol_privatekeypassword     = NL("");
  coreprotocol_trustedroot            = NL("");
  coreprotocol_clientcertificate      = NL("");
  coreprotocol_clientprivatekey       = NL("");
  coreprotocol_timesyncenable         = true;
  coreprotocol_timesyncinterval       = 3600;
  coreprotocol_channelmode            = NL("duplex");
  coreprotocol_half_timeoutbusfree    = 30;
  coreprotocol_half_timeoutsenddata   = 180;
  coreprotocol_half_maxretries        = 3;
  coreprotocol_half_maxframesize      = 200;
}
