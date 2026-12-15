/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn_CoreProtocol_RegisterData.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "NetConn_CoreProtocol_RegisterData.h"

#include "DIOCoreProtocol_Connection.h"

#include "XSystem.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_REGISTERDATA::NETCONN_COREPROTOCOL_REGISTERDATA()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_REGISTERDATA::NETCONN_COREPROTOCOL_REGISTERDATA()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_REGISTERDATA::~NETCONN_COREPROTOCOL_REGISTERDATA()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_REGISTERDATA::~NETCONN_COREPROTOCOL_REGISTERDATA()
{
  if(ownssessionclasses)
    {
      delete agentstate;
      delete testupdateclass;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_REGISTERDATA* NETCONN_COREPROTOCOL_REGISTERDATA::GetFromConnection(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Typed NetConn RegisterData for a connection (NULL if missing).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_REGISTERDATA* NETCONN_COREPROTOCOL_REGISTERDATA::GetFromConnection(DIOCOREPROTOCOL_CONNECTION* connection)
{
  if(!connection)
    {
      return NULL;
    }

  return (NETCONN_COREPROTOCOL_REGISTERDATA*)connection->GetRegisterData();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_REGISTERDATA::InitializeData(bool isserver)
* @brief      Initialize data.
* @ingroup    EXAMPLES
*
* @param[in]  isserver : true when the connection manager works as server; false when it works as client.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_REGISTERDATA::InitializeData(bool isserver)
{
  DIOCOREPROTOCOL_REGISTERDATA::InitializeData(isserver);

  if(isserver)
    {      
      group    = NL("Main Group");
      subgroup = NL("Sub Group");
    }

  // Base InitializeData fills machine/user fields on the client only; server still succeeds here.
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_COREPROTOCOL_REGISTERDATA::GetGroup()
* @brief      Gets the group.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_COREPROTOCOL_REGISTERDATA::GetGroup()
{
  return &group;
}
    

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_COREPROTOCOL_REGISTERDATA::GetSubGroup()
* @brief      Gets the sub group.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_COREPROTOCOL_REGISTERDATA::GetSubGroup()
{
  return &subgroup;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_AGENTSTATE* NETCONN_COREPROTOCOL_REGISTERDATA::GetAgentState()
* @brief      Gets the session agent state (UpdateClass channel; not REGISTERDATA wire).
* @ingroup    EXAMPLES
*
* @return     NETCONN_AGENTSTATE* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_AGENTSTATE* NETCONN_COREPROTOCOL_REGISTERDATA::GetAgentState()
{
  return agentstate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_REGISTERDATA::SetAgentState(NETCONN_AGENTSTATE* agentstate, bool owns)
* @brief      Sets the session agent state.
* @ingroup    EXAMPLES
*
* @param[in]  agentstate : Agent state instance.
* @param[in]  owns : true when this RegisterData deletes the instance on destroy.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_REGISTERDATA::SetAgentState(NETCONN_AGENTSTATE* agentstate, bool owns)
{
  this->agentstate = agentstate;
  ownssessionclasses = owns;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_TESTUPDATECLASS* NETCONN_COREPROTOCOL_REGISTERDATA::GetTestUpdateClass()
* @brief      Gets the session test update class (UpdateClass channel; not REGISTERDATA wire).
* @ingroup    EXAMPLES
*
* @return     NETCONN_TESTUPDATECLASS* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_TESTUPDATECLASS* NETCONN_COREPROTOCOL_REGISTERDATA::GetTestUpdateClass()
{
  return testupdateclass;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_REGISTERDATA::SetTestUpdateClass(NETCONN_TESTUPDATECLASS* testupdateclass, bool owns)
* @brief      Sets the session test update class.
* @ingroup    EXAMPLES
*
* @param[in]  testupdateclass : Test update class instance.
* @param[in]  owns : true when this RegisterData deletes the instance on destroy.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_REGISTERDATA::SetTestUpdateClass(NETCONN_TESTUPDATECLASS* testupdateclass, bool owns)
{
  this->testupdateclass = testupdateclass;
  ownssessionclasses = owns;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_REGISTERDATA::Serialize()
* @brief      Serializes the object data (identity only: base + group/subgroup).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_REGISTERDATA::Serialize()
{ 
  bool status = DIOCOREPROTOCOL_REGISTERDATA::Serialize();

  Primitive_Add<XSTRING*>(&group   , NETCONN_COREPROTOCOL_REGISTERDATA_HEADER_VAR_GROUP);  
  Primitive_Add<XSTRING*>(&subgroup, NETCONN_COREPROTOCOL_REGISTERDATA_HEADER_VAR_SUBGROUP);  

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_COREPROTOCOL_REGISTERDATA::Deserialize()
* @brief      Deserializes the object data (identity only: base + group/subgroup).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_COREPROTOCOL_REGISTERDATA::Deserialize()
{   
  bool status = DIOCOREPROTOCOL_REGISTERDATA::Deserialize();

  Primitive_Extract<XSTRING>(group   , NETCONN_COREPROTOCOL_REGISTERDATA_HEADER_VAR_GROUP);
  Primitive_Extract<XSTRING>(subgroup, NETCONN_COREPROTOCOL_REGISTERDATA_HEADER_VAR_SUBGROUP);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_COREPROTOCOL_REGISTERDATA::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_COREPROTOCOL_REGISTERDATA::Clean()
{
  agentstate         = NULL;
  testupdateclass    = NULL;
  ownssessionclasses = false;
}
