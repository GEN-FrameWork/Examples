/**-------------------------------------------------------------------------------------------------------------------
*
* @file       NetConn_State_GroupSubGroup.cpp
*
* @class      NETCONN_STATE_GROUPSUBGROUP
* @brief      Group / subgroup data container for a protocol module (NetConn example).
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

#include "NetConn_State_GroupSubGroup.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_GROUPSUBGROUP::NETCONN_STATE_GROUPSUBGROUP()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_GROUPSUBGROUP::NETCONN_STATE_GROUPSUBGROUP()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_GROUPSUBGROUP::~NETCONN_STATE_GROUPSUBGROUP()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_GROUPSUBGROUP::~NETCONN_STATE_GROUPSUBGROUP()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_STATE_GROUPSUBGROUP::GetGroup()
* @brief      Gets the group.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_STATE_GROUPSUBGROUP::GetGroup()
{
  return &group;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* NETCONN_STATE_GROUPSUBGROUP::GetSubGroup()
* @brief      Gets the sub group.
* @ingroup    EXAMPLES
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
XSTRING* NETCONN_STATE_GROUPSUBGROUP::GetSubGroup()
{
  return &subgroup;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_STATE_GROUPSUBGROUP::Serialize()
* @brief      Serializes the object data.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_STATE_GROUPSUBGROUP::Serialize()
{
  Primitive_Add<XSTRING*>(&group    , NETCONN_STATE_GROUPSUBGROUP_GROUP_STR);
  Primitive_Add<XSTRING*>(&subgroup , NETCONN_STATE_GROUPSUBGROUP_SUBGROUP_STR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN_STATE_GROUPSUBGROUP::Deserialize()
* @brief      Deserializes the object data.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN_STATE_GROUPSUBGROUP::Deserialize()
{
  Primitive_Extract<XSTRING>(group    , NETCONN_STATE_GROUPSUBGROUP_GROUP_STR);
  Primitive_Extract<XSTRING>(subgroup , NETCONN_STATE_GROUPSUBGROUP_SUBGROUP_STR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN_STATE_GROUPSUBGROUP::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN_STATE_GROUPSUBGROUP::Clean()
{
  group.Empty();
  subgroup.Empty();
}
