/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_State_Device.cpp
*
* @class      NETCONN_STATE_DEVICE
* @brief      Protocol-2 device state data container (NetConn example).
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

#include "NetConn_State_Device.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_DEVICE::NETCONN_STATE_DEVICE()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_DEVICE::NETCONN_STATE_DEVICE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_DEVICE::~NETCONN_STATE_DEVICE()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_DEVICE::~NETCONN_STATE_DEVICE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_STATE_DEVICE::GetDeviceName()
* @brief      Gets the device name.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_STATE_DEVICE::GetDeviceName()
{
  return &device_name;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD NETCONN_STATE_DEVICE::GetErrorCode()
* @brief      Gets the error code.
* @ingroup    EXAMPLES
*
* @return     XDWORD : Requested value.
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD NETCONN_STATE_DEVICE::GetErrorCode()
{
  return error_code;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_STATE_DEVICE::SetErrorCode(XDWORD errorcode)
* @brief      Sets the error code.
* @ingroup    EXAMPLES
*
* @param[in]  errorcode : Error code value to set.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_STATE_DEVICE::SetErrorCode(XDWORD errorcode)
{
  this->error_code = errorcode;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_STATE_DEVICE::Serialize()
* @brief      Serializes the object data.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_STATE_DEVICE::Serialize()
{
  Primitive_Add<XSTRING*>(&device_name, NETCONN_STATE_DEVICE_NAME_STR);
  Primitive_Add<XDWORD>(error_code    , NETCONN_STATE_DEVICE_ERRORCODE_STR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_STATE_DEVICE::Deserialize()
* @brief      Deserializes the object data.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_STATE_DEVICE::Deserialize()
{
  Primitive_Extract<XSTRING>(device_name, NETCONN_STATE_DEVICE_NAME_STR);
  Primitive_Extract<XDWORD>(error_code , NETCONN_STATE_DEVICE_ERRORCODE_STR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_STATE_DEVICE::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_STATE_DEVICE::Clean()
{
  device_name.Empty();
  error_code = 0;
}
