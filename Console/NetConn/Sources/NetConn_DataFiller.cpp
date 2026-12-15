/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_DataFiller.cpp
*
* @class      NETCONN_DATAFILLER
* @brief      Fills NetConn state containers (outside the containers themselves).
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

#include "NetConn_DataFiller.h"

#include "NetConn_State_Agent.h"
#include "NetConn_State_Test.h"
#include "NetConn_State_Sensor.h"
#include "NetConn_State_Device.h"

#include "XSystem.h"
#include "XFactory.h"
#include "XRand.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_DATAFILLER::FillAgentState(NETCONN_STATE_AGENT* agentstate)
* @brief      Fills agent state from system memory info.
* @ingroup    EXAMPLES
*
* @param[in]  agentstate : Agent state container to fill.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_DATAFILLER::FillAgentState(NETCONN_STATE_AGENT* agentstate)
{
  if(!agentstate)
    {
      return false;
    }

  XDWORD total_memory = 0;
  XDWORD free_memory  = 0;

  GEN_XSYSTEM.GetMemoryInfo(total_memory, free_memory);
  agentstate->SetTotalMemory(total_memory);
  agentstate->SetFreeMemory(free_memory);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_DATAFILLER::FillTestState(NETCONN_STATE_TEST* teststate)
* @brief      Fills test state with random demo values.
* @ingroup    EXAMPLES
*
* @param[in]  teststate : Test state container to fill.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_DATAFILLER::FillTestState(NETCONN_STATE_TEST* teststate)
{
  if(!teststate)
    {
      return false;
    }

  XRAND* rand = GEN_XFACTORY.CreateRand();
  if(!rand)
    {
      return false;
    }

  rand->Ini();
  teststate->SetNumber((XDWORD)rand->Between(0, 1024));

  switch(rand->Between(0, 3))
    {
      case  0 : teststate->GetString()->Set(NL("hello, how are you?"));  break;
      case  1 : teststate->GetString()->Set(NL("hello, Tests 1"));       break;
      case  2 : teststate->GetString()->Set(NL("hello, Tests 2"));       break;
      case  3 : teststate->GetString()->Set(NL("hello, Tests 3"));       break;
    }

  GEN_XFACTORY.DeleteRand(rand);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_DATAFILLER::FillSensorState(NETCONN_STATE_SENSOR* sensorstate)
* @brief      Fills sensor state with random demo values.
* @ingroup    EXAMPLES
*
* @param[in]  sensorstate : Sensor state container to fill.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_DATAFILLER::FillSensorState(NETCONN_STATE_SENSOR* sensorstate)
{
  if(!sensorstate)
    {
      return false;
    }

  XRAND* rand = GEN_XFACTORY.CreateRand();
  if(!rand)
    {
      return false;
    }

  rand->Ini();
  sensorstate->SetTemperature((XDWORD)rand->Between(150, 350));
  sensorstate->SetHumidity((XDWORD)rand->Between(300, 800));
  GEN_XFACTORY.DeleteRand(rand);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_DATAFILLER::FillDeviceState(NETCONN_STATE_DEVICE* devicestate)
* @brief      Fills device state with random demo values.
* @ingroup    EXAMPLES
*
* @param[in]  devicestate : Device state container to fill.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_DATAFILLER::FillDeviceState(NETCONN_STATE_DEVICE* devicestate)
{
  if(!devicestate)
    {
      return false;
    }

  XRAND* rand = GEN_XFACTORY.CreateRand();
  if(!rand)
    {
      return false;
    }

  rand->Ini();
  devicestate->GetDeviceName()->Format(NL("sensor-%03d"), rand->Between(0, 999));
  devicestate->SetErrorCode((XDWORD)rand->Between(0, 4));
  GEN_XFACTORY.DeleteRand(rand);

  return true;
}
