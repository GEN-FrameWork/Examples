/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       NetConn.cpp
* 
* @class      NETCONN
* @brief      Net Connection class (DIOCoreProtocol example)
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

#include "NetConn.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "VersionFrameWork.h"

#include "XPath.h"
#include "XPathsManager.h"
#include "XDateTime.h"
#include "XTimer.h"
#include "XFactory.h"
#include "XSleep.h"
#include "XRand.h"
#include "XDir.h"
#include "XString.h"
#include "XSystem.h"
#include "XLog.h"
#include "XConsole.h"
#include "XFileTXT.h"
#include "XFileCSV.h"
#include "XFileXML.h"
#include "XTranslation.h"
#include "XTranslation_GEN.h"
#include "XScheduler.h"
#include "XScheduler_XEvent.h"
#include "XThread.h"
#include "XThreadCollected.h"
#include "XTrace.h"
#include "XObserver.h"

#include "HashMD5.h"

#include "DIOFactory.h"
#include "DIOStreamCipher.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamIPLocalEnumDevices.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIP.h"
#include "DIOCoreProtocol_Connection.h"
#include "DIOWebClient_XEvent.h"
#include "DIOWebClient.h"

#include "DIOCheckTCPIPConnections.h"
#include "DIOCheckInternetConnection.h"

#include "DIOScraperWeb.h"
#include "DIOScraperWebPublicIP.h"
#include "DIOScraperWebGeolocationIP.h"
#include "DIOScraperWebUserAgentID.h"

#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"

#include "APPFlowLog.h"
#include "APPFlowInternetServices.h"
#include "APPFlowExtended.h"

#include "NetConn_CFG.h"
#include "NetConn_CoreProtocol_ConnectionsManager.h"
#include "NetConn_CoreProtocol_Defines.h"
#include "NetConn_CoreProtocol1.h"
#include "NetConn_CoreProtocol2.h"

#include "NetConn_TranslateID.h"
#include "NetConn_State_Agent.h"
#include "NetConn_State_Test.h"
#include "NetConn_State_Sensor.h"
#include "NetConn_State_Device.h"
#include "NetConn_DataFiller.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

