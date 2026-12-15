/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_State_Device.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XString.h"
#include "XSerializable.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define NETCONN_STATE_DEVICE_NAME_STR       NL("device_name")
#define NETCONN_STATE_DEVICE_ERRORCODE_STR  NL("error_code")

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class NETCONN_STATE_DEVICE : public XSERIALIZABLE
{
  public:
                    NETCONN_STATE_DEVICE              ();
    virtual        ~NETCONN_STATE_DEVICE              ();

    XSTRING*        GetDeviceName                     ();
    XDWORD          GetErrorCode                      ();
    void            SetErrorCode                      (XDWORD errorcode);

    bool            Serialize                         ();
    bool            Deserialize                       ();

  private:

    void            Clean                             ();

    XSTRING         device_name;
    XDWORD          error_code;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
