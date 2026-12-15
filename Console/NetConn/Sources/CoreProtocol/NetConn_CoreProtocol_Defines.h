/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_CoreProtocol_Defines.h
*
* @brief      Shared NetConn CoreProtocol defines (version, commands, wire keys).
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

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define NETCONN_COREPROTOCOL_VERSION                  1
#define NETCONN_COREPROTOCOL_SUBVERSION               0

enum NETCONN_COREPROTOCOL_COMMAND_TYPE
{
  NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION         = DIOCOREPROTOCOL_COMMAND_TYPE_LASTINTERNAL ,
  NETCONN_COREPROTOCOL_COMMAND_TYPE_OTHERCOMMAND                                                   , // protocol 1
  NETCONN_COREPROTOCOL_COMMAND_TYPE_SENSORSTATUS                                                   , // protocol 2
};

#define NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_GETVERSION       NL("getversion")
#define NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_OTHERCOMMAND     NL("othercommand")
#define NETCONN_COREPROTOCOL_COMMAND_TYPE_STRING_SENSORSTATUS     NL("sensorstatus")

#define NETCONN_COREPROTOCOL_PROTOCOL_ID_1                         NL("1")
#define NETCONN_COREPROTOCOL_PROTOCOL_ID_2                         NL("2")
#define NETCONN_COREPROTOCOL_PROTOCOL_ID_VIEWER                    NL("viewer")

#define NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE                NL("agentstate")
#define NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE                 NL("teststate")
#define NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE               NL("sensorstate")
#define NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE               NL("devicestate")
#define NETCONN_COREPROTOCOL_UPDATECLASS_GROUPSUBGROUPSTATE        NL("groupsubgroupstate")

#define NETCONN_COREPROTOCOL1_GROUP                                NL("Producer Type 1")
#define NETCONN_COREPROTOCOL1_SUBGROUP                             NL("Agent")

#define NETCONN_COREPROTOCOL_PROTOCOLTYPE_SERVER                   0
#define NETCONN_COREPROTOCOL_PROTOCOLTYPE_1                        1
#define NETCONN_COREPROTOCOL_PROTOCOLTYPE_2                        2
#define NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER                   3

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