APPLICATIONCREATEINSTANCE(NETCONN, netconn)



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN::NETCONN()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN::NETCONN() : XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN::~NETCONN()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN::~NETCONN()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::InitFSMachine()
* @brief      Initializes the finite state machine.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::InitFSMachine()
{
  if(!AddState( NETCONN_XFSMSTATE_NONE            ,
                NETCONN_XFSMEVENT_INI             , NETCONN_XFSMSTATE_INI             ,
                NETCONN_XFSMEVENT_END             , NETCONN_XFSMSTATE_END             ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( NETCONN_XFSMSTATE_INI             ,
                NETCONN_XFSMEVENT_UPDATE          , NETCONN_XFSMSTATE_UPDATE          ,
                NETCONN_XFSMEVENT_END             , NETCONN_XFSMSTATE_END             ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( NETCONN_XFSMSTATE_UPDATE          ,                
                NETCONN_XFSMEVENT_END             , NETCONN_XFSMSTATE_END             ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( NETCONN_XFSMSTATE_END             ,
                NETCONN_XFSMEVENT_NONE            , NETCONN_XFSMSTATE_NONE            ,
                NETCONN_XFSMEVENT_INI             , NETCONN_XFSMSTATE_INI             ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::AppProc_Ini()
{  
  XSTRING string;
  XSTRING stringresult;
  XPATH   xpathsection;
  XPATH   xpath;
  bool    status = false;

  //-------------------------------------------------------------------------------------------------
 
  GEN_XPATHSMANAGER.AdjustRootPathDefault(APPFLOW_DEFAULT_DIRECTORY_ROOT);

  GEN_XPATHSMANAGER.CreateAllPathSectionOnDisk(); 

  //--------------------------------------------------------------------------------------------------
  
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpathsection);
  xpath.Create(3 , xpathsection.Get(), APPLICATION_NAMEFILE, XTRANSLATION_NAMEFILEEXT);

  if(!GEN_XTRANSLATION.Ini(xpath))
    {
      return false;
    }
  
  //--------------------------------------------------------------------------------------------------

  if(GetExecParams())
    {
      XSTRING* param = (XSTRING*)GetExecParams()->Get(0);
      if(param)
        {
          modeserver   = APPFLOW_CFG.CoreProtocol_IsServer();
          protocoltype = 0;

          if(!param->Compare(NL("SERVER"), true))  
            {
              modeserver   = true;
              protocoltype = 0;
            }
           else if(!param->Compare(NL("CLIENT1"), true))
            {
              modeserver   = false;
              protocoltype = NETCONN_COREPROTOCOL_PROTOCOLTYPE_1;
            }
           else if(!param->Compare(NL("CLIENT2"), true))
            {
              modeserver   = false;
              protocoltype = NETCONN_COREPROTOCOL_PROTOCOLTYPE_2;
            }
           else if(!param->Compare(NL("VIEWER"), true))
            {
              modeserver   = false;
              protocoltype = NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER;
            }
           else if(!param->Compare(NL("CLIENT"), true))
            {
              // Legacy alias → producer protocol 1
              modeserver   = false;
              protocoltype = NETCONN_COREPROTOCOL_PROTOCOLTYPE_1;
            }
        }

      XSTRING* param2 = (XSTRING*)GetExecParams()->Get(1);
      if(param2 && !param2->Compare(NL("FILEASK"), true))
        {
          autofileask = true;
        }
       else if(param2 && !param2->Compare(NL("FILESEND"), true))
        {
          autofilesend = true;
        }
    }

  //--------------------------------------------------------------------------------------------------

  if(modeserver)
    {
      Application_GetName()->AddFormat(NL("%s Server"), APPLICATION_NAMEAPP);
    }
   else if(protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER)
    {
      Application_GetName()->AddFormat(NL("%s Viewer"), APPLICATION_NAMEAPP);
    }
   else if(protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_2)
    {
      Application_GetName()->AddFormat(NL("%s Client2"), APPLICATION_NAMEAPP);
    }
   else
    {
      Application_GetName()->AddFormat(NL("%s Client1"), APPLICATION_NAMEAPP);
    }

  GEN_SET_VERSION(Application_GetName()->Get(), APPLICATION_NAMEFILE, APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, APPLICATION_OWNER, APPLICATION_YEAROFCREATION)
  
  //--------------------------------------------------------------------------------------------------

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);

  //--------------------------------------------------------------------------------------------------

  APPFLOW_CFG_SETAUTOMATICTRACETARGETS

  //--------------------------------------------------------------------------------------------------

  InitFSMachine();

  //--------------------------------------------------------------------------------------------------

  xmutexshowallstatus = GEN_XFACTORY.Create_Mutex();
  if(!xmutexshowallstatus) return false;

  //--------------------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPStart(&APPFLOW_CFG, this);

  //--------------------------------------------------------------------------------------------------

  SetEvent(NETCONN_XFSMEVENT_INI);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::AppProc_FirstUpdate()
{
  XSTRING string;
  XSTRING stringresult;
  bool    status = false;

  //--------------------------------------------------------------------------------------------------

  xtimerupdateconsole = GEN_XFACTORY.CreateTimer();
  if(!xtimerupdateconsole) return false;

  xtimertransportrecover = GEN_XFACTORY.CreateTimer();
  if(!xtimertransportrecover) return false;
  
  //--------------------------------------------------------------------------------------------------

  if(!modeserver)
    {
      if((protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_2) || (protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER))
        {
          sensorstate = GEN_NEW NETCONN_STATE_SENSOR();
          if(sensorstate)
            {
              NETCONN_DATAFILLER::FillSensorState(sensorstate);
            }

          devicestate = GEN_NEW NETCONN_STATE_DEVICE();
          if(devicestate)
            {
              NETCONN_DATAFILLER::FillDeviceState(devicestate);
            }
        }

      if((protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_1) || (protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER) || (protocoltype == 0))
        {
          if(protocoltype == 0)
            {
              protocoltype = NETCONN_COREPROTOCOL_PROTOCOLTYPE_1;
            }

          agentstate = GEN_NEW NETCONN_STATE_AGENT();
          if(agentstate)
            {
              NETCONN_DATAFILLER::FillAgentState(agentstate);
            }

          teststate = GEN_NEW NETCONN_STATE_TEST();
          if(teststate)
            {
              NETCONN_DATAFILLER::FillTestState(teststate);
            }
        }
    }

  //--------------------------------------------------------------------------------------------------

  connectionsmanager = GEN_NEW NETCONN_COREPROTOCOL_CONNECTIONSMANAGER();
  if(connectionsmanager)
    {
      // Enable protocol modules available on this process; sessions are created per connection.
      if(modeserver || (protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_1) || (protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER))
        {
          connectionsmanager->EnableProtocol1();
        }

      if(modeserver || (protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_2) || (protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER))
        {
          connectionsmanager->EnableProtocol2();
        }

      // Ini configures UART/TCPIP DIOSTREAM; NetConn retries Close/Open if the link is down.
      if(!connectionsmanager->Ini(modeserver))
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] ConnectionsManager Ini failed (will keep UI alive if possible)"));
          delete connectionsmanager;
          connectionsmanager = NULL;
          return false;
        }

      SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_COMMANDRESPONSE , connectionsmanager);     
      SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_UPDATECLASS     , connectionsmanager);     
      SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_ASKUPDATECLASS  , connectionsmanager);

      if(!connectionsmanager->DIOStream_IsReady())
        {
          // Give TCP/TLS listen or client dial a moment before recover. Do not Close a
          // stream that already reached Connected/Authenticated during Ini.
          GEN_XSLEEP.MilliSeconds(200);
          if(!connectionsmanager->DIOStream_IsReady())
            {
              XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[NetConn] DIOStream not ready — NetConn retries until exit (ESC)"));
              connectionsmanager->DIOStream_TryRecover();
            }
        }
    }

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  filetransfer_xmutex = GEN_XFACTORY.Create_Mutex();
  if(!filetransfer_xmutex)
    {
      return false;
    }

  filetransfer_xthread = CREATEXTHREAD(XTHREADGROUPID_APPOWNER, NL("NETCONN::FileTransfer"), ThreadFileTransfer, (void*)this);
  if(!filetransfer_xthread || !filetransfer_xthread->Ini())
    {
      return false;
    }
  #endif

  //--------------------------------------------------------------------------------------------------
  
  //console->PrintMessage(NL(" "), 0, false, true);
  //console->WaitKey(TL(NETCONN_TRANSLATEID_NETCONN_PRESS_A_KEY_TO_CONTINUE), 1, false, 5);

  //--------------------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::AppProc_Update()
{
  if(GetEvent()==NETCONN_XFSMEVENT_NONE) // Not GEN_NEW event
    {
      switch(GetCurrentState())
        {
          case NETCONN_XFSMSTATE_NONE       : break;

          case NETCONN_XFSMSTATE_INI        : break;

          case NETCONN_XFSMSTATE_UPDATE     : if(GetExitType() == APPFLOWBASE_EXITTYPE_UNKNOWN)
                                                {
                                                  // Paint UI before TLS Open recover: Open is sync and can block
                                                  // this thread for seconds (Client1 console stayed blank).
                                                  if(xtimerupdateconsole)
                                                    {
                                                          if(xtimerupdateconsole->GetMeasureMilliSeconds() >= 500)
                                                        {
                                                          if(modeserver && connectionsmanager)
                                                            {
                                                              connectionsmanager->ProcessViewerRelayQueue();
                                                            }

                                                          Show_AllStatus();
                                                          xtimerupdateconsole->Reset(); 
                                                        }

                                                      if(autofileask && !autofileask_done && !modeserver && connectionsmanager)
                                                        {
                                                          DIOCOREPROTOCOL_CONNECTION* connection = NULL;

                                                          for(XDWORD c=0; c<connectionsmanager->Connections_GetAll()->GetSize(); c++)
                                                            {
                                                              DIOCOREPROTOCOL_CONNECTION* candidate = connectionsmanager->Connections_Get(c);
                                                              if(candidate && candidate->Status_IsOperational() && candidate->CompletedInitialUpdateClasses())
                                                                {
                                                                  connection = candidate;
                                                                  break;
                                                                }
                                                            }

                                                          if(connection && !connection->HalfDuplex_HasPendingRequest() && !connection->Channel_IsLongOperation())
                                                            {
                                                              autofileask_done = true;
                                                              KeyValidSecuences('A');
                                                            }
                                                        }

                                                      if(autofilesend && !autofilesend_done && !modeserver && connectionsmanager)
                                                        {
                                                          DIOCOREPROTOCOL_CONNECTION* connection = NULL;

                                                          for(XDWORD c=0; c<connectionsmanager->Connections_GetAll()->GetSize(); c++)
                                                            {
                                                              DIOCOREPROTOCOL_CONNECTION* candidate = connectionsmanager->Connections_Get(c);
                                                              if(candidate && candidate->Status_IsOperational() && candidate->CompletedInitialUpdateClasses())
                                                                {
                                                                  connection = candidate;
                                                                  break;
                                                                }
                                                            }

                                                          // Wait out initial TimeSync so HALF File_Send does not collide with HB.
                                                          if(connection &&
                                                             !connection->TimeSync_IsDue() &&
                                                             !connection->HalfDuplex_HasPendingRequest() &&
                                                             !connection->Channel_IsLongOperation() &&
                                                             !connection->Channel_IsBusyTraffic())
                                                            {
                                                              autofilesend_done = true;
                                                              KeyValidSecuences('S');
                                                            }
                                                        }

                                                      if(console->KBHit())
                                                        {
                                                          int key = console->GetChar();
                                                          KeyValidSecuences(key);
                                                        }
                                                    }

                                                  if(connectionsmanager && xtimertransportrecover &&
                                                     (xtimertransportrecover->GetMeasureMilliSeconds() >= 2000))
                                                    {
                                                      if(!connectionsmanager->DIOStream_IsReady())
                                                        {
                                                          connectionsmanager->DIOStream_TryRecover();
                                                        }
                                                      xtimertransportrecover->Reset();
                                                    }
                                                }
                                             break;

          case NETCONN_XFSMSTATE_END       : break;

        }
    }
   else //  New event
    {
      if(GetEvent()<NETCONN_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case NETCONN_XFSMSTATE_NONE   : break;

              case NETCONN_XFSMSTATE_INI    : SetEvent(NETCONN_XFSMEVENT_UPDATE);
                                              break;

              case NETCONN_XFSMSTATE_UPDATE : break;

              case NETCONN_XFSMSTATE_END    : break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::AppProc_End()
* @brief      Ends the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::AppProc_End()
{
  XSTRING string;
  XSTRING stringresult;


  //--------------------------------------------------------------------------------------

  SetEvent(NETCONN_XFSMEVENT_END);

  //--------------------------------------------------------------------------------------

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  if(filetransfer_xmutex)
    {
      filetransfer_xmutex->Lock();
      filetransfer_pending = false;
      if(filetransfer_connection)
        {
          filetransfer_connection->Channel_AbortPendingResult();
          filetransfer_connection->Channel_ClearChunkAssemblies();
        }
      filetransfer_connection = NULL;
      filetransfer_xmutex->UnLock();
    }

  if(filetransfer_xthread)
    {
      filetransfer_xthread->End();
      DELETEXTHREAD(XTHREADGROUPID_APPOWNER, filetransfer_xthread);
      filetransfer_xthread = NULL;
    }

  if(filetransfer_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(filetransfer_xmutex);
      filetransfer_xmutex = NULL;
    }
  #endif

  if(connectionsmanager)
    {
      UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_COMMANDRESPONSE , connectionsmanager);
      UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_UPDATECLASS     , connectionsmanager);
      UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_ASKUPDATECLASS  , connectionsmanager);
      
      connectionsmanager->End();
      delete connectionsmanager;
      connectionsmanager = NULL;        
    }

  //--------------------------------------------------------------------------------------

  if(xmutexshowallstatus)
    {
      GEN_XFACTORY.Delete_Mutex(xmutexshowallstatus);
      xmutexshowallstatus = NULL;
    }

  //--------------------------------------------------------------------------------------

  if(xtimerupdateconsole)
    {
      GEN_XFACTORY.DeleteTimer(xtimerupdateconsole);
      xtimerupdateconsole = NULL;
    }

  if(xtimertransportrecover)
    {
      GEN_XFACTORY.DeleteTimer(xtimertransportrecover);
      xtimertransportrecover = NULL;
    }

  //--------------------------------------------------------------------------------------

  if(!modeserver)
    {      
      if(agentstate)
        {
          delete agentstate;
          agentstate = NULL;  
        }

      if(teststate)
        {
          delete teststate;
          teststate = NULL;
        }

      if(sensorstate)
        {
          delete sensorstate;
          sensorstate = NULL;
        }

      if(devicestate)
        {
          delete devicestate;
          devicestate = NULL;
        }
    }

  //--------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPEnd();
  APPFLOW_EXTENDED.DelInstance();  
  APPFLOW_CFG.DelInstance();

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::IsServer()
* @brief      Checks if the application is running as server.
* @ingroup    EXAMPLES
*
* @return     bool : true if the condition is met; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::IsServer()
{
  return netconn && netconn->modeserver;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_COREPROTOCOL_CONNECTIONSMANAGER* NETCONN::GetConnectionsManager()
* @brief      Gets the CoreProtocol connections manager.
* @ingroup    EXAMPLES
*
* @return     NETCONN_COREPROTOCOL_CONNECTIONSMANAGER* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_COREPROTOCOL_CONNECTIONSMANAGER* NETCONN::GetConnectionsManager()
{
  return connectionsmanager;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD NETCONN::GetProtocolType()
* @brief      Producer protocol type for this process (1 or 2). Server returns 0.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD NETCONN::GetProtocolType()
{
  return netconn ? netconn->protocoltype : 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::KeyValidSecuences(int key)
* @brief      Processes valid key sequences.
* @ingroup    EXAMPLES
*
* @param[in]  key : Key code to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::KeyValidSecuences(int key)
{
  XCHAR character = (XCHAR)key;

  if((character<32) || (character>127)) character = _C('?');
  APPFLOW_LOG_ENTRY(XLOGLEVEL_WARNING, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, TL(NETCONN_TRANSLATEID_NETCONN_KEY_PRESSED_0X), key, character);

  console->Printf(NL("\r \r"));

  switch(key)
    {
      case 0x1B : // ESC Exit application
                  SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                  break;

      case 'T'  : if(connectionsmanager)
                    { 
                      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get((XDWORD)0);
                      XSTRING                     result;
                      bool                        status;

                      if(!connection)
                        {
                          break;
                        }

                      status = connection->Command_Do(NETCONN_COREPROTOCOL_COMMAND_TYPE_GETVERSION, result, 10);
                      XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), TL(NETCONN_TRANSLATEID_NETCONN_NETCONN_COMMAND_GET_VERSION_RESULT), status?result.Get():TL(NETCONN_TRANSLATEID_NETCONN_ERROR));                        
                    }
                  break;

      case 'Y'  : if(connectionsmanager && modeserver)
                    { 
                      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get((XDWORD)0);
                      XSTRING                     result;
                      bool                        status;

                      if(!connection)
                        {
                          break;
                        }

                      status = connection->Command_Do(NETCONN_COREPROTOCOL_COMMAND_TYPE_OTHERCOMMAND, result, 10);
                      XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), TL(NETCONN_TRANSLATEID_NETCONN_NETCONN_COMMAND_OTHER_COMMAND_RESULT), status?result.Get():TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
                    }
                  break;


      case 'U'  : if(connectionsmanager)
                    { 
                      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get((XDWORD)0);
                      NETCONN_COREPROTOCOL1*      protocol1  = connectionsmanager->GetProtocol1(connection);
                      NETCONN_COREPROTOCOL2*      protocol2  = connectionsmanager->GetProtocol2(connection);
                      bool                        status     = false;
  
                      if(!connection || (!protocol1 && !protocol2))
                        {
                          break;
                        }

                      if(protocol1 && protocol1->GetTestState())
                        {
                          status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, protocol1->GetTestState(), 10);
                        }
                       else if(protocol2 && protocol2->GetSensorState() && protocol2->GetDeviceState())
                        {
                          status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, protocol2->GetSensorState(), 10);
                          if(status)
                            {
                              status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, protocol2->GetDeviceState(), 10);
                            }
                        }

                      XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), TL(NETCONN_TRANSLATEID_NETCONN_NETCONN_UPDATE_CLASS_TEST_UPDATE_CLASS_CLIENT_TO_SERVER), status?TL(NETCONN_TRANSLATEID_NETCONN_OK):TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
                    }
                  break;

