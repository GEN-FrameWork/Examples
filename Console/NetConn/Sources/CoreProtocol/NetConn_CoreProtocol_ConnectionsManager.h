/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_CoreProtocol_ConnectionsManager.h
*
* @class      NETCONN_COREPROTOCOL_CONNECTIONSMANAGER
* @brief      NetConn CoreProtocol connections manager (list of protocols per connection).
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

#include "XVector.h"
#include "XMap.h"
#include "XString.h"
#include "XThread.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_ConnectionsManager.h"

#include "NetConn_CoreProtocol_Defines.h"
#include "NetConn_CoreProtocol1.h"
#include "NetConn_CoreProtocol2.h"
#include "NetConn_CoreProtocol_IViewerRelay.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL_CFG;
class DIOCOREPROTOCOL_CONNECTION;
class DIOCOREPROTOCOL_CONNECTIONSMANAGER;
class DIOSTREAMTLSCONFIG;
class XBUFFER;
class XSERIALIZABLE;


/** One protocol instance mounted on a connection (P1 or P2). */
class NETCONN_COREPROTOCOL_SLOT
{
  public:
                                                NETCONN_COREPROTOCOL_SLOT                   ();

    XSTRING                                     protocol_id;
    NETCONN_COREPROTOCOL1*                      protocol1;
    NETCONN_COREPROTOCOL2*                      protocol2;
    bool                                        owned;
};


/** Per-connection list of protocol modules sharing one DIOCOREPROTOCOL wire. */
class NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS
{
  public:
                                                NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS    ();
                                               ~NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS    ();

    XVECTOR<NETCONN_COREPROTOCOL_SLOT*>*        GetSlots                                    ();
    NETCONN_COREPROTOCOL_SLOT*                  FindByID                                    (XCHAR* protocol_id);
    NETCONN_COREPROTOCOL1*                      GetProtocol1                                ();
    NETCONN_COREPROTOCOL2*                      GetProtocol2                                ();
    bool                                        AddProtocol1                                (NETCONN_COREPROTOCOL1* protocol1, bool takeownership);
    bool                                        AddProtocol2                                (NETCONN_COREPROTOCOL2* protocol2, bool takeownership);
    void                                        Clear                                       ();

  private:

    XVECTOR<NETCONN_COREPROTOCOL_SLOT*>         slots;
};


/** Half-duplex safe queue entry: one pending UpdateClass payload for one viewer connection. */
class NETCONN_COREPROTOCOL_VIEWERRELAYQUEUEITEM
{
  public:
    DIOCOREPROTOCOL_CONNECTION*                 viewerconnection;
    XSTRING                                     classname;
    XBUFFER                                     content;
};


class NETCONN_COREPROTOCOL_CONNECTIONSMANAGER :  public DIOCOREPROTOCOL_CONNECTIONSMANAGER
{
  public:
                                          NETCONN_COREPROTOCOL_CONNECTIONSMANAGER       ();
                                         ~NETCONN_COREPROTOCOL_CONNECTIONSMANAGER       ();

    bool                                  Ini                                           (bool isserver);
    bool                                  End                                           ();

    bool                                  EnableProtocol1                               ();
    bool                                  EnableProtocol2                               ();
    bool                                  IsProtocolEnabled                             (XCHAR* protocol_id);

    bool                                  SetViewerRelay                                (NETCONN_COREPROTOCOL_IVIEWERRELAY* viewerrelay, bool takeownership = false);

    bool                                  GetConnectionProtocolID                       (DIOCOREPROTOCOL_CONNECTION* connection, XSTRING& protocol_id);
    bool                                  IsViewerConnection                            (DIOCOREPROTOCOL_CONNECTION* connection);

    NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* GetConnectionProtocols                    (DIOCOREPROTOCOL_CONNECTION* connection);
    NETCONN_COREPROTOCOL1*                GetProtocol1                                  (DIOCOREPROTOCOL_CONNECTION* connection);
    NETCONN_COREPROTOCOL2*                GetProtocol2                                  (DIOCOREPROTOCOL_CONNECTION* connection);
    bool                                  SetProtocol1                                  (DIOCOREPROTOCOL_CONNECTION* connection, NETCONN_COREPROTOCOL1* protocol1, bool takeownership);
    bool                                  SetProtocol2                                  (DIOCOREPROTOCOL_CONNECTION* connection, NETCONN_COREPROTOCOL2* protocol2, bool takeownership);
    bool                                  ReleaseConnectionProtocols                    (DIOCOREPROTOCOL_CONNECTION* connection);

