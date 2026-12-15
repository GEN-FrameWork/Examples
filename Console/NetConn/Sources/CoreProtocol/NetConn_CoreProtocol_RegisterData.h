/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CoreProtocol_RegisterData.h
* 
* @class      NETCONN_COREPROTOCOL_REGISTERDATA
* @brief      Net Connection Core Protocol Register Data class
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

#include "DIOCoreProtocol_RegisterData.h"

#include "NetConn_AgentState.h"
#include "NetConn_TestUpdateClass.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define NETCONN_COREPROTOCOL_REGISTERDATA_HEADER_VAR_GROUP       NL("group")
#define NETCONN_COREPROTOCOL_REGISTERDATA_HEADER_VAR_SUBGROUP    NL("subgroup")



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL_CONNECTION;

class NETCONN_COREPROTOCOL_REGISTERDATA : public DIOCOREPROTOCOL_REGISTERDATA
{
  public:
                            NETCONN_COREPROTOCOL_REGISTERDATA       ();
    virtual                ~NETCONN_COREPROTOCOL_REGISTERDATA       ();

    static NETCONN_COREPROTOCOL_REGISTERDATA* GetFromConnection     (DIOCOREPROTOCOL_CONNECTION* connection);

    bool                    InitializeData                          (bool isserver);

    XSTRING*                GetGroup                                ();
    XSTRING*                GetSubGroup                             ();

    NETCONN_AGENTSTATE*     GetAgentState                           ();
    void                    SetAgentState                           (NETCONN_AGENTSTATE* agentstate, bool owns);

    NETCONN_TESTUPDATECLASS* GetTestUpdateClass                      ();
    void                    SetTestUpdateClass                      (NETCONN_TESTUPDATECLASS* testupdateclass, bool owns);
    
    bool                    Serialize                               ();    
    bool                    Deserialize                             ();  

  private:

    void                    Clean                                   ();
  
    XSTRING                 group;
    XSTRING                 subgroup;

    // Session live classes (UpdateClass channel). Not part of REGISTERDATA wire Serialize.
    NETCONN_AGENTSTATE*     agentstate;
    NETCONN_TESTUPDATECLASS* testupdateclass;
    bool                    ownssessionclasses;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