#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
      case 'S'  : if(connectionsmanager)
                    {
                      DIOCOREPROTOCOL_CONNECTION* connection = NULL;
                      XPATH                       originpath;
                      XPATH                       destinationpath;

                      for(XDWORD c=0; c<connectionsmanager->Connections_GetAll()->GetSize(); c++)
                        {
                          DIOCOREPROTOCOL_CONNECTION* candidate = connectionsmanager->Connections_Get(c);
                          if(candidate && candidate->Status_IsOperational())
                            {
                              connection = candidate;
                              break;
                            }
                        }

                      if(!connection)
                        {
                          break;
                        }

                      if(!GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, originpath))
                        {
                          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] File_Send: ROOT assets path not available"));
                          break;
                        }

                      destinationpath = originpath;
                      originpath.Slash_Add();
                      originpath += NETCONN_FILETRANSFER_ORIGIN;
                      destinationpath.Slash_Add();
                      destinationpath += NETCONN_FILETRANSFER_DESTINATION;

                      if(!FileTransfer_StartAsync(connection, false, originpath.Get(), destinationpath.Get()))
                        {
                          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] File_Send busy or not started: %s -> %s"), originpath.Get(), destinationpath.Get());
                        }
                    }
                  break;

      case 'A'  : if(connectionsmanager)
                    {
                      DIOCOREPROTOCOL_CONNECTION* connection = NULL;
                      XPATH                       originpath;
                      XPATH                       destinationpath;

                      for(XDWORD c=0; c<connectionsmanager->Connections_GetAll()->GetSize(); c++)
                        {
                          DIOCOREPROTOCOL_CONNECTION* candidate = connectionsmanager->Connections_Get(c);
                          if(candidate && candidate->Status_IsOperational())
                            {
                              connection = candidate;
                              break;
                            }
                        }

                      if(!connection)
                        {
                          break;
                        }

                      if(!GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, originpath))
                        {
                          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] File_Ask: ROOT assets path not available"));
                          break;
                        }

                      destinationpath = originpath;
                      originpath.Slash_Add();
                      originpath += NETCONN_FILETRANSFER_ORIGIN;
                      destinationpath.Slash_Add();
                      destinationpath += NETCONN_FILETRANSFER_DESTINATION;

                      if(!FileTransfer_StartAsync(connection, true, originpath.Get(), destinationpath.Get()))
                        {
                          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] File_Ask busy or not started: %s -> %s"), originpath.Get(), destinationpath.Get());
                        }
                    }
                  break;
