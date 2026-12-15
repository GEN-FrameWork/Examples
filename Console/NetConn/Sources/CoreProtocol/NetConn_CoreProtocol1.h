/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_CoreProtocol1.h
*
* @class      NETCONN_COREPROTOCOL1
* @brief      Protocol "1" module (group/subgroup state, agent state, test state, commands, update classes).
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
#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"

#include "NetConn_CoreProtocol_Defines.h"
#include "NetConn_State_GroupSubGroup.h"
#include "NetConn_State_Agent.h"
#include "NetConn_State_Test.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL;
class DIOCOREPROTOCOL_CONNECTION;

class NETCONN_COREPROTOCOL1
{
  public:
                                          NETCONN_COREPROTOCOL1                  ();
                                         ~NETCONN_COREPROTOCOL1                  ();

    XCHAR*                                GetProtocolID                           ();

    bool                                  PrepareConnection                       (DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly);

    bool                                  HandleCommand                           (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);
    bool                                  HandleUpdateClass                       (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);

    NETCONN_STATE_AGENT*                  GetAgentState                           ();
    NETCONN_STATE_TEST*                   GetTestState                            ();
    NETCONN_STATE_GROUPSUBGROUP*          GetGroupSubGroupState                   ();

    bool                                  AttachStates                            (NETCONN_STATE_AGENT* agentstate, NETCONN_STATE_TEST* teststate);

  private:

    bool                                  EnsureSessionStates                     (bool ownssessionclasses);
    bool                                  BindUpdateClasses                       (DIOCOREPROTOCOL* protocol, bool sinkonly);
    bool                                  RegisterCommands                        (DIOCOREPROTOCOL* protocol);
    bool                                  RegisterCommand                         (DIOCOREPROTOCOL* protocol, XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode);

    bool                                  CommandResponse_GetVersion              (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);
    bool                                  CommandResponse_OtherCommand            (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event);

    void                                  ReleaseSessionStates                    ();
    void                                  Clean                                   ();

    NETCONN_STATE_AGENT*                  agentstate;
    NETCONN_STATE_TEST*                   teststate;
    NETCONN_STATE_GROUPSUBGROUP*          groupsubgroupstate;
    bool                                  ownssessionclasses;
    bool                                  ownsgroupsubgroupstate;
    bool                                  updateclassesbound;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
