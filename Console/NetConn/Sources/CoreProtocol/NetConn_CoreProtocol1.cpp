/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_CoreProtocol1.cpp
*
* @class      NETCONN_COREPROTOCOL1
* @brief      Protocol "1" module (group/subgroup, agent state, test state, commands, update classes).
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

#include "NetConn_CoreProtocol1.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_Connection.h"
#include "DIOCoreProtocol_ConnectionsManager.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL1::NETCONN_COREPROTOCOL1()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL1::NETCONN_COREPROTOCOL1()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL1::~NETCONN_COREPROTOCOL1()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL1::~NETCONN_COREPROTOCOL1()
{
  ReleaseSessionStates();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XCHAR* NETCONN_COREPROTOCOL1::GetProtocolID()
* @brief      Gets the wire protocol id ("1").
* @ingroup    EXAMPLES
*
* @return     XCHAR* : Protocol id string.
*
*---------------------------------------------------------------------------------------------------------------------*/
XCHAR* NETCONN_COREPROTOCOL1::GetProtocolID()
{
  return NETCONN_COREPROTOCOL_PROTOCOL_ID_1;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::PrepareConnection(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
* @brief      Ensures session states, binds update classes, and registers protocol-1 commands.
* @ingroup    EXAMPLES
*
* @param[in]  connection : Connection that receives this session module.
* @param[in]  protocol : Protocol instance that receives commands and update classes.
* @param[in]  ownssessionclasses : true when this module deletes session states it creates.
* @param[in]  sinkonly : true when the connection only receives (viewer).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::PrepareConnection(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
{
  if(!connection || !protocol)
    {
      return false;
    }

  if(!EnsureSessionStates(ownssessionclasses))
    {
      return false;
    }

  // Producers publish Producer Type 1 / Agent. Sinks keep whatever the module already holds.
  if(!sinkonly && groupsubgroupstate)
    {
      groupsubgroupstate->GetGroup()->Set(NETCONN_COREPROTOCOL1_GROUP);
      groupsubgroupstate->GetSubGroup()->Set(NETCONN_COREPROTOCOL1_SUBGROUP);
    }

  if(!RegisterCommands(protocol))
    {
      return false;
    }

  return BindUpdateClasses(protocol, sinkonly);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::HandleCommand(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handles protocol-1 command responses (getversion, othercommand).
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true when this module handled the command; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::HandleCommand(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event)
    {
      return false;
    }

  DIOCOREPROTOCOL_MESSAGE* message = event->GetMsg();
  if(!message || !message->GetHeader() || !message->GetHeader()->GetOperationParam())
    {
      return false;
    }

  DIOCOREPROTOCOL_CONNECTION* connection = event->GetConnection();
  if(!connection)
    {
      return false;
    }

  DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
  if(!protocol || !protocol->Commands_GetAll())
    {
      return false;
    }

  for(XDWORD c=DIOCOREPROTOCOL_COMMAND_TYPE_LASTINTERNAL; c<protocol->Commands_GetAll()->GetSize()+1; c++)
    {
      XCHAR* command = protocol->Commands_Get(c);
      if(command && !message->GetHeader()->GetOperationParam()->Compare(command, true))
        {
          switch(c)
            {
              case NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION   : return CommandResponse_GetVersion(event);

              case NETCONN_COREPROTOCOL_COMMAND_TYPE_OTHERCOMMAND : return CommandResponse_OtherCommand(event);
            }
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::HandleUpdateClass(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handles protocol-1 UpdateClass deserialize responses (agentstate, teststate, groupsubgroupstate).
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true when this module handled the update class; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::HandleUpdateClass(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event)
    {
      return false;
    }

  DIOCOREPROTOCOL_MESSAGE* message = event->GetMsg();
  if(!message || !message->GetHeader() || !message->GetHeader()->GetOperationParam())
    {
      return false;
    }

  // Confirm / response payloads are not State; never deserialize them into session objects.
  if(message->GetHeader()->GetMessageType() == DIOCOREPROTOCOL_HEADER_MESSAGETYPE_RESPONSE)
    {
      return false;
    }

  if(!message->GetHeader()->GetOperationParam()->Compare(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, true))
    {
      if(!teststate)
        {
          return false;
        }

      return DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(message, teststate);
    }

  if(!message->GetHeader()->GetOperationParam()->Compare(NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE, true))
    {
      if(!agentstate)
        {
          return false;
        }

      return DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(message, agentstate);
    }

  if(!message->GetHeader()->GetOperationParam()->Compare(NETCONN_COREPROTOCOL_UPDATECLASS_GROUPSUBGROUPSTATE, true))
    {
      if(!groupsubgroupstate)
        {
          return false;
        }

      return DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(message, groupsubgroupstate);
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_AGENT* NETCONN_COREPROTOCOL1::GetAgentState()
* @brief      Gets the agent state session object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_AGENT* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_AGENT* NETCONN_COREPROTOCOL1::GetAgentState()
{
  return agentstate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_TEST* NETCONN_COREPROTOCOL1::GetTestState()
* @brief      Gets the test state session object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_TEST* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_TEST* NETCONN_COREPROTOCOL1::GetTestState()
{
  return teststate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_GROUPSUBGROUP* NETCONN_COREPROTOCOL1::GetGroupSubGroupState()
* @brief      Gets the group / subgroup state session object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_GROUPSUBGROUP* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_GROUPSUBGROUP* NETCONN_COREPROTOCOL1::GetGroupSubGroupState()
{
  return groupsubgroupstate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::AttachStates(NETCONN_STATE_AGENT* agentstate, NETCONN_STATE_TEST* teststate)
* @brief      Attaches client-owned protocol-1 session states (this module does not delete them).
* @ingroup    EXAMPLES
*
* @param[in]  agentstate : Agent state owned by the client.
* @param[in]  teststate : Test state owned by the client.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::AttachStates(NETCONN_STATE_AGENT* agentstate, NETCONN_STATE_TEST* teststate)
{
  ReleaseSessionStates();

  this->agentstate       = agentstate;
  this->teststate        = teststate;
  ownssessionclasses     = false;
  updateclassesbound     = false;

  return (agentstate && teststate);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::EnsureSessionStates(bool ownssessionclasses)
* @brief      Ensures protocol-1 session states exist (creates them when missing).
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  ownssessionclasses : true when this module deletes the states it creates.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::EnsureSessionStates(bool ownssessionclasses)
{
  if(agentstate && teststate)
    {
      if(!groupsubgroupstate)
        {
          groupsubgroupstate = GEN_NEW NETCONN_STATE_GROUPSUBGROUP();
          if(!groupsubgroupstate)
            {
              return false;
            }

          ownsgroupsubgroupstate = true;
        }

      return true;
    }

  if(agentstate || teststate || groupsubgroupstate)
    {
      return false;
    }

  NETCONN_STATE_AGENT*         agent = GEN_NEW NETCONN_STATE_AGENT();
  NETCONN_STATE_TEST*          test  = GEN_NEW NETCONN_STATE_TEST();
  NETCONN_STATE_GROUPSUBGROUP* group = GEN_NEW NETCONN_STATE_GROUPSUBGROUP();

  if(!agent || !test || !group)
    {
      GEN_DELETE agent;
      GEN_DELETE test;
      GEN_DELETE group;
      return false;
    }

  this->agentstate              = agent;
  this->teststate               = test;
  this->groupsubgroupstate      = group;
  this->ownssessionclasses      = ownssessionclasses;
  this->ownsgroupsubgroupstate  = true;
  this->updateclassesbound      = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::BindUpdateClasses(DIOCOREPROTOCOL* protocol, bool sinkonly)
* @brief      Binds protocol-1 update classes. Sink connections do not require an initial update.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  protocol : Protocol instance that receives UpdateClass_Add.
* @param[in]  sinkonly : true when RequiredInitialUpdate must be false.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::BindUpdateClasses(DIOCOREPROTOCOL* protocol, bool sinkonly)
{
  if(!protocol)
    {
      return false;
    }

  if(updateclassesbound)
    {
      return true;
    }

  if(!agentstate || !teststate || !groupsubgroupstate)
    {
      return false;
    }

  // Sink connections (viewer) only receive; producers require the initial UpdateClass push.
  // TESTSTATE first: ManagerUpdateClasses sends required initials in bind order; a slow/failed
  // AGENTSTATE RPC must not delay the UI-visible TestState (server/viewer showed 0,"" for a while).
  bool testadded  = protocol->UpdateClass_Add(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, teststate, !sinkonly, 0, DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE);
  bool groupadded = protocol->UpdateClass_Add(NETCONN_COREPROTOCOL_UPDATECLASS_GROUPSUBGROUPSTATE, groupsubgroupstate, !sinkonly, 0, DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE);
  bool agentadded = protocol->UpdateClass_Add(NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE, agentstate, !sinkonly, sinkonly?0:180, sinkonly?DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE:0);

  if(!agentadded && !protocol->UpdateClass_Get(NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE))
    {
      return false;
    }

  if(!testadded && !protocol->UpdateClass_Get(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE))
    {
      return false;
    }

  if(!groupadded && !protocol->UpdateClass_Get(NETCONN_COREPROTOCOL_UPDATECLASS_GROUPSUBGROUPSTATE))
    {
      return false;
    }

  updateclassesbound = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::RegisterCommands(DIOCOREPROTOCOL* protocol)
* @brief      Registers protocol-1 commands (getversion, othercommand).
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  protocol : Protocol instance that receives Commands_Add.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::RegisterCommands(DIOCOREPROTOCOL* protocol)
{
  if(!protocol)
    {
      return false;
    }

  if(!RegisterCommand(protocol, NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION, NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_GETVERSION, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_BOTH))
    {
      return false;
    }

  return RegisterCommand(protocol, NETCONN_COREPROTOCOL_COMMAND_TYPE_OTHERCOMMAND, NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_OTHERCOMMAND, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::RegisterCommand(DIOCOREPROTOCOL* protocol, XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
* @brief      Adds one command, treating an already-registered type as success.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  protocol : Protocol instance that receives Commands_Add.
* @param[in]  type : Command type.
* @param[in]  command : Command name on the wire.
* @param[in]  bidirectionalitymode : Who may send the command.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::RegisterCommand(DIOCOREPROTOCOL* protocol, XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
{
  if(!protocol || !command)
    {
      return false;
    }

  if(protocol->Commands_Add(type, command, bidirectionalitymode))
    {
      return true;
    }

  return (protocol->Commands_Get(type) != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::CommandResponse_GetVersion(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Protocol-1 getversion command response.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::CommandResponse_GetVersion(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event || !event->GetContentResponseString())
    {
      return false;
    }

  event->GetContentResponseString()->Format(NL("protocol version %d.%d"), NETCONN_COREPROTOCOL_VERSION, NETCONN_COREPROTOCOL_SUBVERSION);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL1::CommandResponse_OtherCommand(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Protocol-1 othercommand response.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL1::CommandResponse_OtherCommand(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event || !event->GetContentResponseString())
    {
      return false;
    }

  event->GetContentResponseString()->Format(NL("Other command (protocol 1)"));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL1::ReleaseSessionStates()
* @brief      Releases owned protocol-1 session state pointers.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL1::ReleaseSessionStates()
{
  if(ownssessionclasses)
    {
      GEN_DELETE agentstate;
      GEN_DELETE teststate;
    }

  if(ownsgroupsubgroupstate)
    {
      GEN_DELETE groupsubgroupstate;
    }

  agentstate             = NULL;
  teststate              = NULL;
  groupsubgroupstate     = NULL;
  ownssessionclasses     = false;
  ownsgroupsubgroupstate = false;
  updateclassesbound     = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL1::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL1::Clean()
{
  agentstate             = NULL;
  teststate              = NULL;
  groupsubgroupstate     = NULL;
  ownssessionclasses     = false;
  ownsgroupsubgroupstate = false;
  updateclassesbound     = false;
}