#else
      case 'A'  : if(connectionsmanager)
                    { 
                      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get((XDWORD)0);
                      NETCONN_COREPROTOCOL1*      protocol1  = connectionsmanager->GetProtocol1(connection);
                      NETCONN_COREPROTOCOL2*      protocol2  = connectionsmanager->GetProtocol2(connection);
                      bool                        status     = false;

                      if(!connection || (!protocol1 && !protocol2))
                        {
                          break;
                        }

                      if(protocol1 && protocol1->GetTestState())
                        {
                          status = connection->UpdateClass_DoAsk(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, protocol1->GetTestState(), 10);
                        }
                       else if(protocol2 && protocol2->GetSensorState() && protocol2->GetDeviceState())
                        {
                          status = connection->UpdateClass_DoAsk(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, protocol2->GetSensorState(), 10);
                          if(status)
                            {
                              status = connection->UpdateClass_DoAsk(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, protocol2->GetDeviceState(), 10);
                            }
                        }

                      XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), TL(NETCONN_TRANSLATEID_NETCONN_NETCONN_UPDATE_CLASS_TEST_UPDATE_CLASS_SERVER_ASK_CLIENT), status?TL(NETCONN_TRANSLATEID_NETCONN_OK):TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
                    }
                  break;
#endif

   
      case 'O'  : if(connectionsmanager && !modeserver && (protocoltype != NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER))
                    { 
                      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get((XDWORD)0);
                      NETCONN_COREPROTOCOL1*      protocol1  = connectionsmanager->GetProtocol1(connection);
                      NETCONN_COREPROTOCOL2*      protocol2  = connectionsmanager->GetProtocol2(connection);
                      bool                        status     = false;

                      if(!connection || (!protocol1 && !protocol2))
                        {
                          break;
                        }

                      // Wait for half-duplex slot (ManagerUpdateClasses may be mid-request).
                      {
                        XTIMER* waittimer = GEN_XFACTORY.CreateTimer();
                        while(connection->HalfDuplex_HasPendingRequest())
                          {
                            if(!waittimer || (waittimer->GetMeasureSeconds() >= 5))
                              {
                                break;
                              }

                            GEN_XSLEEP.MilliSeconds(20);
                          }
                        GEN_XFACTORY.DeleteTimer(waittimer);
                      }

                      // Regenerate local data and push immediately (do not wait for ManagerUpdateClasses).
                      if(protocol1 && protocol1->GetTestState())
                        {
                          status = NETCONN_DATAFILLER::FillTestState(protocol1->GetTestState());
                          if(protocol1->GetAgentState())
                            {
                              status = NETCONN_DATAFILLER::FillAgentState(protocol1->GetAgentState()) && status;
                            }

                          if(status)
                            {
                              protocol1->GetTestState()->SetHasBeenChanged(true);
                              if(!connection->HalfDuplex_HasPendingRequest())
                                {
                                  status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_TESTSTATE, protocol1->GetTestState(), 10);
                                  if(status && protocol1->GetAgentState())
                                    {
                                      protocol1->GetAgentState()->SetHasBeenChanged(true);
                                      if(!connection->HalfDuplex_HasPendingRequest())
                                        {
                                          status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_AGENTSTATE, protocol1->GetAgentState(), 10);
                                        }
                                    }
                                }
                               else
                                {
                                  // Slot still busy: leave HasBeenChanged set for ManagerUpdateClasses.
                                  if(protocol1->GetAgentState())
                                    {
                                      protocol1->GetAgentState()->SetHasBeenChanged(true);
                                    }
                                  status = true;
                                }
                            }
                        }
                       else if(protocol2 && protocol2->GetSensorState() && protocol2->GetDeviceState())
                        {
                          status = NETCONN_DATAFILLER::FillSensorState(protocol2->GetSensorState()) && NETCONN_DATAFILLER::FillDeviceState(protocol2->GetDeviceState());
                          if(status)
                            {
                              protocol2->GetSensorState()->SetHasBeenChanged(true);
                              protocol2->GetDeviceState()->SetHasBeenChanged(true);
                              if(!connection->HalfDuplex_HasPendingRequest())
                                {
                                  status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_SENSORSTATE, protocol2->GetSensorState(), 10);
                                  if(status)
                                    {
                                      status = connection->UpdateClass_Do(NETCONN_COREPROTOCOL_UPDATECLASS_DEVICESTATE, protocol2->GetDeviceState(), 10);
                                    }
                                }
                            }
                        }

                      XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), TL(NETCONN_TRANSLATEID_NETCONN_NETCONN_UPDATE_CLASS_TEST_UPDATE_CLASS_CLIENT_TO_SERVER), status?TL(NETCONN_TRANSLATEID_NETCONN_OK):TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
                    }
                  break;

      case 'D'  : if(connectionsmanager)
                    { 
                      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get((XDWORD)0);  
                      bool                        status     = true;
  
                      if(!connection)
                        {
                          break;
                        }

                      status = connection->Disconnect();
                                                      
                      XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), TL(NETCONN_TRANSLATEID_NETCONN_NETCONN_COMMAND_DISCONNECTED_RESULT), status?TL(NETCONN_TRANSLATEID_NETCONN_OK):TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
                    }
                  break;



    }

  return true;
}