    bool                                  CommandResponse                               (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);
    bool                                  UpdateClassResponse                           (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);

    bool                                  SyncViewersFromProducers                      ();
    bool                                  RelayUpdateClassToViewers                     (DIOCOREPROTOCOL_CONNECTION* producerconnection, XCHAR* classname, XSERIALIZABLE* sourcedata);
    bool                                  ProcessViewerRelayQueue                       ();

    bool                                  LockSessionStates                             ();
    bool                                  UnLockSessionStates                           ();

    /** NetConn retries over configured DIOSTREAM(s) — UART/TCPIP setup stays in Ini; recover uses DIOSTREAM API only. */
    bool                                  DIOStream_IsReady                             ();
    bool                                  DIOStream_TryRecover                          ();
    bool                                  DIOStream_GetStatusText                       (XSTRING& text);

    DIOCOREPROTOCOL*                      CreateProtocol                                (DIOCOREPROTOCOL_CONNECTION* connection, DIOSTREAM* diostream);

    virtual bool                          GenerateAuthenticationResponse                (XBUFFER& autentication_challange, XBUFFER& autentication_response);

    #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
    virtual bool                          FileTransfer_Allow                            (DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XSTRING& origin, XSTRING& destination);
    #endif

  protected:

    virtual bool                          Received_AllUpdateClassMessages               (DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message);

    virtual bool                          InterceptViewerUpdate                         (XCHAR* classname,
                                                                                         DIOCOREPROTOCOL_CONNECTION* producerconnection,
                                                                                         DIOCOREPROTOCOL_CONNECTION* viewerconnection,
                                                                                         XSERIALIZABLE* sourcedata,
                                                                                         XSERIALIZABLE* viewerdata);

  private:

    virtual void                          HandleEvent_CoreProtocolConnectionsManager    (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);

    bool                                  BindConnectionProtocolSchema                  (DIOCOREPROTOCOL_CONNECTION* connection);
    bool                                  PrepareProtocolsForConnection                 (DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses);
    bool                                  PrepareProtocol1                              (DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly);
    bool                                  PrepareProtocol2                              (DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly);
    NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS* EnsureConnectionProtocols                 (DIOCOREPROTOCOL_CONNECTION* connection);

    bool                                  EnqueueViewerUpdate                           (DIOCOREPROTOCOL_CONNECTION* viewerconnection, XCHAR* classname, XBUFFER& content);
    bool                                  SendViewerUpdate                              (DIOCOREPROTOCOL_CONNECTION* viewerconnection, XCHAR* classname, XBUFFER& content);

    #ifdef DIO_STREAMTLS_ACTIVE
    static bool                           LoadFileBuffer                                (XCHAR* relativeorabsolute, XBUFFER& out);
    static bool                           ApplyLocalCredentials                         (DIOSTREAMTLSCONFIG* config, XCHAR* certificatepath, XCHAR* privatekeypath, XCHAR* password, bool validateserverleaf);
    static bool                           ApplyTrustedRoots                             (DIOSTREAMTLSCONFIG* config, XCHAR* trustedrootpath, bool forclientauth);
    static bool                           ApplyTLSCredentials                           (DIOSTREAMTLSCONFIG* config, bool isserver, bool mtls);
    #endif

    void                                  Clean                                         ();

    bool                                                                protocol1_enabled;
    bool                                                                protocol2_enabled;

    NETCONN_COREPROTOCOL_IVIEWERRELAY*                                  viewerrelay;
    bool                                                                ownsviewerrelay;

    XMUTEX*                                                             sessionstates_xmutex;
    bool                                                                suppress_viewer_sync;
    XDWORD                                                              diostream_recover_attempts;
    XDWORD                                                              diostream_last_log_attempt;

    XVECTOR<NETCONN_COREPROTOCOL_VIEWERRELAYQUEUEITEM*>                 viewerrelayqueue;
    XMAP<DIOCOREPROTOCOL_CONNECTION*, NETCONN_COREPROTOCOL_CONNECTIONPROTOCOLS*> connectionprotocols;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
