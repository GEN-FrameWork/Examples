/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_State_Sensor.cpp
*
* @class      NETCONN_STATE_SENSOR
* @brief      Protocol-2 sensor state data container (NetConn example).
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

#include "NetConn_State_Sensor.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_SENSOR::NETCONN_STATE_SENSOR()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_SENSOR::NETCONN_STATE_SENSOR()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_SENSOR::~NETCONN_STATE_SENSOR()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_SENSOR::~NETCONN_STATE_SENSOR()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD NETCONN_STATE_SENSOR::GetTemperature()
* @brief      Gets the temperature.
* @ingroup    EXAMPLES
*
* @return     XDWORD : Requested value.
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD NETCONN_STATE_SENSOR::GetTemperature()
{
  return temperature;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_STATE_SENSOR::SetTemperature(XDWORD temperature)
* @brief      Sets the temperature.
* @ingroup    EXAMPLES
*
* @param[in]  temperature : Temperature value to set.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_STATE_SENSOR::SetTemperature(XDWORD temperature)
{
  this->temperature = temperature;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD NETCONN_STATE_SENSOR::GetHumidity()
* @brief      Gets the humidity.
* @ingroup    EXAMPLES
*
* @return     XDWORD : Requested value.
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD NETCONN_STATE_SENSOR::GetHumidity()
{
  return humidity;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_STATE_SENSOR::SetHumidity(XDWORD humidity)
* @brief      Sets the humidity.
* @ingroup    EXAMPLES
*
* @param[in]  humidity : Humidity value to set.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_STATE_SENSOR::SetHumidity(XDWORD humidity)
{
  this->humidity = humidity;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_STATE_SENSOR::Serialize()
* @brief      Serializes the object data.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_STATE_SENSOR::Serialize()
{
  Primitive_Add<XDWORD>(temperature, NETCONN_STATE_SENSOR_TEMPERATURE_STR);
  Primitive_Add<XDWORD>(humidity   , NETCONN_STATE_SENSOR_HUMIDITY_STR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_STATE_SENSOR::Deserialize()
* @brief      Deserializes the object data.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_STATE_SENSOR::Deserialize()
{
  Primitive_Extract<XDWORD>(temperature, NETCONN_STATE_SENSOR_TEMPERATURE_STR);
  Primitive_Extract<XDWORD>(humidity   , NETCONN_STATE_SENSOR_HUMIDITY_STR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_STATE_SENSOR::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_STATE_SENSOR::Clean()
{
  temperature = 0;
  humidity    = 0;
}