#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::FileTransfer_StartAsync(DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XCHAR* origin, XCHAR* destination)
* @brief      Queue File_Ask/File_Send on a worker so the console stays responsive.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::FileTransfer_StartAsync(DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XCHAR* origin, XCHAR* destination)
{
  bool status = false;

  if(!connection || !origin || !destination || !filetransfer_xmutex || !filetransfer_xthread)
    {
      return false;
    }

  if(connection->Channel_IsLongOperation() || connection->Channel_IsBusyTraffic())
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] FileTransfer: bus busy"));
      return false;
    }

  // SERIAL/HALF: wait until no outstanding request / TimeSync. TCP/duplex may overlap more.
  if(connectionsmanager && connectionsmanager->GetProtocolCFG() &&
     connectionsmanager->GetProtocolCFG()->Channel_IsHalf() &&
     (connection->HalfDuplex_HasPendingRequest() || connection->TimeSync_IsDue()))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[NetConn] FileTransfer: HALF bus busy"));
      return false;
    }

  filetransfer_xmutex->Lock();

  if(!filetransfer_pending)
    {
      filetransfer_connection = connection;
      filetransfer_isask      = isask;
      filetransfer_origin.Set(origin);
      filetransfer_destination.Set(destination);
      filetransfer_pending    = true;
      status                  = true;

      XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[NetConn] FileTransfer queued (%s): %s -> %s"), isask ? NL("Ask") : NL("Send"), origin, destination);
    }

  filetransfer_xmutex->UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN::ThreadFileTransfer(void* param)
