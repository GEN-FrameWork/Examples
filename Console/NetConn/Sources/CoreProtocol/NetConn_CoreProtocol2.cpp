/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_CoreProtocol2.cpp
*
* @class      NETCONN_COREPROTOCOL2
* @brief      Protocol "2" module (group/subgroup, sensor state, device state, commands, update classes).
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

#include "NetConn_CoreProtocol2.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_Connection.h"
#include "DIOCoreProtocol_ConnectionsManager.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL2::NETCONN_COREPROTOCOL2()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL2::NETCONN_COREPROTOCOL2()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL2::~NETCONN_COREPROTOCOL2()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL2::~NETCONN_COREPROTOCOL2()
{
  ReleaseSessionStates();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XCHAR* NETCONN_COREPROTOCOL2::GetProtocolID()
* @brief      Gets the wire protocol id ("2").
* @ingroup    EXAMPLES
*
* @return     XCHAR* : Protocol id string.
*
*---------------------------------------------------------------------------------------------------------------------*/
XCHAR* NETCONN_COREPROTOCOL2::GetProtocolID()
{
  return NETCONN_COREPROTOCOL_PROTOCOL_ID_2;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::PrepareConnection(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
* @brief      Ensures session states, binds update classes, and registers protocol-2 commands.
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
bool NETCONN_COREPROTOCOL2::PrepareConnection(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL* protocol, bool ownssessionclasses, bool sinkonly)
{
  if(!connection || !protocol)
    {
      return false;
    }

  if(!EnsureSessionStates(ownssessionclasses))
    {
      return false;
    }

  if(!RegisterCommands(protocol))
    {
      return false;
    }

  return BindUpdateClasses(protocol, sinkonly);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::HandleCommand(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handles protocol-2 command responses (getversion, sensorstatus).
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true when this module handled the command; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::HandleCommand(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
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

              case NETCONN_COREPROTOCOL_COMMAND_TYPE_SENSORSTATUS : return CommandResponse_SensorStatus(event);
            }
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::HandleUpdateClass(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handles protocol-2 UpdateClass deserialize responses (sensorstate, devicestate).
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true when this module handled the update class; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::HandleUpdateClass(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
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

  if(!message->GetHeader()->GetOperationParam()->Compare(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, true))
    {
      if(!devicestate)
        {
          return false;
        }

      return DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(message, devicestate);
    }

  if(!message->GetHeader()->GetOperationParam()->Compare(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, true))
    {
      if(!sensorstate)
        {
          return false;
        }

      return DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(message, sensorstate);
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_SENSOR* NETCONN_COREPROTOCOL2::GetSensorState()
* @brief      Gets the sensor state session object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_SENSOR* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_SENSOR* NETCONN_COREPROTOCOL2::GetSensorState()
{
  return sensorstate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_DEVICE* NETCONN_COREPROTOCOL2::GetDeviceState()
* @brief      Gets the device state session object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_DEVICE* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_DEVICE* NETCONN_COREPROTOCOL2::GetDeviceState()
{
  return devicestate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::AttachStates(NETCONN_STATE_SENSOR* sensorstate, NETCONN_STATE_DEVICE* devicestate)
* @brief      Attaches client-owned protocol-2 session states (this module does not delete them).
* @ingroup    EXAMPLES
*
* @param[in]  sensorstate : Sensor state owned by the client.
* @param[in]  devicestate : Device state owned by the client.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::AttachStates(NETCONN_STATE_SENSOR* sensorstate, NETCONN_STATE_DEVICE* devicestate)
{
  ReleaseSessionStates();

  this->sensorstate      = sensorstate;
  this->devicestate      = devicestate;
  ownssessionclasses     = false;
  updateclassesbound     = false;

  return (sensorstate && devicestate);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::EnsureSessionStates(bool ownssessionclasses)
* @brief      Ensures protocol-2 session states exist (creates them when missing).
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  ownssessionclasses : true when this module deletes the states it creates.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::EnsureSessionStates(bool ownssessionclasses)
{
  if(sensorstate && devicestate)
    {
      return true;
    }

  if(sensorstate || devicestate)
    {
      return false;
    }

  NETCONN_STATE_SENSOR* sensor = GEN_NEW NETCONN_STATE_SENSOR();
  NETCONN_STATE_DEVICE* device = GEN_NEW NETCONN_STATE_DEVICE();

  if(!sensor || !device)
    {
      GEN_DELETE sensor;
      GEN_DELETE device;
      return false;
    }

  this->sensorstate        = sensor;
  this->devicestate        = device;
  this->ownssessionclasses = ownssessionclasses;
  this->updateclassesbound = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::BindUpdateClasses(DIOCOREPROTOCOL* protocol, bool sinkonly)
* @brief      Binds protocol-2 update classes. Sink connections do not require an initial update.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  protocol : Protocol instance that receives UpdateClass_Add.
* @param[in]  sinkonly : true when RequiredInitialUpdate must be false.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::BindUpdateClasses(DIOCOREPROTOCOL* protocol, bool sinkonly)
{
  if(!protocol)
    {
      return false;
    }

  if(updateclassesbound)
    {
      return true;
    }

  if(!sensorstate || !devicestate)
    {
      return false;
    }

  bool sensoradded = protocol->UpdateClass_Add(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, sensorstate, !sinkonly, sinkonly?0:30, DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE);
  bool deviceadded = protocol->UpdateClass_Add(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, devicestate, !sinkonly, 0, DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE);

  if(!sensoradded && !protocol->UpdateClass_Get(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE))
    {
      return false;
    }

  if(!deviceadded && !protocol->UpdateClass_Get(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE))
    {
      return false;
    }

  updateclassesbound = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::RegisterCommands(DIOCOREPROTOCOL* protocol)
* @brief      Registers protocol-2 commands (getversion, sensorstatus).
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  protocol : Protocol instance that receives Commands_Add.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::RegisterCommands(DIOCOREPROTOCOL* protocol)
{
  if(!protocol)
    {
      return false;
    }

  if(!RegisterCommand(protocol, NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION, NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_GETVERSION, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_BOTH))
    {
      return false;
    }

  return RegisterCommand(protocol, NETCONN_COREPROTOCOL_COMMAND_TYPE_SENSORSTATUS, NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_SENSORSTATUS, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL2::RegisterCommand(DIOCOREPROTOCOL* protocol, XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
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
bool NETCONN_COREPROTOCOL2::RegisterCommand(DIOCOREPROTOCOL* protocol, XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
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
* @fn         bool NETCONN_COREPROTOCOL2::CommandResponse_GetVersion(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Protocol-2 getversion command response.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::CommandResponse_GetVersion(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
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
* @fn         bool NETCONN_COREPROTOCOL2::CommandResponse_SensorStatus(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Protocol-2 sensorstatus command response.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL2::CommandResponse_SensorStatus(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event || !event->GetContentResponseString())
    {
      return false;
    }

  if(sensorstate && devicestate && devicestate->GetDeviceName())
    {
      event->GetContentResponseString()->Format(NL("sensorstatus temp=%u hum=%u device=%s err=%u"),
                                                sensorstate->GetTemperature(),
                                                sensorstate->GetHumidity(),
                                                devicestate->GetDeviceName()->Get(),
                                                devicestate->GetErrorCode());
    }
   else
    {
      event->GetContentResponseString()->Format(NL("sensorstatus (no data)"));
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL2::ReleaseSessionStates()
* @brief      Releases owned protocol-2 session state pointers.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL2::ReleaseSessionStates()
{
  if(ownssessionclasses)
    {
      GEN_DELETE sensorstate;
      GEN_DELETE devicestate;
    }

  sensorstate        = NULL;
  devicestate        = NULL;
  ownssessionclasses = false;
  updateclassesbound = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL2::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL2::Clean()
{
  sensorstate        = NULL;
  devicestate        = NULL;
  ownssessionclasses = false;
  updateclassesbound = false;
}
