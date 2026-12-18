/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CFG.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "APPFlowCFG.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define NETCONN_CFG_SECTION_GENERAL                           NL("general")

#define NETCONN_CFG_SECTION_COREPROTOCOL                      NL("coreprotocol")
#define NETCONN_CFG_COREPROTOCOL_ISSERVER                     NL("isserver")
#define NETCONN_CFG_COREPROTOCOL_TRANSPORTTYPE                NL("transporttype")
#define NETCONN_CFG_COREPROTOCOL_TRANSPORTCONFIG              NL("transportconfig")
#define NETCONN_CFG_COREPROTOCOL_SERIALIZATIONFORMAT          NL("serializationformat")
#define NETCONN_CFG_COREPROTOCOL_CIPHERMODE                   NL("ciphermode")
#define NETCONN_CFG_COREPROTOCOL_AUTHMODE                     NL("authmode")
#define NETCONN_CFG_COREPROTOCOL_CERTIFICATE                  NL("certificate")
#define NETCONN_CFG_COREPROTOCOL_PRIVATEKEY                   NL("privatekey")
#define NETCONN_CFG_COREPROTOCOL_PRIVATEKEYPASSWORD           NL("privatekeypassword")
#define NETCONN_CFG_COREPROTOCOL_TRUSTEDROOT                  NL("trustedroot")
#define NETCONN_CFG_COREPROTOCOL_CLIENTCERTIFICATE            NL("clientcertificate")
#define NETCONN_CFG_COREPROTOCOL_CLIENTPRIVATEKEY             NL("clientprivatekey")
#define NETCONN_CFG_COREPROTOCOL_TIMESYNCENABLE               NL("timesyncenable")
#define NETCONN_CFG_COREPROTOCOL_TIMESYNCINTERVAL             NL("timesyncinterval")
#define NETCONN_CFG_COREPROTOCOL_CHANNELMODE                  NL("channelmode")
#define NETCONN_CFG_COREPROTOCOL_HALF_TIMEOUTBUSFREE          NL("half_timeoutbusfree")
#define NETCONN_CFG_COREPROTOCOL_HALF_TIMEOUTSENDDATA         NL("half_timeoutsenddata")
#define NETCONN_CFG_COREPROTOCOL_HALF_MAXRETRIES              NL("half_maxretries")
#define NETCONN_CFG_COREPROTOCOL_HALF_MAXFRAMESIZE            NL("half_maxframesize")

#define NETCONN_APPFLOW_CFG_DEFAULT_REMARK_COLUMN             98

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class NETCONN_CFG : public APPFLOWCFG
{
  public:

    static bool                     GetIsInstanced                    ();
    static NETCONN_CFG&             GetInstance                       (bool ini = true);
    static bool                     DelInstance                       ();

    bool                            DoVariableMapping                 (); 
    bool                            DoDefault                         ();

    bool                            CoreProtocol_IsServer               ();  
    XSTRING*                        CoreProtocol_GetTransportType       ();
    XSTRING*                        CoreProtocol_GetTransportConfig     ();
    XSTRING*                        CoreProtocol_GetSerializationFormat ();
    XSTRING*                        CoreProtocol_GetCipherMode          ();
    XSTRING*                        CoreProtocol_GetAuthMode            ();
    XSTRING*                        CoreProtocol_GetCertificate         ();
    XSTRING*                        CoreProtocol_GetPrivateKey          ();
    XSTRING*                        CoreProtocol_GetPrivateKeyPassword  ();
    XSTRING*                        CoreProtocol_GetTrustedRoot         ();
    XSTRING*                        CoreProtocol_GetClientCertificate   ();
    XSTRING*                        CoreProtocol_GetClientPrivateKey    ();
    bool                            CoreProtocol_GetTimeSyncEnable      ();
    int                             CoreProtocol_GetTimeSyncInterval    ();
    XSTRING*                        CoreProtocol_GetChannelMode         ();
    int                             CoreProtocol_GetHalfTimeOutBusFree  ();
    int                             CoreProtocol_GetHalfTimeOutSendData ();
    int                             CoreProtocol_GetHalfMaxRetries      ();
    int                             CoreProtocol_GetHalfMaxFrameSize    ();
   
  private:
                                    NETCONN_CFG                       (XCHAR* namefile);
                                    NETCONN_CFG                       (NETCONN_CFG const&);        
    virtual                        ~NETCONN_CFG                       ();

    void                            operator =                        (NETCONN_CFG const&);        


    void                            Clean                             ();

    static NETCONN_CFG*             instance;

    bool                            coreprotocol_isserver;  
    XSTRING                         coreprotocol_transporttype;
    XSTRING                         coreprotocol_transportconfig;
    XSTRING                         coreprotocol_serializationformat;
    XSTRING                         coreprotocol_ciphermode;
    XSTRING                         coreprotocol_authmode;
    XSTRING                         coreprotocol_certificate;
    XSTRING                         coreprotocol_privatekey;
    XSTRING                         coreprotocol_privatekeypassword;
    XSTRING                         coreprotocol_trustedroot;
    XSTRING                         coreprotocol_clientcertificate;
    XSTRING                         coreprotocol_clientprivatekey;
    bool                            coreprotocol_timesyncenable;
    int                             coreprotocol_timesyncinterval;
    XSTRING                         coreprotocol_channelmode;
    int                             coreprotocol_half_timeoutbusfree;
    int                             coreprotocol_half_timeoutsenddata;
    int                             coreprotocol_half_maxretries;
    int                             coreprotocol_half_maxframesize;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