* @brief      Worker for async File_Ask/File_Send.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN::ThreadFileTransfer(void* param)
{
  NETCONN* netconnapp = (NETCONN*)param;
  if(!netconnapp)
    {
      return;
    }

  DIOCOREPROTOCOL_CONNECTION* connection = NULL;
  XPATH                       origin;
  XPATH                       destination;
  bool                        isask   = false;
  bool                        havejob = false;

  if(netconnapp->filetransfer_xmutex)
    {
      netconnapp->filetransfer_xmutex->Lock();

      if(netconnapp->filetransfer_pending)
        {
          connection  = netconnapp->filetransfer_connection;
          isask       = netconnapp->filetransfer_isask;
          origin      = netconnapp->filetransfer_origin;
          destination = netconnapp->filetransfer_destination;

          netconnapp->filetransfer_pending    = false;
          netconnapp->filetransfer_connection = NULL;
          havejob = true;
        }

      netconnapp->filetransfer_xmutex->UnLock();
    }

  if(havejob && connection)
    {
      bool status = false;

      if(isask)
        {
          status = connection->File_Ask(origin.Get(), destination.Get(), 0);
          XTRACE_PRINTCOLOR((status ? XTRACE_COLOR_BLUE : XTRACE_COLOR_RED), NL("[NetConn] File_Ask %s -> %s : %s"), origin.Get(), destination.Get(), status ? TL(NETCONN_TRANSLATEID_NETCONN_OK) : TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
        }
       else
        {
          status = connection->File_Send(origin.Get(), destination.Get(), 0);
          XTRACE_PRINTCOLOR((status ? XTRACE_COLOR_BLUE : XTRACE_COLOR_RED), NL("[NetConn] File_Send %s -> %s : %s"), origin.Get(), destination.Get(), status ? TL(NETCONN_TRANSLATEID_NETCONN_OK) : TL(NETCONN_TRANSLATEID_NETCONN_ERROR));
        }
    }
   else if(netconnapp->filetransfer_xthread)
    {
      netconnapp->filetransfer_xthread->Wait(50);
    }
}
#endif /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_AGENT* NETCONN::GetAgentState()
* @brief      Gets the agent state object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_AGENT* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_AGENT* NETCONN::GetAgentState()
{
  return agentstate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_TEST* NETCONN::GetTestState()
* @brief      Gets the test state object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_TEST* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_TEST* NETCONN::GetTestState()
{
  return teststate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_SENSOR* NETCONN::GetSensorState()
* @brief      Gets the protocol-2 sensor state object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_SENSOR* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_SENSOR* NETCONN::GetSensorState()
{
  return sensorstate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         NETCONN_STATE_DEVICE* NETCONN::GetDeviceState()
* @brief      Gets the protocol-2 device state object.
* @ingroup    EXAMPLES
*
* @return     NETCONN_STATE_DEVICE* : Pointer to the requested object; NULL if it is not available.
*
*---------------------------------------------------------------------------------------------------------------------*/
NETCONN_STATE_DEVICE* NETCONN::GetDeviceState()
{
  return devicestate;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::Show_TestUpdateClass()
* @brief      Shows test update class information.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::Show_TestUpdateClass()
{ 
  XSTRING string;
  XSTRING string2;

  if(!connectionsmanager)
    {
      return false;
    }

  if(modeserver)
    {
      return false;
    }

  if(protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_VIEWER)
    {
      string = NL("Viewer proto1");
      if(GetTestState())
        {
          string2.Format(NL("%u,\"%s\""), GetTestState()->GetNumber(), GetTestState()->GetString()->Get());
        }
       else
        {
          string2 = NL("(no data)");
        }
      Show_Line(string, string2);

      string = NL("Viewer proto2");
      if(GetSensorState() && GetDeviceState())
        {
          string2.Format(NL("temp=%u hum=%u %s"), GetSensorState()->GetTemperature(), GetSensorState()->GetHumidity(), GetDeviceState()->GetDeviceName()->Get());
        }
       else
        {
          string2 = NL("(no data)");
        }
      Show_Line(string, string2);
    }
   else if(protocoltype == NETCONN_COREPROTOCOL_PROTOCOLTYPE_2 && GetSensorState() && GetDeviceState())
    {
      string  = NL("Client2 data");
      string2.Format(NL("temp=%u humidity=%u"), GetSensorState()->GetTemperature(), GetSensorState()->GetHumidity());
      Show_Line(string, string2);

      string  = NL("");
      string2.Format(NL("device=%s err=%u"), GetDeviceState()->GetDeviceName()->Get(), GetDeviceState()->GetErrorCode());
      Show_Line(string, string2);
    }
   else if(GetTestState())
    {
      string  = TL(NETCONN_TRANSLATEID_NETCONN_CLIENT_DATA);
      string2.Format(TL(NETCONN_TRANSLATEID_NETCONN_NUMBER), GetTestState()->GetNumber());
      Show_Line(string, string2);

      string  = NL("");
      string2.Format(TL(NETCONN_TRANSLATEID_NETCONN_STRING), GetTestState()->GetString()->Get());
      Show_Line(string, string2);
    }

  console->Printf(NL("\n"));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::Show_ConnectionsStatus()
* @brief      Shows connection status information.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::Show_ConnectionsStatus()
{ 
  XSTRING string;
  XSTRING string2;

  if(!connectionsmanager)
    {
      return false;
    }

  DIOCOREPROTOCOL_CFG* protocolCFG = connectionsmanager->GetProtocolCFG();
  if(!protocolCFG)
    {
      return false;
    }

  string  = TL(NETCONN_TRANSLATEID_NETCONN_CONNECTION_MODE);
  string2.Format(NL("%s - %s : %s"), protocolCFG->GetIsServer()?TL(NETCONN_TRANSLATEID_NETCONN_SERVER):TL(NETCONN_TRANSLATEID_NETCONN_CLIENT), APPFLOW_CFG.CoreProtocol_GetTransportType()->Get(), APPFLOW_CFG.CoreProtocol_GetTransportConfig()->Get());

  Show_Line(string, string2);

  {
    XSTRING transportstatus;

    connectionsmanager->DIOStream_GetStatusText(transportstatus);
    string  = NL("Transport");
    string2 = transportstatus;
    Show_Line(string, string2);
  }

      if(connectionsmanager)
    {
      bool showedheader = false;
      XDWORD nconnections = 0;

      // Snapshot size under connections mutex; do not hold it while locking session states (deadlock risk).
      if(connectionsmanager->Connections_GetXMutex())
        {
          connectionsmanager->Connections_GetXMutex()->Lock();
        }

      nconnections = connectionsmanager->Connections_GetAll()->GetSize();

      if(connectionsmanager->Connections_GetXMutex())
        {
          connectionsmanager->Connections_GetXMutex()->UnLock();
        }

      for(XDWORD c=0; c<nconnections; c++)
        {
          DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_Get(c);
          if(!connection)
            {
              continue;
            }

          NETCONN_COREPROTOCOL1* protocol1 = connectionsmanager->GetProtocol1(connection);
          NETCONN_COREPROTOCOL2* protocol2 = connectionsmanager->GetProtocol2(connection);
          XSTRING                connectionID;
          XSTRING                measurestatus;
          XSTRING                measurewithoutconnexion;
          XSTRING                statusstring;
          XSTRING                protocol_id;

          // Prefer live sessions; skip stale Disconnected rows when any operational exists.
          if(connection->Status_Get() == DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED)
            {
              bool haslive = false;
              for(XDWORD i=0; i<nconnections; i++)
                {
                  DIOCOREPROTOCOL_CONNECTION* other = connectionsmanager->Connections_Get(i);
                  if(other && other->Status_IsOperational())
                    {
                      haslive = true;
                      break;
                    }
                }
              if(haslive)
                {
                  continue;
                }
            }

          if(connection->Status_IsOperational() ||
             (connection->Status_Get() == DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED))
            {
              connection->GetXTimerStatus()->GetMeasureString(measurestatus);
              connection->GetXTimerWithoutConnexion()->GetMeasureString(measurewithoutconnexion);
              connection->Status_GetString(statusstring);
              connection->GetIDConnection()->GetToString(connectionID);
              connectionsmanager->GetConnectionProtocolID(connection, protocol_id);

              if(modeserver)
                {
                  if(protocol1 || protocol2 || !protocol_id.IsEmpty())
                    {
                      if(!showedheader)
                        {
                          string  = NL("Connexions");
                          string2.Empty();
                          Show_Line(string, string2);
                          showedheader = true;
                        }

                      // Snapshot under session-state lock (connections thread may Serialize/Deserialize).
                      connectionsmanager->LockSessionStates();

                      if(protocol2 && protocol2->GetSensorState() && protocol2->GetDeviceState())
                        {
                          string.Format(NL("   %03d %-10s %-20s %-15s proto=%s temp=%u hum=%u %s"),
                                        c+1, measurestatus.Get(), connectionID.Get(), statusstring.Get(),
                                        protocol_id.Get(),
                                        protocol2->GetSensorState()->GetTemperature(),
                                        protocol2->GetSensorState()->GetHumidity(),
                                        protocol2->GetDeviceState()->GetDeviceName()->Get());
                        }
                       else if(protocol1 && protocol1->GetTestState())
                        {
                          string.Format(NL("   %03d %-10s %-20s %-15s proto=%s %d,\"%s\""),
                                        c+1, measurestatus.Get(), connectionID.Get(), statusstring.Get(),
                                        protocol_id.Get(),
                                        protocol1->GetTestState()->GetNumber(),
                                        protocol1->GetTestState()->GetString()->Get());
                        }
                       else
                        {
                          string.Format(NL("   %03d %-10s %-20s %-15s proto=%s"),
                                        c+1, measurestatus.Get(), connectionID.Get(), statusstring.Get(),
                                        protocol_id.Get());
                        }

                      connectionsmanager->UnLockSessionStates();

                      Show_LineDirect(string, true);
                    }
                }
               else
                {
                  if(!showedheader)
                    {
                      string  = NL("Connexions");
                      string2.Empty();
                      Show_Line(string, string2);
                      showedheader = true;
                    }

                  string.Format(NL("   %03d %-10s %-20s %-15s"), c+1, measurestatus.Get(), connectionID.Get(), statusstring.Get());
                  Show_LineDirect(string, true);
                }
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool NETCONN::Show_AllStatus()
* @brief      Shows all status information.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool NETCONN::Show_AllStatus()
{
  if(xmutexshowallstatus) xmutexshowallstatus->Lock();

  APPFLOW_EXTENDED.ShowAll();
  
  Show_TestUpdateClass();
  Show_ConnectionsStatus();

  if(xmutexshowallstatus) xmutexshowallstatus->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN::HandleEvent_CoreProtocolConnectionManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handle event core protocol connection manager.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN::HandleEvent_CoreProtocolConnectionManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  switch(event->GetEventType())
    {
      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_COMMANDRESPONSE : if(!connectionsmanager || !connectionsmanager->CommandResponse(event))
                                                                              {
                                                                                event->GetContentResponseString()->Format(TL(NETCONN_TRANSLATEID_NETCONN_ERROR_UNKOWN_COMMAND));
                                                                              }
                                                                            break;  

      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_UPDATECLASS     :
      case DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_ASKUPDATECLASS  : if(!connectionsmanager || !connectionsmanager->UpdateClassResponse(event))
                                                                              {
                                                                                event->GetContentResponseString()->Format(TL(NETCONN_TRANSLATEID_NETCONN_ERROR_UNKOWN_CLASS));
                                                                              }                                                                            
                                                                            break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN::HandleEvent(XEVENT* xevent)
* @brief      Handles an event.
* @ingroup    EXAMPLES
*
* @param[in]  xevent : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;
  
  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_COREPROTOCOLCONNECTIONSMANAGER   : { DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event = (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT*)xevent;
                                                            if(!event) return;

                                                            HandleEvent_CoreProtocolConnectionManager(event);
                                                          }
                                                          break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void NETCONN::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void NETCONN::Clean()
{
  xtimerupdateconsole         = NULL;
  xtimertransportrecover      = NULL;
  xmutexshowallstatus         = NULL;

  modeserver                  = false;
  protocoltype                = 0;
  autofileask                 = false;
  autofileask_done            = false;
  autofilesend                = false;
  autofilesend_done           = false;
 
  connectionsmanager          = NULL;

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  filetransfer_xthread        = NULL;
  filetransfer_xmutex         = NULL;
  filetransfer_connection     = NULL;
  filetransfer_isask          = false;
  filetransfer_pending        = false;
  #endif

  agentstate                  = NULL;
  teststate                   = NULL;
  sensorstate                 = NULL;
  devicestate                 = NULL;
}



