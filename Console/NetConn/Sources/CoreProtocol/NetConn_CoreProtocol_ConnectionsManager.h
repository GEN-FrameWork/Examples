/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CoreProtocol_ConnectionsManager.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_ConnectionsManager.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define NETCONN_COREPROTOCOL_VERSION                  1
#define NETCONN_COREPROTOCOL_SUBVERSION               0

enum NETCONN_COREPROTOCOL_COMMAND_TYPE
{
  NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION         = DIOCOREPROTOCOL_COMMAND_TYPE_LASTINTERNAL ,
  NETCONN_COREPROTOCOL_COMMAND_TYPE_OTHERCOMMAND                                                   ,
};

#define NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_GETVERSION       NL("getversion")
#define NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_OTHERCOMMAND     NL("othercommand")

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


class DIOCOREPROTOCOL_CFG;
class DIOCOREPROTOCOL_CONNECTION;
class DIOCOREPROTOCOL_CONNECTIONSMANAGER;


class NETCONN_COREPROTOCOL_CONNECTIONSMANAGER :  public DIOCOREPROTOCOL_CONNECTIONSMANAGER
{
  public:
                                          NETCONN_COREPROTOCOL_CONNECTIONSMANAGER       ();
                                         ~NETCONN_COREPROTOCOL_CONNECTIONSMANAGER       ();

    bool                                  Ini                                           (bool isserver);
    bool                                  End                                           ();

    DIOCOREPROTOCOL*                      CreateProtocol                                (DIOCOREPROTOCOL_CONNECTION* connection, DIOSTREAM* diostream);

    virtual bool                          GenerateAuthenticationResponse                (XBUFFER& autentication_challange, XBUFFER& autentication_response);
    
  private:

    virtual void                          HandleEvent_CoreProtocolConnectionsManager    (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);

    void                                  Clean                                         ();    
 };




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





