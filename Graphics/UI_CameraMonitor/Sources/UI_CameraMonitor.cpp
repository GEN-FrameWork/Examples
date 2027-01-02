/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_CameraMonitor.cpp
* 
* @class      UI_CAMERAMONITOR
* @brief      Graphics UI Camera Monitor Example: camera record + AVI/MP4 playback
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

#ifdef WINDOWS
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "UI_CameraMonitor.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "VersionFrameWork.h"

#include "XPath.h"
#include "XDateTime.h"
#include "XTimer.h"
#include "XFactory.h"
#include "XFile.h"
#include "XDir.h"
#include "XString.h"
#include "XSystem.h"
#include "XLog.h"
#include "XTranslation.h"
#include "XTranslation_GEN.h"
#include "XTrace.h"
#include "XSleep.h"
#include "XPathsManager.h"

#include "DIOFactory.h"

#ifdef DIO_CAMERA_ACTIVE
#include "DIOCamera.h"
#include "DIOCameraConfig.h"
#include "DIOCameraDevice.h"
#include "DIOCameraEnumDevices.h"
#include "DIOCameraFrame.h"
#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
#include "DIOCameraMotionDetect.h"
#endif
#endif

#ifdef DIO_MIC_ACTIVE
#include "DIOMic.h"
#include "DIOMicConfig.h"
#include "DIOMicSample.h"
#endif

#ifdef SND_ACTIVE
#include "SNDFactory.h"
#include "SNDItem.h"
#endif

#include "GRP2DCanvas.h"
#include "GRPScreenCFGChromes.h"
#include "GRPScreen.h"
#include "GRPViewPort.h"
#include "GRPBitmap.h"
#include "GRPFactory.h"
#include "GRPVideoFile.h"
#include "GRPXEvent.h"

#include "INPManager.h"

#include "UI_XEvent.h"
#include "UI_Manager.h"
#include "UI_Animation.h"
#include "UI_Element.h"
#include "UI_Element_Button.h"
#include "UI_Element_Option.h"
#include "UI_Element_Image.h"
#include "UI_Element_Animation.h"
#include "UI_Element_Text.h"
#include "UI_Element_Combo.h"
#include "UI_Element_Menu.h"
#include "UI_BoundaryLine.h"
#include "UI_Element_ProgressBar.h"
#include "UI_Element_Form.h"
#include "UI_Element_Video.h"
#include "UI_Element_Console.h"
#include "UI_Property_Scrolleable.h"
#include "UI_Property_Selectable.h"
#include "UI_Layout.h"
#include "UI_Background.h"
#include "UI_Skin.h"
#include "UI_SkinCanvas.h"

#include "APPFlowLog.h"
#include "APPFlowExtended.h"

#include "UI_CameraMonitor_CFG.h"
#include "UI_CameraMonitor_TranslateID.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

 APPLICATIONCREATEINSTANCE(UI_CAMERAMONITOR, uicameramonitor)



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR::UI_CAMERAMONITOR()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR::UI_CAMERAMONITOR() :  XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR::~UI_CAMERAMONITOR()
* @brief      Destructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR::~UI_CAMERAMONITOR()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::InitFSMachine()
* @brief      Initializes the finite state machine.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::InitFSMachine()
{
  if(!AddState( UI_CAMERAMONITOR_XFSMSTATE_NONE           ,
                UI_CAMERAMONITOR_XFSMEVENT_INI            , UI_CAMERAMONITOR_XFSMSTATE_INI          ,
                UI_CAMERAMONITOR_XFSMEVENT_END            , UI_CAMERAMONITOR_XFSMSTATE_END          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( UI_CAMERAMONITOR_XFSMSTATE_INI            ,
                UI_CAMERAMONITOR_XFSMEVENT_NONE           , UI_CAMERAMONITOR_XFSMSTATE_NONE         ,
                UI_CAMERAMONITOR_XFSMEVENT_END            , UI_CAMERAMONITOR_XFSMSTATE_END          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( UI_CAMERAMONITOR_XFSMSTATE_END            ,
                UI_CAMERAMONITOR_XFSMEVENT_NONE           , UI_CAMERAMONITOR_XFSMSTATE_NONE         ,
                UI_CAMERAMONITOR_XFSMEVENT_INI            , UI_CAMERAMONITOR_XFSMSTATE_INI          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::AppProc_Ini()
{
  XSTRING string;

  GEN_SET_VERSION(APPLICATION_NAMEAPP, APPLICATION_NAMEFILE, APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, APPLICATION_OWNER, APPLICATION_YEAROFCREATION)

  Application_GetName()->Set(APPLICATION_NAMEAPP);

  SetInitOptions(APPFLOWGRAPHICS_INIOPTION_CREATEMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_SHOWMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_INPUT);

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);

  GEN_XPATHSMANAGER.AdjustRootPathDefault(APPFLOW_DEFAULT_DIRECTORY_ROOT);

  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS  , APPFLOW_DEFAULT_DIRECTORY_GRAPHICS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_FONTS     , APPFLOW_DEFAULT_DIRECTORY_FONTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, APPFLOW_DEFAULT_DIRECTORY_UI_LAYOUTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_VIDEOS    , APPFLOW_DEFAULT_DIRECTORY_VIDEOS);

  GEN_XPATHSMANAGER.CreateAllPathSectionOnDisk();

  InitFSMachine();

  xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer) return false;

  camera_hotplug_timer = GEN_XFACTORY.CreateTimer();
  if(!camera_hotplug_timer) return false;

  camera_frame_timer = GEN_XFACTORY.CreateTimer();
  if(!camera_frame_timer) return false;

  record_timer = GEN_XFACTORY.CreateTimer();
  if(!record_timer) return false;

  { XPATH xpath;
    
    GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpath);
    xpath.Slash_Add();
    xpath.Add(APPLICATION_NAMEFILE);
    xpath.Add(XTRANSLATION_NAMEFILEEXT);    

    if(!GEN_XTRANSLATION.Ini(xpath))
      {
        return false;
      }
  }

  APPFLOW_CFG_SETAUTOMATICTRACETARGETS

  APPFLOW_EXTENDED.APPStart(&APPFLOW_CFG);

  // [capture] fps + orient_ccw from ui_cameramonitor.ini (defaults applied in UI_CAMERAMONITOR_CFG::DoDefault).
  camera_orient_ccw = Camera_GetCaptureOrientCCW();

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  Camera_MotionCreate();
  Camera_MotionApplyCFG();
  #endif

  SetEvent(UI_CAMERAMONITOR_XFSMEVENT_INI);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::AppProc_FirstUpdate()
{
  INPDEVICE* inpdevice;

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
  if(inpdevice)
    {
      button[UI_CAMERAMONITOR_BUTTON_ESC] = inpdevice->GetButton(INPBUTTON_ID_ESCAPE);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
  if(inpdevice)
    {
      button[UI_CAMERAMONITOR_BUTTON_MOUSE] = inpdevice->GetButton(INPBUTTON_ID_MOUSE_LEFT);
      cursor = inpdevice->GetCursor(0);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_TOUCHSCREEN);
  if(inpdevice)
    {     
      button[UI_CAMERAMONITOR_BUTTON_TOUCHSCREEN] = inpdevice->GetButton(INPBUTTON_ID_TOUCHSCREEN);     
      cursor = inpdevice->GetCursor(0);
    }

  if(!Ini_UserInterface(true)) 
    {
      return false;
    }

  Camera_UpdateCaptureChrome();

  // Test: play AAC from the MP4 (no companion .wav required). Switch back with MODE_WAV.
  SetPlaybackAudioMode(UI_CAMERAMONITOR_PLAYAUDIO_MODE_MP4);

  Camera_Enum();
  Videos_RefreshList();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::AppProc_Update()
{
  if(GetEvent()==UI_CAMERAMONITOR_XFSMEVENT_NONE)
    {
      switch(GetCurrentState())
        {
          case UI_CAMERAMONITOR_XFSMSTATE_NONE      : break;

          case UI_CAMERAMONITOR_XFSMSTATE_INI       : UpdateInput();
                                                      if(camera_hotplug_timer &&
                                                         camera_hotplug_timer->GetMeasureMilliSeconds() >= UI_CAMERAMONITOR_CAMERA_HOTPLUG_MS)
                                                        {
                                                          camera_hotplug_timer->Reset();
                                                          Camera_HotplugUpdate();
                                                        }
                                                      if(recording) Camera_UpdateRecord();
                                                      #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
                                                       else         Camera_MotionUpdate();
                                                      #endif
                                                      DrawFrame();
                                                      GetMainScreen()->UpdateViewports();

                                                      if(exitapp)
                                                        {
                                                          SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                          exitapp = false;
                                                        }
                                                      break;

          case UI_CAMERAMONITOR_XFSMSTATE_END       : break;
        }
    }
   else
    {
      if(GetEvent()<UI_CAMERAMONITOR_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case UI_CAMERAMONITOR_XFSMSTATE_NONE  : break;
              case UI_CAMERAMONITOR_XFSMSTATE_INI   : break;
              case UI_CAMERAMONITOR_XFSMSTATE_END   : break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::AppProc_End()
* @brief      Ends the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::AppProc_End()
{
  SetCurrentState(UI_CAMERAMONITOR_XFSMSTATE_END);

  Camera_StopRecord();
  Camera_Close();
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  Camera_MotionDestroy();
  #endif
  Videos_Close();

  Ini_UserInterface(false);

  videofiles.DeleteContents();
  videofiles.DeleteAll();
  videometa.DeleteContents();
  videometa.DeleteAll();

  if(camerabmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(camerabmp);
      camerabmp = NULL;
    }

  if(camerapreviewbmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(camerapreviewbmp);
      camerapreviewbmp = NULL;
    }
  cam_blit_cache_seq = (XQWORD)-1;

  if(camera_hotplug_timer)
    {
      GEN_XFACTORY.DeleteTimer(camera_hotplug_timer);
      camera_hotplug_timer = NULL;
    }

  if(camera_frame_timer)
    {
      GEN_XFACTORY.DeleteTimer(camera_frame_timer);
      camera_frame_timer = NULL;
    }

  if(record_timer)
    {
      GEN_XFACTORY.DeleteTimer(record_timer);
      record_timer = NULL;
    }

  if(xtimer)
    {
      GEN_XFACTORY.DeleteTimer(xtimer);
      xtimer = NULL;
    }

  #ifdef DIO_CAMERA_ACTIVE
  if(cameraenum)
    {
      GEN_DIOFACTORY.DeleteCameraEnumDevices(cameraenum);
      cameraenum = NULL;
    }
  #endif

  APPFLOW_EXTENDED.APPEnd();
  APPFLOW_EXTENDED.DelInstance();
  APPFLOW_CFG.DelInstance();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UpdateInput()
* @brief      Updates input state.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UpdateInput()
{
  // Mirror UI_System / XTraceMonitor: feed mouse/touch into GEN_USERINTERFACE.
  if(cursor && GetMainScreen())
    {
      int height = GetMainScreen()->GetHeight();

      static int  cursor_x      = 0;
      static int  cursor_y      = 0;
      static bool recs_scrolled = false;   // suppress row open after list/bar scroll drag

      int  now_cursor_x = (int)cursor->GetX();
      int  now_cursor_y = (int)height - (int)cursor->GetY();
      bool edit_owned   = false;
      bool bar_owned    = false;

      if(cursor->GetMotion()->IsReadyToTest(50))
        {
          cursor->GetMotion()->InvertYAxis(height);
          double scroll_before = 0.0;
          UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
          UI_PROPERTY_SCROLLEABLE* sc_list = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(recslist);
          if(sc_list) scroll_before = sc_list->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);

          GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOTION, cursor->GetMotion());

          if(sc_list &&
             (sc_list->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL) != scroll_before))
            {
              recs_scrolled = true;
            }
          cursor->GetMotion()->Reset();
        }
       else if(cursor->GetMotion()->GetNPoints() < 50)
        {
          bool changed = false;

          if(cursor_x != now_cursor_x)
            {
              cursor_x = now_cursor_x;
              changed  = true;
            }

          if(cursor_y != now_cursor_y)
            {
              cursor_y = now_cursor_y;
              changed  = true;
            }

          if(changed)
            {
              GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOVE, cursor_x, cursor_y);
            }

          bool mouseheld = (button[UI_CAMERAMONITOR_BUTTON_MOUSE] && button[UI_CAMERAMONITOR_BUTTON_MOUSE]->IsPressed());
          if(mouseheld)
            {
              bar_owned = GEN_USERINTERFACE.ScrollBar_OnPointer(now_cursor_x, now_cursor_y, true);
              if(bar_owned) recs_scrolled = true;
              if(!bar_owned)
                {
                  edit_owned = GEN_USERINTERFACE.EditText_OnPointer(now_cursor_x, now_cursor_y, true);
                }
              if(bar_owned || edit_owned) cursor->GetMotion()->Reset();
            }
           else
            {
              bar_owned  = GEN_USERINTERFACE.ScrollBar_OnPointer(cursor_x, cursor_y, false);
              edit_owned = GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, false);
            }

          if(button[UI_CAMERAMONITOR_BUTTON_TOUCHSCREEN])
            {
              if(button[UI_CAMERAMONITOR_BUTTON_TOUCHSCREEN]->IsPressed())
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOVE, cursor_x, cursor_y);
                  if(GEN_USERINTERFACE.ScrollBar_OnPointer(cursor_x, cursor_y, true))
                    {
                      recs_scrolled = true;
                      cursor->GetMotion()->Reset();
                    }
                   else if(GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, true))
                    {
                      cursor->GetMotion()->Reset();
                    }
                   else if(UI_ConsoleHitTest(cursor_x, cursor_y))
                    {
                      UI_ConsoleOnClick();
                      cursor->GetMotion()->Reset();
                    }
                   else if(console_expanded)
                    {
                      if(UI_IsChromeHit(cursor_x, cursor_y))
                        {
                          GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, cursor_x, cursor_y);
                        }
                      cursor->GetMotion()->Reset();
                    }
                   else
                    {
                      GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, cursor_x, cursor_y);
                      cursor->GetMotion()->Reset();
                    }
                }
               else
                {
                  GEN_USERINTERFACE.ScrollBar_OnPointer(cursor_x, cursor_y, false);
                  GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, false);
                }
            }
        }

      // Expanded console is app-modal: no list hover / app preselect under it.
      if(console_expanded)
        {
          if(recs_preselect != -1)
            {
              recs_preselect = -1;
              UI_ApplyRecordingsSelectionChrome();
            }
        }
       else if(!bar_owned && !GEN_USERINTERFACE.ScrollBar_IsDragging())
        {
          // UI_System-style preselect: list-relative hit-test (nested row AABB Y is unreliable).
          int hover = UI_RecsHitTest(now_cursor_x, now_cursor_y);
          if(hover != recs_preselect)
            {
              recs_preselect = hover;
              UI_ApplyRecordingsSelectionChrome();
            }
        }

      if(button[UI_CAMERAMONITOR_BUTTON_MOUSE] && button[UI_CAMERAMONITOR_BUTTON_MOUSE]->IsPressedWithRelease())
        {
          const bool skip_click = recs_scrolled || GEN_USERINTERFACE.ScrollBar_IsDragging();
          recs_scrolled = false;

          // While a capture combo popup is open, never let EditText_OnPointer consume the release _
          // the combo field AABB sits under the seam and would swallow option clicks.
          const bool cameras_menu_open_click = (combo_cameras && combo_cameras->IsMenuVisible()) ||
                                              (combo_cam_res && combo_cam_res->IsMenuVisible());
          if(!edit_owned && !cameras_menu_open_click)
            {
              edit_owned = GEN_USERINTERFACE.EditText_OnPointer(now_cursor_x, now_cursor_y, false);
            }
          GEN_USERINTERFACE.ScrollBar_OnPointer(now_cursor_x, now_cursor_y, false);

          if(skip_click)
            {
              // Scroll gesture ended on release _ do not open the row under the pointer.
            }
           else if(cameras_menu_open_click)
            {
              // Hit-test options directly: PreSelect/Select can miss the upward overhang
              // (video preview timing / seam with the combo field).
              if(!Camera_TryPickOpenMenuOption(now_cursor_x, now_cursor_y))
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, now_cursor_x, now_cursor_y);
                }
            }
           else if(!edit_owned && UI_ConsoleHitTest(now_cursor_x, now_cursor_y))
            {
              UI_ConsoleOnClick();
            }
           else if(!edit_owned && enlarge_mode != UI_CAMERAMONITOR_ENLARGE_NONE)
            {
              // Direct AABB hit: PreSelect/Select can miss the icon child of btn_view_exit.
              if(UI_EnlargeExitHitTest(now_cursor_x, now_cursor_y))
                {
                  UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGE_NONE);
                }
               else if(UI_IsChromeHit(now_cursor_x, now_cursor_y))
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, now_cursor_x, now_cursor_y);
                }
            }
           else if(!edit_owned && console_expanded)
            {
              if(UI_IsChromeHit(now_cursor_x, now_cursor_y))
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, now_cursor_x, now_cursor_y);
                }
            }
           else if(!edit_owned)
            {
              // Nested scroll rows can miss PreSelect clip tests _ resolve recordings clicks here.
              int rec_index = UI_RecsHitTest(now_cursor_x, now_cursor_y);
              if(rec_index >= 0)
                {
                  Videos_OpenIndex((XDWORD)rec_index);
                  UI_ApplyRecordingsSelectionChrome();
                }
               else
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, now_cursor_x, now_cursor_y);
                }
            }

          cursor->GetMotion()->Reset();
        }
    }

  if(button[UI_CAMERAMONITOR_BUTTON_ESC])
    {
      if(button[UI_CAMERAMONITOR_BUTTON_ESC]->IsPressed())
        {
          // Enlarge / expanded console: Esc exits that mode instead of quitting.
          if(enlarge_mode != UI_CAMERAMONITOR_ENLARGE_NONE) UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGE_NONE);
           else if(console_expanded) UI_ConsoleSetExpanded(false);
           else                exitapp = true;
        }
    }

  // F8 toggles app-message console (same as single-click; reliable for keyboard / automation).
  #ifdef WINDOWS
  {
    static bool f8_was_down = false;
    const bool f8_down = ((GetAsyncKeyState(VK_F8) & 0x8000) != 0);
    if(f8_down && !f8_was_down) UI_ConsoleToggleExpanded();
    f8_was_down = f8_down;
  }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Ini_Graphics(GRPSCREEN* screen)
* @brief      Initializes graphics screen options.
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen to configure.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Ini_Graphics(GRPSCREEN* screen)
{
  if(!screen) return false;

  //--------------------------------------------------------------------------------------

  screen->SetPosition(40, 40);
  screen->SetWidth(UI_CAMERAMONITOR_LAYOUT_WIDTH);
  screen->SetHeight(UI_CAMERAMONITOR_LAYOUT_HEIGHT);

  // Seed title before chrome/native caption load; chrome title element picks this up.
  screen->GetTitle()->Set(APPLICATION_NAMEAPP);
  screen->SetDesktopScreenSelected(GRPSCREENTYPE_DESKTOP_MAIN);

  //--------------------------------------------------------------------------------------

  UserInterface_CFGChromes(screen);

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Ini_Canvas(GRPSCREEN* screen)
* @brief      Initializes the canvas / viewport.
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen where the viewport is created.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Ini_Canvas(GRPSCREEN* screen)
{
  if(!screen) return false;
    
  return screen->CreateViewport(APPLICATION_GUI_CAMERAMONITOR_VIEWPORT_ID, 0.0f, 0.0f, (float)screen->GetWidth(), (float)screen->GetHeight(), 0, 0, screen->GetWidth(), screen->GetHeight());   
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Ini_UserInterface(bool on)
* @brief      Initializes or ends the user interface.
* @ingroup    EXAMPLES
*
* @param[in]  on : true to enable; false to disable.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Ini_UserInterface(bool on)
{  
  if(!on)
    { 
      GEN_USERINTERFACE.SubscribeOutputEvents(false, this, &GEN_USERINTERFACE.GetInstance());
      GEN_USERINTERFACE.SubscribeInputEvents(false);
      GEN_USERINTERFACE.DelInstance();

      combo_cameras     = NULL;
      combo_cam_res     = NULL;
      combo_videos      = NULL;
      preview_camera    = NULL;
      preview_playback  = NULL;
      play_progress     = NULL;
      for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++) rec_rows[c] = NULL;

      return true;
    }

  GRPSCREEN*    screen    = NULL;
  GRPVIEWPORT*  viewport  = NULL;
  GRP2DCANVAS*  canvas    = NULL;
  XPATH         xpath;
  
  screen = GetMainScreen();
  if(!screen) return false;  

  viewport = screen->GetViewport(0);
  if(!viewport) return false;

  canvas = viewport->GetCanvas();
  if(!canvas) return false;
 
  // Folder layout (not zip): SVG icons resolve via GRAPHICS path + GetOrAddAnimationCache.
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, xpath);
  xpath.Slash_Add();
  xpath.Add(NL("video/video.xml"));
    
  if(!GEN_USERINTERFACE.Load(xpath, screen, 0)) 
    {
      return false;
    }

  GEN_USERINTERFACE.SubscribeInputEvents(true);
  GEN_USERINTERFACE.SubscribeOutputEvents(true, this, &GEN_USERINTERFACE.GetInstance());

  GEN_USERINTERFACE.Layout_PutBackground();
  GEN_USERINTERFACE.Elements_SetToRedraw();  

  if(!UI_BindElements()) return false;

  // Rasterize transport SVGs once into GEN animation cache (icons/*.svg@WxH).
  UI_CacheTransportIcons();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_BindElements()
* @brief      Caches UI element pointers for the Camera Monitor layout.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_BindElements()
{
  combo_cameras    = (UI_ELEMENT_COMBO*)GEN_USERINTERFACE.Element_Get(NL("combo_cameras"), UI_ELEMENT_TYPE_COMBO);
  combo_cam_res    = (UI_ELEMENT_COMBO*)GEN_USERINTERFACE.Element_Get(NL("combo_cam_res"), UI_ELEMENT_TYPE_COMBO);
  combo_videos     = (UI_ELEMENT_COMBO*)GEN_USERINTERFACE.Element_Get(NL("combo_videos") , UI_ELEMENT_TYPE_COMBO);
  if(combo_cam_res) combo_cam_res->SetTextEditable(false);
  preview_camera   = GEN_USERINTERFACE.Element_Get(NL("cam_preview") , UI_ELEMENT_TYPE_FORM);
  preview_playback = (UI_ELEMENT_VIDEO*)GEN_USERINTERFACE.Element_Get(NL("play_preview"), UI_ELEMENT_TYPE_VIDEO);
  play_progress    = (UI_ELEMENT_PROGRESSBAR*)GEN_USERINTERFACE.Element_Get(NL("play_progress"), UI_ELEMENT_TYPE_PROGRESSBAR);
  log_console      = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  btn_view_exit    = GEN_USERINTERFACE.Element_Get(NL("btn_view_exit"), UI_ELEMENT_TYPE_BUTTON);
  if(btn_view_exit) btn_view_exit->SetVisible(false);

  for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++)
    {
      XSTRING name;
      name.Format(NL("rec_%d"), c);
      rec_rows[c] = GEN_USERINTERFACE.Element_Get(name.Get(), UI_ELEMENT_TYPE_BUTTON);
    }

  // Capture/playback frames must never show overlay scrollbars (forms default overflow=AUTO).
  XCHAR* noscroll[] = { NL("panel_live"), NL("panel_play"), NL("panel_recs"),
                        NL("cam_preview"), NL("live_hdr"), NL("play_hdr") };
  for(XDWORD c=0; c<(XDWORD)(sizeof(noscroll)/sizeof(noscroll[0])); c++)
    {
      UI_ELEMENT* el = GEN_USERINTERFACE.Element_Get(noscroll[c], UI_ELEMENT_TYPE_FORM);
      UI_PROPERTY_SCROLLEABLE* sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(el);
      if(!sc) continue;
      sc->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_HIDDEN);
      sc->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, false);
      sc->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, false);
    }

  // Only the recordings list body scrolls; header/columns stay fixed.
  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  if(recslist)
    {
      UI_PROPERTY_SCROLLEABLE* sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(recslist);
      if(sc)
        {
          sc->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, UI_OVERFLOW_HIDDEN);
          sc->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , UI_OVERFLOW_AUTO);
          sc->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
          sc->Scroll_SetActivateAuto(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);
          sc->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
        }
    }

  UI_SetFooterBrandVersion();
  UI_InitAppConsole();
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  UI_UpdateSurveillanceChrome();
  #else
  {
    // Layout still lists the surveillance badge; hide it when the feature is not compiled.
    UI_ELEMENT* surv = GEN_USERINTERFACE.Element_Get(NL("live_surveillance"), UI_ELEMENT_TYPE_TEXT);
    if(surv) surv->SetVisible(false);
  }
  #endif
  UI_AlignHeaderStatuses();
  Preview_CaptureSlots();

  // Keep authored panel + slot AABBs for enlarge enter/exit.
  UI_ELEMENT* livepanel = GEN_USERINTERFACE.Element_Get(NL("panel_live"), UI_ELEMENT_TYPE_FORM);
  if(livepanel && livepanel->GetBoundaryLine())
    {
      panel_live_x = livepanel->GetXPosition();
      panel_live_y = livepanel->GetYPosition();
      panel_live_w = livepanel->GetBoundaryLine()->width;
      panel_live_h = livepanel->GetBoundaryLine()->height;
      panel_live_border = livepanel->GetBorderWidth();
      panel_live_round  = livepanel->GetRoundRect();
    }
  UI_ELEMENT* playpanel = GEN_USERINTERFACE.Element_Get(NL("panel_play"), UI_ELEMENT_TYPE_FORM);
  if(playpanel && playpanel->GetBoundaryLine())
    {
      panel_play_x = playpanel->GetXPosition();
      panel_play_y = playpanel->GetYPosition();
      panel_play_w = playpanel->GetBoundaryLine()->width;
      panel_play_h = playpanel->GetBoundaryLine()->height;
      panel_play_border = playpanel->GetBorderWidth();
      panel_play_round  = playpanel->GetRoundRect();
    }
  cam_slot_normal_x = cam_slot_x; cam_slot_normal_y = cam_slot_y;
  cam_slot_normal_w = cam_slot_w; cam_slot_normal_h = cam_slot_h;
  play_slot_normal_x = play_slot_x; play_slot_normal_y = play_slot_y;
  play_slot_normal_w = play_slot_w; play_slot_normal_h = play_slot_h;

  return (preview_camera != NULL && preview_playback != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_SetFooterBrandVersion()
* @brief      Sets footer "Ver. x.x.x" like XTraceMonitor (bold + gen_ink), centered under brand icon.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_SetFooterBrandVersion()
{
  UI_ELEMENT*      brand = GEN_USERINTERFACE.Element_Get(NL("footer_brand_icon"), UI_ELEMENT_TYPE_IMAGE);
  UI_ELEMENT_TEXT* txt   = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("footer_brand_ver_txt"), UI_ELEMENT_TYPE_TEXT);
  if(!brand || !txt || !txt->GetText() || !brand->GetBoundaryLine() || !txt->GetBoundaryLine()) return false;

  XSTRING ver;
  ver.AddFormat(NL("Ver. %d.%d.%d"), APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  txt->GetText()->Set(ver.Get());
  txt->SetFontFace(NL("bold"));

  XDWORD sf = txt->GetSizeFont();
  if(sf < 1) sf = 13;
  txt->SetSizeFont(sf);

  // XTraceMonitor About / brand version accent (gen_ink 102,153,255).
  if(txt->GetColor())
    {
      txt->GetColor()->SetRed  (102);
      txt->GetColor()->SetGreen(153);
      txt->GetColor()->SetBlue (255);
      txt->GetColor()->SetAlpha(255);
      txt->GetColor()->SetValid(true);
      txt->SetColorSet(true);
    }

  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
  UI_SKINCANVAS* skin = NULL;
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  double tw = 0.0;
  if(skin)
    {
      GRP2DCANVAS* canvas = skin->GetCanvas();
      XSTRING prev_face;
      if(canvas)
        {
          XSTRING* selected = canvas->VectorFont_GetSelected();
          if(selected && !selected->IsEmpty()) prev_face = selected->Get();
          canvas->VectorFont_Select(NL("bold"));
        }
      tw = skin->GetWidthString(txt->GetText()->Get(), sf);
      if(canvas)
        {
          if(!prev_face.IsEmpty()) canvas->VectorFont_Select(prev_face.Get());
           else                    canvas->VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);
        }
    }
  if(tw < 1.0) tw = (double)txt->GetText()->GetSize() * (double)sf * 0.55;

  double new_w = tw + 4.0;
  if(new_w < 28.0) new_w = 28.0;

  // Nested under footer_bar: center version text under brand icon (father-relative X).
  UI_ELEMENT* father = txt->GetFather();
  const double brand_abs_x = brand->GetXPosition();
  const double brand_w     = brand->GetBoundaryLine()->width;
  const double brand_cx    = brand_abs_x + (brand_w * 0.5);
  double father_abs_x = father ? father->GetXPosition() : 0.0;
  const double new_rel_x = brand_cx - (new_w * 0.5) - father_abs_x;
  const double txt_y     = txt->GetYPosition();

  txt->GetBoundaryLine()->x      = new_rel_x;
  txt->GetBoundaryLine()->y      = txt_y;
  txt->GetBoundaryLine()->width  = new_w;
  txt->SetIntrinsicWidth(new_w);
  txt->SetXPosition(new_rel_x);
  txt->SetYPosition(txt_y);
  txt->SetMustReDraw(true);
  if(brand) brand->SetMustReDraw(true);
  GEN_USERINTERFACE.Elements_SetToRedraw(txt, true);
  GEN_USERINTERFACE.Elements_SetToRedraw(brand, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_CacheTransportIcons()
* @brief      Pre-rasterizes transport SVG icons into GEN's animation bitmap cache.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_CacheTransportIcons()
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  GRPVIEWPORT* viewport = screen->GetViewport(APPLICATION_GUI_CAMERAMONITOR_VIEWPORT_ID);
  if(!viewport) return false;

  GRP2DCANVAS* canvas = viewport->GetCanvas();
  if(!canvas) return false;

  // Pre-warm GEN SVG_bitmap cache (same key as layout animation <image width height>).
  struct ICONCACHEENTRY
  {
    XCHAR* resource;
    double width;
    double height;
  };

  ICONCACHEENTRY icons[] =
    {
      { NL("icons/previous.svg")  , 24.0, 24.0 },
      { NL("icons/rewind.svg")    , 24.0, 24.0 },
      { NL("icons/play.svg")      , 24.0, 24.0 },
      { NL("icons/pause.svg")     , 24.0, 24.0 },
      { NL("icons/stop.svg")      , 24.0, 24.0 },
      { NL("icons/forward.svg")   , 24.0, 24.0 },
      { NL("icons/next.svg")      , 24.0, 24.0 },
      { NL("icons/fullscreen.svg"), 24.0, 24.0 },
      { NL("icons/return.png")      , 24.0, 24.0 },
      { NL("icons/return_back.png") , 24.0, 24.0 },
      { NL("icons/record.png")    , 24.0, 24.0 },
    };

  GRPPROPERTYMODE mode = canvas->GetMode();
  if(mode == GRPPROPERTYMODE_XX_UNKNOWN) mode = GRPPROPERTYMODE_32_RGBA_8888;

  bool ok = true;
  for(XDWORD c=0; c<(XDWORD)(sizeof(icons)/sizeof(icons[0])); c++)
    {
      UI_ANIMATION* anim = GEN_USERINTERFACE.GetOrAddAnimationCache(UI_SKIN_DRAWMODE_CANVAS,
                                                                    mode,
                                                                    NL(""),
                                                                    icons[c].resource,
                                                                    canvas,
                                                                    icons[c].width,
                                                                    icons[c].height);
      if(!anim || !anim->GetBitmap())
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_WARNING, NL("[UI_CameraMonitor] SVG cache miss: %s @%.0fx%.0f"), icons[c].resource, icons[c].width, icons[c].height);
          ok = false;
        }
    }

  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_SetText(XCHAR* name, XCHAR* value)
* @brief      Sets a text element by name.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_SetText(XCHAR* name, XCHAR* value)
{
  if(!name || !value) return false;

  UI_ELEMENT_TEXT* text = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(name, UI_ELEMENT_TYPE_TEXT);
  if(!text || !text->GetText()) return false;

  // M1: skip Set + dirty when the caption is already identical.
  if(!text->GetText()->Compare(value, false)) return true;

  text->GetText()->Set(value);
  GEN_USERINTERFACE.Elements_SetToRedraw(text);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::FormatTimeMMSS(XDWORD frames, XDWORD fps, XSTRING& out)
* @brief      Formats frame index as MM:SS.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::FormatTimeMMSS(XDWORD frames, XDWORD fps, XSTRING& out)
{
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;
  XDWORD total = frames / fps;
  out.Format(NL("%02d:%02d"), (int)(total / 60), (int)(total % 60));
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::FormatFileSize(XQWORD bytes, XSTRING& out)
* @brief      Formats a byte size for the recordings list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::FormatFileSize(XQWORD bytes, XSTRING& out)
{
  if(bytes < 1024ULL)
    {
      out.Format(NL("%u B"), (XDWORD)bytes);
    }
   else if(bytes < 1024ULL * 1024ULL)
    {
      out.Format(NL("%u KB"), (XDWORD)(bytes / 1024ULL));
    }
   else
    {
      out.Format(NL("%u MB"), (XDWORD)(bytes / (1024ULL * 1024ULL)));
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::ParseVideoFileMeta(XCHAR* filename, XSTRING& fecha, XSTRING& dia, XSTRING& hora, XSTRING& size)
* @brief      Parses YYYYMMDD_HHMMSS name, day-of-week, and file size for list columns.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::ParseVideoFileMeta(XCHAR* filename, XSTRING& fecha, XSTRING& dia, XSTRING& hora, XSTRING& size)
{
  fecha = NL("--/--/----");
  dia   = NL("--");
  hora  = NL("--:--:--");
  size  = NL("--");

  if(!filename) return false;

  XSTRING name(filename);
  // Expected: YYYYMMDD_HHMMSS.ext _ parse by fixed offsets (UnFormat %0Nd does not advance).
  if(name.GetSize() >= 15)
    {
      auto digits2 = [&](int i) -> int
        {
          XCHAR a = name.Get()[i];
          XCHAR b = name.Get()[i + 1];
          if(a < _C('0') || a > _C('9') || b < _C('0') || b > _C('9')) return -1;
          return (int)(a - _C('0')) * 10 + (int)(b - _C('0'));
        };
      auto digits4 = [&](int i) -> int
        {
          int hi = digits2(i);
          int lo = digits2(i + 2);
          if(hi < 0 || lo < 0) return -1;
          return hi * 100 + lo;
        };

      int y  = digits4(0);
      int mo = digits2(4);
      int d  = digits2(6);
      int h  = digits2(9);
      int mi = digits2(11);
      int s  = digits2(13);
      if(y > 0 && mo >= 1 && mo <= 12 && d >= 1 && d <= 31 &&
         h >= 0 && h <= 23 && mi >= 0 && mi <= 59 && s >= 0 && s <= 59 &&
         name.Get()[8] == _C('_'))
        {
          fecha.Format(NL("%02d/%02d/%04d"), d, mo, y);
          hora.Format(NL("%02d:%02d:%02d"), h, mi, s);

          XDATETIME* dt = GEN_XFACTORY.CreateDateTime();
          if(dt)
            {
              dt->SetYear(y);
              dt->SetMonth(mo);
              dt->SetDay(d);
              dt->SetHours(h);
              dt->SetMinutes(mi);
              dt->SetSeconds(s);
              dt->GetDayOfWeekString(dia);
              GEN_XFACTORY.DeleteDateTime(dt);
            }
        }
    }

  XPATH xpath;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, xpath);
  xpath.Slash_Add();
  xpath.Add(filename);

  XQWORD filesize = 0;
  XFILE* xfile = GEN_XFACTORY.Create_File();
  if(xfile)
    {
      if(xfile->Open(xpath.Get(), true))
        {
          filesize = xfile->GetSize();
          xfile->Close();
        }
      GEN_XFACTORY.Delete_File(xfile);
    }

  FormatFileSize(filesize, size);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_InitAppConsole()
* @brief      Binds the footer app-message console (XTraceMonitor-style UI_ELEMENT_CONSOLE).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_InitAppConsole()
{
  if(!log_console) log_console = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  if(!log_console) return false;

  console_expanded            = false;
  console_foot_y              = log_console->GetYPosition();
  console_gap_cleanup_frames  = 0;

  // Fixed 20-line history; bars stay hidden. Collapsed uses AUTO so lim pins the last 4 lines.
  log_console->SetAutoscroll(true);
  log_console->SetMaxLines(UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED);
  log_console->SetMaxLinesOff(UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED);
  log_console->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  log_console->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  log_console->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  log_console->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  // Opaque plate always (expanded must not show list ink through the panel).
  if(log_console->GetBackgroundColor())
    {
      log_console->GetBackgroundColor()->SetFromString(NL("32,38,48"));
      log_console->GetBackgroundColor()->SetAlpha(255);
      log_console->SetBackgroundColorSet(true);
    }

  console_msg_count = 0;
  UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GREEN, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_MONITOR_LISTO);
  UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GRAY,  UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CONSOLA_DE_MENSAJES_DE_APLICACION);
  UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GRAY,  UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CLIC_PARA_EXPANDIR_CONTRAER);

  UI_ConsoleApplyGeometry();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleFormatLine(const UI_CAMERAMONITOR_CONSOLE_ENTRY& entry, XSTRING& out)
* @brief      Builds one console line from a translate ID and stored Format args.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleFormatLine(const UI_CAMERAMONITOR_CONSOLE_ENTRY& entry, XSTRING& out)
{
  out.Empty();
  if(!entry.id) return false;

  XCHAR* mask = TL((UI_CAMERAMONITOR_TRANSLATEID)entry.id);
  if(!mask) return false;

  if(entry.nargs == 0)
    {
      out.Set(mask);
      return true;
    }

  // Camara cambiada + optional " (antes %s)" suffix (two translate IDs, like XTM composed status).
  if(entry.id == (XDWORD)UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_CAMBIADA && entry.nargs >= 2)
    {
      XSTRING head;
      XSTRING tail;
      head.Format(mask, entry.arg[0].Get());
      tail.Format(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_ANTES), entry.arg[1].Get());
      out = head;
      out.Add(tail.Get());
      return true;
    }

  if(entry.nargs == 1)
    {
      out.Format(mask, entry.arg[0].Get());
      return true;
    }
  if(entry.nargs == 2)
    {
      out.Format(mask, entry.arg[0].Get(), entry.arg[1].Get());
      return true;
    }
  if(entry.nargs == 3)
    {
      out.Format(mask, entry.arg[0].Get(), entry.arg[1].Get(), entry.arg[2].Get());
      return true;
    }

  out.Format(mask, entry.arg[0].Get(), entry.arg[1].Get(), entry.arg[2].Get(), entry.arg[3].Get());
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleRefresh()
* @brief      Rebuilds the footer console from stored translate IDs (language change).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleRefresh()
{
  if(!log_console) log_console = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  if(!log_console) return false;

  log_console->Clear();
  for(XDWORD c=0; c<console_msg_count; c++)
    {
      XSTRING line;
      if(!UI_ConsoleFormatLine(console_msgs[c], line)) continue;
      log_console->PrintColor(console_msgs[c].colorindex, line.Get());
    }

  if(!console_expanded) UI_ConsolePinToTail();
  GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleLog(XBYTE colorindex, XDWORD translate_id, ...)
* @brief      Appends a translatable console line (ID + optional Format args).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleLog(XBYTE colorindex, XDWORD translate_id)
{
  return UI_ConsoleLog(colorindex, translate_id, NULL, NULL, NULL, NULL);
}


bool UI_CAMERAMONITOR::UI_ConsoleLog(XBYTE colorindex, XDWORD translate_id, XCHAR* arg0)
{
  return UI_ConsoleLog(colorindex, translate_id, arg0, NULL, NULL, NULL);
}


bool UI_CAMERAMONITOR::UI_ConsoleLog(XBYTE colorindex, XDWORD translate_id, XCHAR* arg0, XCHAR* arg1)
{
  return UI_ConsoleLog(colorindex, translate_id, arg0, arg1, NULL, NULL);
}


bool UI_CAMERAMONITOR::UI_ConsoleLog(XBYTE colorindex, XDWORD translate_id, XCHAR* arg0, XCHAR* arg1, XCHAR* arg2)
{
  return UI_ConsoleLog(colorindex, translate_id, arg0, arg1, arg2, NULL);
}


bool UI_CAMERAMONITOR::UI_ConsoleLog(XBYTE colorindex, XDWORD translate_id, XCHAR* arg0, XCHAR* arg1, XCHAR* arg2, XCHAR* arg3)
{
  if(!translate_id) return false;
  if(!log_console) log_console = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  if(!log_console) return false;

  UI_CAMERAMONITOR_CONSOLE_ENTRY entry;
  entry.id         = translate_id;
  entry.colorindex = colorindex;
  entry.nargs      = 0;
  if(arg0) { entry.arg[0].Set(arg0); entry.nargs = 1; }
  if(arg1) { entry.arg[1].Set(arg1); entry.nargs = 2; }
  if(arg2) { entry.arg[2].Set(arg2); entry.nargs = 3; }
  if(arg3) { entry.arg[3].Set(arg3); entry.nargs = 4; }

  if(console_msg_count < (XDWORD)UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED)
    {
      console_msgs[console_msg_count] = entry;
      console_msg_count++;
    }
   else
    {
      for(XDWORD c=1; c<(XDWORD)UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED; c++)
        {
          console_msgs[c - 1] = console_msgs[c];
        }
      console_msgs[UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED - 1] = entry;
      console_msg_count = (XDWORD)UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED;
    }

  XSTRING line;
  if(!UI_ConsoleFormatLine(entry, line)) return false;
  log_console->PrintColor(colorindex, line.Get());
  if(!console_expanded) UI_ConsolePinToTail();
  GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_AfterLanguageChange()
* @brief      After Layouts_ApplyTranslations: refresh console lines and chrome title.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_AfterLanguageChange()
{
  UI_ConsoleRefresh();

  // Day-of-week strings come from GEN_TL via XDATETIME; they are cached in videometa.
  Videos_RefreshLocalizedMeta();

  // Runtime labels that are not #[TRANSLATE] masks.
  UI_UpdateStatus();
  UI_UpdateRecordingsRows();
  UI_UpdatePreviewOverlays();
  UI_SetFooterBrandVersion();

  if(GetMainScreen() && GetMainScreen()->GetTitle())
    {
      XSTRING title;
      title = TL(UI_CAMERAMONITOR_TRANSLATEID_TRANSLATESCAN_UI_LAYOUTSDEFAULTWINDOWSCHROMES_DEFAULTWINDOWSCHROMES_TITLE);
      GetMainScreen()->GetTitle()->Set(title.Get());

      UI_LAYOUT* chrome = GEN_USERINTERFACE.Layouts_Get(NL("chrome"));
      if(!chrome && GetMainScreen()->GetCFGChromesLayout()) chrome = GetMainScreen()->GetCFGChromesLayout();
      if(chrome)
        {
          UI_ELEMENT* title_el = chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_TITLE);
          if(title_el && title_el->GetType() == UI_ELEMENT_TYPE_TEXT)
            {
              UI_ELEMENT_TEXT* title_txt = (UI_ELEMENT_TEXT*)title_el;
              if(chrome->GetSkin() && chrome->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
                {
                  ((UI_SKINCANVAS*)chrome->GetSkin())->PrepareTextContentChange(title_txt);
                }
              title_txt->GetText()->Set(title.Get());
              title_txt->SetMustReDraw(true);
              GEN_USERINTERFACE.Elements_SetToRedraw(title_txt, true);
            }
        }
    }

  UI_LAYOUT* video = GEN_USERINTERFACE.Layouts_Get(NL("video"));
  if(video) video->Elements_SetToRedraw();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         double UI_CAMERAMONITOR::UI_ConsoleHeightForLines(XDWORD lines)
* @brief      Console box height for N visible text rows (matches Draw_Console pad/line pitch).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
double UI_CAMERAMONITOR::UI_ConsoleHeightForLines(XDWORD lines)
{
  if(!log_console) return 0.0;
  if(lines < 1) lines = 1;

  double sf = (double)log_console->GetSizeFont();
  if(sf < 1.0) sf = 11.0;
  double ls = (double)log_console->GetLineSpacing();
  double bw = 0.0;
  // Same as Draw_Form / FramedPanel: stroke may come from linecolor or border-color.
  if(log_console->GetBorderWidth() > 0.0)
    bw = log_console->GetBorderWidth();

  return ((double)lines * (sf + ls)) + (UI_CAMERAMONITOR_CONSOLE_PAD_Y * 2.0) + (bw * 2.0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleWipeRect(double left, double top, double right, double bottom)
* @brief      Copies the layout background into an AABB (clears expand/collapse ghosts).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleWipeRect(double left, double top, double right, double bottom, double pad)
{
  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
  if(!layout || !layout->GetSkin() || layout->GetSkin()->GetDrawMode() != UI_SKIN_DRAWMODE_CANVAS) return false;

  UI_SKINCANVAS* skin = (UI_SKINCANVAS*)layout->GetSkin();
  GRP2DCANVAS*   canvas = skin->GetCanvas();
  if(!canvas) return false;

  int cw = (int)canvas->GetWidth();
  int ch = (int)canvas->GetHeight();
  if((cw <= 0) || (ch <= 0)) return false;

  if(pad < 0.0) pad = 0.0;
  left   -= pad; top    -= pad;
  right  += pad; bottom += pad;
  if(left < 0.0) left = 0.0;
  if(top  < 0.0) top  = 0.0;
  if(right  > (double)cw) right  = (double)cw;
  if(bottom > (double)ch) bottom = (double)ch;
  // Half-open vertically [top, bottom): never paint the bottom row so a gap wipe
  // ending at the console top edge cannot erase the collapsed border.
  if((right <= left) || (bottom <= top)) return false;

  // Solid page color (layout backgroundcolor) _ NOT layout->GetBackground() bitmap: that
  // snapshot can still hold the expanded console, so "erasing" with it re-stamps the ghost.
  GRP2DCOLOR_RGBA8 page(21, 26, 33, 255);
  int ix1 = (int)left;
  int ix2 = (int)right;
  int iy1 = (int)top;
  int iy2 = (int)bottom;
  if(iy2 > ch) iy2 = ch;
  for(int py = iy1; py < iy2; py++)
    {
      for(int px = ix1; px < ix2; px++)
        {
          canvas->PutPixel((double)px, (double)py, &page);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsolePinToTail()
* @brief      Forces vertical displacement to the last visible lines (collapsed console).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsolePinToTail()
{
  if(!log_console || !log_console->GetBoundaryLine()) return false;

  // ContentExtent matches Draw_Console: visual rows * pitch + 2*pad_y (border is outside content).
  double sf = (double)log_console->GetSizeFont();
  if(sf < 1.0) sf = 11.0;
  double ls         = (double)log_console->GetLineSpacing();
  double lineheight = sf + ls;
  if(lineheight < 1.0) lineheight = 1.0;

  XDWORD nlines = log_console->GetLineCount();
  double content_h = ((double)nlines * lineheight) + (UI_CAMERAMONITOR_CONSOLE_PAD_Y * 2.0);

  // Viewport = full box (same as ResolveScrollPolicy / GetScrollViewportSize for console).
  double box_h = log_console->GetBoundaryLine()->height;
  if(box_h < 1.0) return false;

  log_console->SetContentHeight(content_h);

  // AUTO so ResolveScrollPolicy keeps lim < 0 while content exceeds the collapsed band.
  log_console->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, UI_OVERFLOW_AUTO);
  log_console->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, true);
  log_console->Scroll_ResolvePolicy(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, box_h, content_h);

  double lim = log_console->Scroll_GetLimit(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);
  if(lim < 0.0)
    {
      // Same line-aligned pin as Draw_Console follow (avoids half-glyph junk at the top).
      double rows = -lim / lineheight;
      double disp = -floor(rows + 1e-9) * lineheight;
      if(disp > 0.0) disp = 0.0;
      if(disp < lim) disp = lim;
      log_console->Scroll_SetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, disp);
    }
   else
    {
      log_console->Scroll_SetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, 0.0);
    }

  log_console->SetAutoscroll(true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleApplyGeometry()
* @brief      Sizes the app console for collapsed (4 lines) or expanded (20 lines); grows upward from foot_y.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleApplyGeometry()
{
  if(!log_console || !log_console->GetBoundaryLine()) return false;

  // Exact Draw_Console fit _ equal pad_y above first / below last line.
  double new_h = console_expanded ? UI_ConsoleHeightForLines(UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED)
                                  : UI_ConsoleHeightForLines(UI_CAMERAMONITOR_CONSOLE_LINES_COLLAPSED);
  if(new_h < 1.0) return false;

  double foot_y = console_foot_y;
  if(foot_y <= 0.0) foot_y = log_console->GetYPosition();

  UI_BOUNDARYLINE* bl = log_console->GetBoundaryLine();
  const double old_h = bl->height;
  const bool   same  = ((old_h == new_h) && (log_console->GetYPosition() == foot_y));
  const bool   collapsing = (old_h > new_h + 0.5);

  UI_ELEMENT* panel_recs = GEN_USERINTERFACE.Element_Get(NL("panel_recs"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* brand_icon = GEN_USERINTERFACE.Element_Get(NL("footer_brand_icon"), UI_ELEMENT_TYPE_IMAGE);
  UI_ELEMENT* brand_ver  = GEN_USERINTERFACE.Element_Get(NL("footer_brand_ver_txt"), UI_ELEMENT_TYPE_TEXT);
  UI_ELEMENT* footer_bar = GEN_USERINTERFACE.Element_Get(NL("footer_bar"), UI_ELEMENT_TYPE_FORM);
  UI_LAYOUT*  layout     = GEN_USERINTERFACE.Layouts_Get(NL("video"));
  UI_SKINCANVAS* skin    = NULL;
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  auto drop_area = [&](UI_ELEMENT* el)
    {
      if(!skin || !el) return;
      GRP2DREBUILDAREA* area = skin->GetRebuildAreaByElement(el);
      if(!area) return;
      XVECTOR<GRP2DREBUILDAREA*>* areas = skin->GetRebuildAreas();
      if(areas) areas->Delete(area);
      GEN_DELETE area;
    };

  if(skin && panel_recs) skin->DiscardFormBackdrop(panel_recs);

  // Collapse after expand: drop rebuild caches, solid-page-wipe the OLD tall AABB (layout
  // background bitmaps can still hold the expanded console _ do NOT blit those), shrink, then
  // let panel_recs redraw the overlapped list. Gap chrome is re-wiped for a few DrawFrames.
  const double console_x = log_console->GetXPosition();
  const double console_w = bl->width;
  const double old_top   = foot_y - old_h;
  const double new_top   = foot_y - new_h;

  if(collapsing && skin)
    {
      XVECTOR<GRP2DREBUILDAREA*>* areas = skin->GetRebuildAreas();
      if(areas)
        {
          while(areas->GetSize())
            {
              GRP2DREBUILDAREA* area = areas->Get(0);
              if(!area) { areas->Delete(area); continue; }
              UI_ELEMENT* owner = (UI_ELEMENT*)area->GetExtraData();
              if(owner) owner->SetMustReDraw(true);
              areas->Delete(area);
              GEN_DELETE area;
            }
        }
      skin->InvalidateCompositionCaches();
      if(panel_recs) skin->DiscardFormBackdrop(panel_recs);
      UI_ConsoleWipeRect(console_x, old_top, console_x + console_w, foot_y, 8.0);
    }
   else if(collapsing)
    {
      drop_area(log_console);
      UI_ConsoleWipeRect(console_x, old_top, console_x + console_w, foot_y, 8.0);
    }

  if(!same)
    {
      bl->height = new_h;
      log_console->SetIntrinsicHeight(new_h);
      log_console->SetYPosition(foot_y);
    }

  if(collapsing)
    {
      double gap_top = new_top;
      if(panel_recs) gap_top = panel_recs->GetYPosition();
      if(gap_top < new_top)
        {
          UI_ConsoleWipeRect(console_x, gap_top, console_x + console_w, new_top, 0.0);
        }
      console_gap_cleanup_frames = 8;
    }

  // Collapsed: AUTO + active so lim < 0 and Draw_Console follow pins the last lines.
  // Expanded: height fits the full 20-line buffer; no scroll axis / bars.
  log_console->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  log_console->Scroll_SetBarShown(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  log_console->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
  log_console->Scroll_SetVisible(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
  if(console_expanded)
    {
      log_console->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_HIDDEN);
      log_console->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
      log_console->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , false);
      log_console->Scroll_SetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, 0.0);
    }
   else
    {
      log_console->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, UI_OVERFLOW_HIDDEN);
      log_console->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , UI_OVERFLOW_AUTO);
      log_console->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL, false);
      log_console->Scroll_SetActivate(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL  , true);
      UI_ConsolePinToTail();
    }

  if(skin)
    {
      drop_area(log_console);
      drop_area(panel_recs);
      if(panel_recs) skin->DiscardFormBackdrop(panel_recs);
    }

  if(panel_recs)
    {
      panel_recs->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(panel_recs, true);
    }

  if(brand_icon)
    {
      brand_icon->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(brand_icon, true);
    }
  UI_SetFooterBrandVersion();
  if(brand_ver) GEN_USERINTERFACE.Elements_SetToRedraw(brand_ver, true);
  if(footer_bar) GEN_USERINTERFACE.Elements_SetToRedraw(footer_bar, true);

  // Opaque fill every expand/collapse (list must never show through the plate).
  if(log_console->GetBackgroundColor())
    {
      log_console->GetBackgroundColor()->SetFromString(NL("32,38,48"));
      log_console->GetBackgroundColor()->SetAlpha(255);
      log_console->SetBackgroundColorSet(true);
    }

  if(console_expanded) GEN_USERINTERFACE.Element_PutToLastPositionLayout(log_console);
  log_console->SetMustReDraw(true);
  GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleSetExpanded(bool expanded)
* @brief      Expands or collapses the app-message console (XTraceMonitor opstatus behaviour).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleSetExpanded(bool expanded)
{
  if(console_expanded == expanded) return UI_ConsoleApplyGeometry();

  console_expanded = expanded;
  if(console_expanded)
    {
      // Clear any app hover left under the rising console.
      if(recs_preselect != -1)
        {
          recs_preselect = -1;
          UI_ApplyRecordingsSelectionChrome();
        }
      GEN_USERINTERFACE.SetPreselectElement();
    }
  return UI_ConsoleApplyGeometry();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleToggleExpanded()
* @brief      Toggles the app-message console between 3-line and 20-line heights.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleToggleExpanded()
{
  return UI_ConsoleSetExpanded(!console_expanded);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleHitTest(int screen_x, int screen_y)
* @brief      Returns whether a screen point lies inside the app-message console.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleHitTest(int screen_x, int screen_y)
{
  if(!log_console || !log_console->GetBoundaryLine()) return false;

  double x = log_console->GetXPosition();
  double y = (console_foot_y > 0.0) ? console_foot_y : log_console->GetYPosition();
  double w = log_console->GetBoundaryLine()->width;
  double h = log_console->GetBoundaryLine()->height;
  double top = y - h;

  if((double)screen_x < x || (double)screen_x >= (x + w)) return false;
  if((double)screen_y < top || (double)screen_y >= y) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ConsoleOnClick()
* @brief      Single-click expands or collapses the app-message console.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ConsoleOnClick()
{
  return UI_ConsoleToggleExpanded();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_IsChromeHit(int screen_x, int screen_y)
* @brief      True when the design-space point lies on custom window chrome (caption / controls).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_IsChromeHit(int screen_x, int screen_y)
{
  UI_LAYOUT* chrome = GEN_USERINTERFACE.Layouts_Get(NL("chrome"));
  if(!chrome) return false;

  UI_ELEMENT* caption = chrome->Elements_Get(UI_ELEMENT_CHROMEROLE_CAPTION);
  if(!caption || !caption->GetBoundaryLine() || !caption->IsVisible()) return false;

  UI_BOUNDARYLINE bline;
  bline.x      = caption->GetXPosition();
  bline.y      = caption->GetYPosition();
  bline.width  = caption->GetBoundaryLine()->width;
  bline.height = caption->GetBoundaryLine()->height;
  return bline.IsWithin(screen_x, screen_y);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool UI_RecsRowPlateRect(...)
* @brief      Resolves the visible plate rect for a recordings row (text-cell anchored).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool UI_RecsRowPlateRect(UI_ELEMENT* row, int index,
                               double list_x, double list_top, double list_h, double list_w,
                               double scroll_x, double scroll_y, double pad, double step,
                               double& x, double& y, double& top, double& w, double& h)
{
  if(!row) return false;

  h = (double)UI_CAMERAMONITOR_REC_ROW_HEIGHT;
  // Keep clear of list/panel right border + RoundRect AA (panel_recs roundrect=8).
  const double inset_l = 4.0;
  const double inset_r = 8.0;
  w = list_w - inset_l - inset_r;
  if(w < 1.0) w = 1.0;
  x = list_x + inset_l + scroll_x;

  // Always index-based: unused XML slots keep negative ypos that must not drive paint/hit.
  // GEN child ypos is measured up from the father's BOTTOM edge. Screen bottom-edge:
  //   y = list_y - design_ypos + scroll_y, with design_ypos = list_h - pad - h - index*step
  // (rec_0 ypos=196 _ near the top of the list).
  double list_y   = list_top + list_h;
  double design_y = list_h - pad - h - (double)index * step;

  y   = list_y - design_y + scroll_y;
  top = y - h;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool UI_RecsRowIntersectsList(...)
* @brief      True when a row plate overlaps the list viewport (partial rows still count).
*
*---------------------------------------------------------------------------------------------------------------------*/
static bool UI_RecsRowIntersectsList(double top, double bottom, double list_top, double list_y)
{
  return (bottom > list_top + 0.5) && (top < list_y - 0.5);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR::UI_RecsHitTest(int screen_x, int screen_y)
* @brief      Returns recordings-row index under a design-space point, or -1.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR::UI_RecsHitTest(int screen_x, int screen_y)
{
  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  if(!recslist || !recslist->GetBoundaryLine()) return -1;

  const double step   = (double)(UI_CAMERAMONITOR_REC_ROW_HEIGHT + UI_CAMERAMONITOR_REC_ROW_GAP);
  const double pad    = 4.0;
  const double list_h = recslist->GetBoundaryLine()->height;
  const double list_w = recslist->GetBoundaryLine()->width;
  const double list_x = recslist->GetXPosition();
  const double list_y = recslist->GetYPosition();
  const double list_top = list_y - list_h;

  double scroll_x = 0.0;
  double scroll_y = 0.0;
  UI_PROPERTY_SCROLLEABLE* sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(recslist);
  if(sc)
    {
      scroll_x = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL);
      scroll_y = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);
    }

  for(int c = 0; c < UI_CAMERAMONITOR_REC_ROWS; c++)
    {
      if((XDWORD)c >= videofiles.GetSize()) break;
      UI_ELEMENT* row = rec_rows[c];
      if(!row || !row->IsVisible()) continue;

      double h = (double)UI_CAMERAMONITOR_REC_ROW_HEIGHT;
      double x = 0.0;
      double w = 0.0;
      double y = 0.0;
      double top = 0.0;
      if(!UI_RecsRowPlateRect(row, c, list_x, list_top, list_h, list_w, scroll_x, scroll_y, pad, step, x, y, top, w, h))
        continue;
      if(!UI_RecsRowIntersectsList(top, y, list_top, list_y))
        continue;

      const double hitpad = 2.0;
      if((double)screen_x >= (x - hitpad) && (double)screen_x < (x + w + hitpad) &&
         (double)screen_y > (top - hitpad) && (double)screen_y <= (y + hitpad))
        {
          return c;
        }
    }

  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_AlignHeaderStatuses()
* @brief      Right-aligns live/play header status with a 16px frame margin (mockup).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_AlignHeaderStatuses()
{
  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
  UI_SKINCANVAS* skin = NULL;
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  const double margin_r = 16.0;
  const double led_reserve = 14.0;

  // Right-align camera badge; leave room on the left for its LED.
  UI_ELEMENT_TEXT* badge = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_badge"), UI_ELEMENT_TYPE_TEXT);
  UI_ELEMENT* livepanel = GEN_USERINTERFACE.Element_Get(NL("panel_live"), UI_ELEMENT_TYPE_FORM);
  if(badge && livepanel && badge->GetBoundaryLine() && badge->GetText())
    {
      double fw = livepanel->GetBoundaryLine() ? livepanel->GetBoundaryLine()->width : 688.0;
      if(fw < 1.0) fw = 688.0;

      XDWORD sf = badge->GetSizeFont();
      if(sf < 1) sf = 11;
      double tw = skin ? skin->GetWidthString(badge->GetText()->Get(), sf) : (double)badge->GetText()->GetSize() * (double)sf * 0.55;
      if(tw < 24.0) tw = 24.0;

      double badge_x = fw - margin_r - tw;
      if(badge_x < 16.0 + led_reserve) badge_x = 16.0 + led_reserve;

      badge->GetBoundaryLine()->x     = badge_x;
      badge->GetBoundaryLine()->width = tw + 2.0;
      badge->SetIntrinsicWidth(tw + 2.0);
      badge->SetXPosition(livepanel->GetXPosition() + badge_x);
      GEN_USERINTERFACE.Elements_SetToRedraw(badge);

      #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
      // Surveillance label sits left of the camera LED (same header baseline).
      UI_ELEMENT_TEXT* surv = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_surveillance"), UI_ELEMENT_TYPE_TEXT);
      if(surv && surv->IsVisible() && surv->GetBoundaryLine() && surv->GetText())
        {
          const double gap_between = 12.0;
          XDWORD ssf = surv->GetSizeFont();
          if(ssf < 1) ssf = 11;
          double stw = skin ? skin->GetWidthString(surv->GetText()->Get(), ssf)
                            : (double)surv->GetText()->GetSize() * (double)ssf * 0.55;
          if(stw < 24.0) stw = 24.0;

          double surv_right = badge_x - led_reserve - gap_between;
          double surv_x = surv_right - stw;
          if(surv_x < 16.0 + led_reserve) surv_x = 16.0 + led_reserve;

          surv->GetBoundaryLine()->x     = surv_x;
          surv->GetBoundaryLine()->width = stw + 2.0;
          surv->SetIntrinsicWidth(stw + 2.0);
          surv->SetXPosition(livepanel->GetXPosition() + surv_x);
          GEN_USERINTERFACE.Elements_SetToRedraw(surv);
        }
      #endif
    }

  UI_ELEMENT_TEXT* playstatus = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("play_status"), UI_ELEMENT_TYPE_TEXT);
  UI_ELEMENT* playpanel = GEN_USERINTERFACE.Element_Get(NL("panel_play"), UI_ELEMENT_TYPE_FORM);
  if(playstatus && playpanel && playstatus->GetBoundaryLine() && playstatus->GetText())
    {
      double fw = playpanel->GetBoundaryLine() ? playpanel->GetBoundaryLine()->width : 688.0;
      if(fw < 1.0) fw = 688.0;

      XDWORD sf = playstatus->GetSizeFont();
      if(sf < 1) sf = 11;
      double tw = skin ? skin->GetWidthString(playstatus->GetText()->Get(), sf) : (double)playstatus->GetText()->GetSize() * (double)sf * 0.55;
      if(tw < 20.0) tw = 20.0;

      double status_x = fw - margin_r - tw;
      if(status_x < 16.0) status_x = 16.0;

      playstatus->GetBoundaryLine()->x     = status_x;
      playstatus->GetBoundaryLine()->width = tw + 2.0;
      playstatus->SetIntrinsicWidth(tw + 2.0);
      playstatus->SetXPosition(playpanel->GetXPosition() + status_x);
      GEN_USERINTERFACE.Elements_SetToRedraw(playstatus);
    }

  return true;
}


#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_UpdateSurveillanceChrome()
* @brief      Shows/hides the orange surveillance-mode header badge (GEN blink=1000).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_UpdateSurveillanceChrome()
{
  UI_ELEMENT_TEXT* surv = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_surveillance"), UI_ELEMENT_TYPE_TEXT);
  if(!surv) return false;

  const bool show = APPFLOW_CFG.GetMotionEnable() && (enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE);

  if(show)
    {
      UI_SetText(NL("live_surveillance"), TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_MODO_VIGILANCIA));
      if(surv->GetColor())
        {
          surv->GetColor()->SetFromString(NL("255,140,40,255"));
          surv->SetColorSet(true);
        }
      if(!surv->IsBlinking()) surv->SetBlink(1000);
      if(!surv->IsVisible())
        {
          surv->SetVisible(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(surv);
        }
    }
   else
    {
      if(surv->IsBlinking()) surv->SetBlink(0);
      if(surv->IsVisible())
        {
          surv->SetVisible(false);
          GEN_USERINTERFACE.Elements_SetToRedraw(surv);
        }
    }

  return true;
}

#endif // DIO_CAMERA_MOTIONDETECT_ACTIVE


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_UpdatePreviewOverlays()
* @brief      Updates live/play preview overlay labels to match the design mockup.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_UpdatePreviewOverlays()
{
  bool camok = false;
  #ifdef DIO_CAMERA_ACTIVE
  camok = (camera && camera->IsActive());
  #endif

  XSTRING camlabel;
  XSTRING reslabel;
  if(camok)
    {
      XSTRING camid;
      if(cameraselectedid.IsEmpty())
        {
          camid = NL("01");
        }
       else
        {
          // Keep a short CAM NN label even when the device id is a bare index.
          XDWORD n = 0;
          // Device ids are often 0-based; mockup label is 1-based (CAM 01).
          if(cameraselectedid.UnFormat(NL("%u"), &n)) camid.Format(NL("%02u"), n + 1);
           else                                       camid = cameraselectedid.Get();
        }
      XSTRING timestr = NL("--:--:--");
      XDATETIME* dt = GEN_XFACTORY.CreateDateTime();
      if(dt)
        {
          dt->Read();
          timestr.Format(NL("%02d:%02d:%02d"), dt->GetHours(), dt->GetMinutes(), dt->GetSeconds());
          GEN_XFACTORY.DeleteDateTime(dt);
        }
      camlabel.Format(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAM), camid.Get(), timestr.Get());
      Camera_FormatResolutionLabel(camerawidth ? camerawidth : Camera_GetCaptureWidth(),
                                   cameraheight ? cameraheight : Camera_GetCaptureHeight(),
                                   reslabel);
    }
   else
    {
      camlabel = TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAM_2);
      reslabel = NL("-- x --");
    }
  UI_SetText(NL("live_ov_cam"), camlabel.Get());
  UI_SetText(NL("live_ov_res"), reslabel.Get());

  XSTRING whenlabel = NL("-- - --/--/---- - --:--:--");
  UI_CAMERAMONITOR_RECMETA* selmeta = Videos_GetMeta(videoselected);
  if(selmeta && !selmeta->when.IsEmpty()) whenlabel = selmeta->when;
  UI_SetText(NL("play_ov_when"), whenlabel.Get());

  XSTRING playres = NL("-- x --");
  if(preview_playback && preview_playback->IsOpen())
    {
      XDWORD pw = 0;
      XDWORD ph = 0;
      GRPBITMAP* fb = preview_playback->GetFrameBitmap();
      if(fb)
        {
          pw = (XDWORD)fb->GetWidth();
          ph = (XDWORD)fb->GetHeight();
        }
      if(pw && ph) Camera_FormatResolutionLabel(pw, ph, playres);
    }
  UI_SetText(NL("play_ov_tag"), playres.Get());

  // Keep carriers invisible to the UI pass; UI_DrawPreviewOverlays paints them on the video.
  XCHAR* ov_names[] = { NL("live_ov_cam"), NL("live_ov_res"), NL("play_ov_when"), NL("play_ov_tag") };
  for(XDWORD i=0; i<(XDWORD)(sizeof(ov_names)/sizeof(ov_names[0])); i++)
    {
      UI_ELEMENT* el = GEN_USERINTERFACE.Element_Get(ov_names[i], UI_ELEMENT_TYPE_TEXT);
      if(!el) continue;
      el->SetVisible(false);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_DrawPreviewOverlays()
* @brief      Paints preview overlay pills after the video blit (blit would cover UI-drawn labels).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_DrawPreviewOverlays()
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;
  GRPVIEWPORT* viewport = screen->GetViewport(APPLICATION_GUI_CAMERAMONITOR_VIEWPORT_ID);
  if(!viewport) return false;
  GRP2DCANVAS* canvas = viewport->GetCanvas();
  if(!canvas) return false;

  GRP2DCOLOR_RGBA8 fill(0, 0, 0, 180);
  GRP2DCOLOR_RGBA8 ink(236, 240, 245, 255);
  const double inset = 10.0;
  const double pill_h = 22.0;
  const double pad = 12.0;

  bool show_live = false;
  #ifdef DIO_CAMERA_ACTIVE
  show_live = (camera && camera->IsActive());
  #endif
  bool show_play = (preview_playback && preview_playback->IsOpen());

  // Resolve image rect (letterboxed blit). Fallback to preview box if no frame yet.
  double live_x = cam_img_x;
  double live_y = cam_img_y;
  double live_w = cam_img_w;
  double live_h = cam_img_h;
  if((live_w < 8.0 || live_h < 8.0) && preview_camera && preview_camera->GetBoundaryLine())
    {
      live_w = preview_camera->GetBoundaryLine()->width;
      live_h = preview_camera->GetBoundaryLine()->height;
      live_x = preview_camera->GetXPosition();
      live_y = preview_camera->GetYPosition() - live_h;
    }

  double play_x = play_img_x;
  double play_y = play_img_y;
  double play_w = play_img_w;
  double play_h = play_img_h;
  if((play_w < 8.0 || play_h < 8.0) && preview_playback && preview_playback->GetBoundaryLine())
    {
      play_w = preview_playback->GetBoundaryLine()->width;
      play_h = preview_playback->GetBoundaryLine()->height;
      play_x = preview_playback->GetXPosition();
      play_y = preview_playback->GetYPosition() - play_h;
    }

  // Header LEDs (form dots stay black inside panels; these are painted on the UI pass).
  {
    const double led_r = 4.0;

    UI_ELEMENT_TEXT* badge = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_badge"), UI_ELEMENT_TYPE_TEXT);
    if(badge && badge->IsVisible())
      {
        bool camok = false;
        #ifdef DIO_CAMERA_ACTIVE
        camok = (camera && camera->IsActive());
        #endif
        GRP2DCOLOR_RGBA8 ledcol = camok ? GRP2DCOLOR_RGBA8(77, 206, 149, 255)
                                        : GRP2DCOLOR_RGBA8(196, 64, 64, 255);
        // Optical mid of Latin caption _ 0.28_sizefont above VectorFont baseline (LED centered on glyphs).
        const double sf      = (double)((badge->GetSizeFont() > 0) ? badge->GetSizeFont() : 11);
        const double optical = sf * 0.28;
        double cx = badge->GetXPosition() - 6.0 - led_r;
        double cy = badge->GetYPosition() - optical;
        canvas->SetFillColor(&ledcol);
        canvas->SetLineColor(&ledcol);
        canvas->Circle(cx, cy, led_r, true);
      }

    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    // Orange LED left of surveillance label; follow GEN blink so LED and text vanish together.
    UI_ELEMENT_TEXT* surv = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_surveillance"), UI_ELEMENT_TYPE_TEXT);
    if(surv && surv->IsVisible() && (!surv->IsBlinking() || surv->GetStateBlink()))
      {
        GRP2DCOLOR_RGBA8 ledcol(255, 140, 40, 255);
        const double sf      = (double)((surv->GetSizeFont() > 0) ? surv->GetSizeFont() : 11);
        const double optical = sf * 0.28;
        double cx = surv->GetXPosition() - 6.0 - led_r;
        double cy = surv->GetYPosition() - optical;
        canvas->SetFillColor(&ledcol);
        canvas->SetLineColor(&ledcol);
        canvas->Circle(cx, cy, led_r, true);
      }
    #endif
  }

  // Meta pills on the video image only.
  struct METAPILL
  {
    XCHAR* name;
    double ix;
    double iy;
    double iw;
    double ih;
    bool   show;
    bool   bottom_right;
  };

  // H4/M3: play pills are alpha-composited on the letterbox. Only repaint them when
  // Draw_Video blitted a clean plate this frame (otherwise they stack). Live pills sit on
  // Camera_UpdatePreview's blit, which refreshes the pixels every tick while the cam is up.
  const bool play_plate_fresh = (preview_playback && preview_playback->DrewThisFrame());

  METAPILL pills[4] =
    {
      { NL("live_ov_cam") , live_x, live_y, live_w, live_h, show_live, false },
      { NL("live_ov_res") , live_x, live_y, live_w, live_h, show_live, true  },
      { NL("play_ov_when"), play_x, play_y, play_w, play_h, show_play && play_plate_fresh, false },
      { NL("play_ov_tag") , play_x, play_y, play_w, play_h, show_play && play_plate_fresh, true  },
    };

  for(XDWORD i=0; i<4; i++)
    {
      if(!pills[i].show || pills[i].iw < 8.0 || pills[i].ih < 8.0) continue;
      UI_ELEMENT_TEXT* txt = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(pills[i].name, UI_ELEMENT_TYPE_TEXT);
      if(!txt || !txt->GetText() || txt->GetText()->IsEmpty()) continue;

      XDWORD sf = txt->GetSizeFont();
      if(sf < 1) sf = 10;
      canvas->VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);
      if(canvas->Vectorfont_GetConfig())
        {
          canvas->Vectorfont_GetConfig()->SetColor(&ink);
          canvas->Vectorfont_GetConfig()->SetSize(sf);
        }
      double tw = canvas->VectorFont_GetWidth(txt->GetText()->Get());
      double bw = tw + pad * 2.0;
      if(bw < 72.0) bw = 72.0;

      double bx = pills[i].bottom_right ? (pills[i].ix + pills[i].iw - inset - bw) : (pills[i].ix + inset);
      double by = pills[i].bottom_right ? (pills[i].iy + pills[i].ih - inset)
                                         : (pills[i].iy + inset + pill_h);

      canvas->SetFillColor(&fill);
      canvas->SetLineColor(&fill);
      canvas->RoundRect(bx, by, bx + bw, by - pill_h, pill_h * 0.5, true);

      // Baseline optically centered in the alpha pill (Print y = baseline; glyphs sit above).
      double text_y = by - (pill_h * 0.5) + ((double)sf * 0.28);
      canvas->VectorFont_Print(bx + pad, text_y, txt->GetText()->Get());
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_UpdateStatus()
* @brief      Refreshes header/footer/live meta labels.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_UpdateStatus()
{
  bool camok = false;
  #ifdef DIO_CAMERA_ACTIVE
  camok = (camera && camera->IsActive());
  #endif

  // Camera status in header (outside image): green LED+text connected / red disconnected.
  XCHAR*  camstatus = camok ? TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_CONECTADA) : TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_DESCONECTADA);
  XCHAR*  camcolor  = camok ? NL("77,206,149,255")   : NL("196,64,64,255");

  UI_SetText(NL("live_badge"), camstatus);

  // M1: badge colour only when connection state flips (UI_SetText already dirties on text change).
  static int last_badge_camok = -1;
  if((int)camok != last_badge_camok)
    {
      last_badge_camok = (int)camok;
      UI_ELEMENT_TEXT* badgetxt = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_badge"), UI_ELEMENT_TYPE_TEXT);
      if(badgetxt && badgetxt->GetColor())
        {
          badgetxt->GetColor()->SetFromString(camcolor);
          badgetxt->SetColorSet(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(badgetxt);
        }
    }

  XSTRING res;
  if(camok)
    {
      const XDWORD rw = camerawidth  ? camerawidth  : Camera_GetCaptureWidth();
      const XDWORD rh = cameraheight ? cameraheight : Camera_GetCaptureHeight();
      Camera_FormatResolutionLabel(rw, rh, res);
    }
   else
    {
      res = NL("-- x --");
    }
  UI_SetText(NL("live_res"), res.Get());
  Camera_UpdateCaptureChrome();
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  UI_UpdateSurveillanceChrome();
  #endif

  XCHAR* playlabel = TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_STOP);
  if(preview_playback)
    {
      switch(preview_playback->GetState())
        {
          case UI_ELEMENT_VIDEO_STATE_PLAY  : playlabel = TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_PLAY);  break;
          case UI_ELEMENT_VIDEO_STATE_PAUSE : playlabel = TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_PAUSA); break;
                                  default  : playlabel = TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_STOP);  break;
        }
    }
  UI_SetText(NL("play_status"), playlabel);

  // Enlarge mode: only chrome + image + return _ do not revive list/transport chrome.
  if(enlarge_mode != UI_CAMERAMONITOR_ENLARGE_NONE) return true;

  UI_AlignHeaderStatuses();
  UI_UpdatePreviewOverlays();
  // Re-apply list row stack each frame before UI::Update lays out (XML ypos would otherwise win).
  UI_UpdateRecordingsRows();
  UI_UpdateTransportChrome();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_UpdateTransportChrome()
* @brief      Boceto transport/Ampliar/Grabar washes: blue preselect; Grabar intense / Detener pale.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_UpdateTransportChrome()
{
  static XCHAR* transport[] = {
    NL("btn_prev"), NL("btn_rewind"), NL("btn_play"), NL("btn_stop"),
    NL("btn_forward"), NL("btn_next"), NL("btn_fullscreen"), NL("btn_enlarge"),
    NL("btn_cam_fps"), NL("btn_cam_rot")
  };

  // M1: only dirty buttons whose hover (or record) visual actually changed.
  static XDWORD last_hover_mask = 0xFFFFFFFFu;
  static int    last_recording  = -1;
  XDWORD        hover_mask      = 0;

  for(XDWORD i=0; i<(XDWORD)(sizeof(transport)/sizeof(transport[0])); i++)
    {
      UI_ELEMENT* btn = GEN_USERINTERFACE.Element_Get(transport[i], UI_ELEMENT_TYPE_BUTTON);
      if(!btn || !btn->IsVisible() || !btn->GetBackgroundColor()) continue;

      bool hover = btn->IsPreSelect();
      if(hover) hover_mask |= (1u << i);

      const bool changed = ((last_hover_mask == 0xFFFFFFFFu) ||
                            (((last_hover_mask >> i) & 1u) != (hover ? 1u : 0u)));

      btn->GetBackgroundColor()->SetFromString(hover ? UI_CAMERAMONITOR_BTN_COLOR_HOVER : UI_CAMERAMONITOR_BTN_COLOR_IDLE);
      btn->GetBackgroundColor()->SetAlpha(255);
      btn->SetBackgroundColorSet(true);
      btn->SetBorderWidth(1.0);
      // Idle: grey contour. Preselect: same as fill so the blue wash stays clean (boceto play).
      btn->SetBorderColorFromString(hover ? UI_CAMERAMONITOR_BTN_COLOR_HOVER : UI_CAMERAMONITOR_BTN_COLOR_BORDER);
      if(changed)
        {
          btn->SetMustReDraw(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(btn, true);
        }
    }

  UI_ELEMENT* btnrec = GEN_USERINTERFACE.Element_Get(NL("btn_record"), UI_ELEMENT_TYPE_BUTTON);
  if(btnrec)
    {
      bool hover = btnrec->IsPreSelect();
      if(hover) hover_mask |= (1u << 31);

      const bool rec_changed = (last_recording < 0) ||
                               (last_recording != (recording ? 1 : 0)) ||
                               (last_hover_mask == 0xFFFFFFFFu) ||
                               (((last_hover_mask >> 31) & 1u) != (hover ? 1u : 0u));

      // One animation, two frames (same pattern as checkbox): idle = record.png, recording = stop.svg.
      if(btnrec->GetComposeElements())
        {
          for(XDWORD i=0; i<btnrec->GetComposeElements()->GetSize(); i++)
            {
              UI_ELEMENT* child = btnrec->GetComposeElements()->Get(i);
              if(!child || !child->GetName()) continue;
              if(child->GetName()->Compare(NL("ic_record"), true)) continue;
              if(child->GetType() != UI_ELEMENT_TYPE_ANIMATION) continue;

              UI_ELEMENT_ANIMATION* anim = (UI_ELEMENT_ANIMATION*)child;
              anim->IndexImage_Set(recording ? 1 : 0);
              child->SetVisible(true);
              if(rec_changed) GEN_USERINTERFACE.Elements_SetToRedraw(child);
            }
        }

      if(btnrec->GetBackgroundColor())
        {
          // Grabar (idle) = intense red; Detener (recording) = pale red; hover keeps the same fill.
          XCHAR* recfill = recording ? UI_CAMERAMONITOR_REC_BTN_COLOR_STOP : UI_CAMERAMONITOR_REC_BTN_COLOR_RECORD;
          btnrec->GetBackgroundColor()->SetFromString(recfill);
          btnrec->GetBackgroundColor()->SetAlpha(255);
          btnrec->SetBackgroundColorSet(true);
          btnrec->SetBorderWidth(1.0);
          btnrec->SetBorderColorFromString(hover ? recfill : UI_CAMERAMONITOR_BTN_COLOR_BORDER);
          if(rec_changed)
            {
              btnrec->SetMustReDraw(true);
              GEN_USERINTERFACE.Elements_SetToRedraw(btnrec, true);
            }
        }

      last_recording = recording ? 1 : 0;
    }

  last_hover_mask = hover_mask;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_UpdateTimeline()
* @brief      Updates playback progress bar and time labels.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_UpdateTimeline()
{
  XSTRING cur;
  XSTRING tot;

  XDWORD frame    = preview_playback ? preview_playback->GetFrame()    : 0;
  XDWORD nframes  = preview_playback ? preview_playback->GetNFrames()  : 0;
  XDWORD fps      = preview_playback ? preview_playback->GetFrameRate() : GRPVIDEOFILE_DEFAULTFRAMERATE;
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;

  FormatTimeMMSS(frame, fps, cur);
  FormatTimeMMSS(nframes ? (nframes - 1) : 0, fps, tot);

  // UI_SetText early-outs when MM:SS strings are unchanged.
  UI_SetText(NL("play_time_cur"), cur.Get());
  UI_SetText(NL("play_time_tot"), tot.Get());

  if(play_progress)
    {
      float level = 0.0f;
      if(nframes > 1) level = (100.0f * (float)frame) / (float)(nframes - 1);

      // M1: progress bar only dirties when the level actually moves.
      static float last_level = -1.0f;
      if(last_level < 0.0f || fabsf(last_level - level) > 0.05f)
        {
          last_level = level;
          play_progress->SetLevel(level);
          GEN_USERINTERFACE.Elements_SetToRedraw(play_progress);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_UpdateRecordingsRows()
* @brief      Fills the recordings table rows from videofiles.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_UpdateRecordingsRows()
{
  XSTRING count;
  count.Format(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_VIDEOS), videofiles.GetSize());
  UI_SetText(NL("recs_count"), count.Get());

  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  const double step   = (double)(UI_CAMERAMONITOR_REC_ROW_HEIGHT + UI_CAMERAMONITOR_REC_ROW_GAP);
  const double pad    = 4.0;
  double       list_h = 230.0;
  if(recslist && recslist->GetBoundaryLine() && recslist->GetBoundaryLine()->height > 1.0)
    list_h = recslist->GetBoundaryLine()->height;

  XDWORD nvideos = videofiles.GetSize();
  if(nvideos > (XDWORD)UI_CAMERAMONITOR_REC_ROWS) nvideos = (XDWORD)UI_CAMERAMONITOR_REC_ROWS;

  for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++)
    {
      UI_ELEMENT* row = rec_rows[c];
      if(!row || !row->GetBoundaryLine()) continue;

      if((XDWORD)c >= nvideos || !videofiles.Get((XDWORD)c))
        {
          // Park unused XML slots inside the viewport. Their authored negative ypos would
          // otherwise inflate ResolveScrollPolicy's content height (32-slot list _ huge empty scroll).
          // M1: dirty only on the visible_hidden transition.
          const bool was_visible = row->IsVisible();
          row->GetBoundaryLine()->width  = 0.0;
          row->GetBoundaryLine()->height = 0.0;
          row->GetBoundaryLine()->y      = pad;
          row->SetSelected(false);
          row->SetVisible(false);
          if(was_visible) GEN_USERINTERFACE.Elements_SetToRedraw(row);
          continue;
        }

      XSTRING* filename = videofiles.Get((XDWORD)c);
      UI_CAMERAMONITOR_RECMETA* meta = Videos_GetMeta((XDWORD)c);

      XSTRING nfecha;  nfecha.Format(NL("rec_%d_fecha"), c);
      XSTRING ndia;    ndia.Format(NL("rec_%d_dia"), c);
      XSTRING nhora;   nhora.Format(NL("rec_%d_hora"), c);
      XSTRING ndur;    ndur.Format(NL("rec_%d_dur"), c);
      XSTRING nsize;   nsize.Format(NL("rec_%d_size"), c);
      XSTRING nname;   nname.Format(NL("rec_%d_name"), c);
      XSTRING nestado; nestado.Format(NL("rec_%d_estado"), c);

      UI_SetText(nfecha.Get(), meta ? meta->fecha.Get() : NL("--/--/----"));
      UI_SetText(ndia.Get(),   meta ? meta->dia.Get()   : NL("--"));
      UI_SetText(nhora.Get(),  meta ? meta->hora.Get()  : NL("--:--:--"));
      UI_SetText(ndur.Get(),   meta ? meta->dur.Get()   : NL("--:--"));
      UI_SetText(nsize.Get(),  meta ? meta->size.Get()  : NL("--"));
      UI_SetText(nname.Get(),  filename->Get());

      bool selected = ((XDWORD)c == videoselected) && (videoselected < videofiles.GetSize());
      UI_SetText(nestado.Get(), selected ? TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_SELECCIONADO) : TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_DISPONIBLE));

      // Authored width 1344; keep clear of list right edge / panel RoundRect AA.
      double row_w = 1344.0;
      if(recslist && recslist->GetBoundaryLine())
        {
          row_w = recslist->GetBoundaryLine()->width - 16.0;
          if(row_w < 1.0) row_w = 1.0;
        }
      const double row_h = (double)UI_CAMERAMONITOR_REC_ROW_HEIGHT;
      // Stack from list top: ypos = list_h - pad - h - index*step (GEN Y from father bottom).
      const double design_y = list_h - pad - row_h - (double)c * step;
      row->GetBoundaryLine()->width  = row_w;
      row->GetBoundaryLine()->height = row_h;
      row->GetBoundaryLine()->y      = design_y;
      row->SetVisible(true);
    }

  // Clamp scroll when the visible set shrinks (limit recomputed at draw; displacement can lag).
  if(recslist)
    {
      UI_PROPERTY_SCROLLEABLE* sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(recslist);
      if(sc)
        {
          const double content_h = (nvideos > 0)
                                 ? (pad + (double)nvideos * step)
                                 : list_h;
          const double limit = (content_h > list_h) ? (list_h - content_h) : 0.0;
          double disp = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);
          // GetDisplacement returns 0 when inactive; read/set stored value via Set when clamping.
          if(limit >= 0.0)
            {
              sc->Scroll_SetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, 0.0);
            }
           else if(disp < limit)
            {
              sc->Scroll_SetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, limit);
            }
           else if(disp > 0.0)
            {
              sc->Scroll_SetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL, 0.0);
            }
        }
    }

  UI_ApplyRecordingsSelectionChrome();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ApplyRecordingsSelectionChrome()
* @brief      Latches UI_System-style selected/preselect state on recording rows + label colors.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ApplyRecordingsSelectionChrome()
{
  XDWORD nvideos = videofiles.GetSize();
  if(nvideos > (XDWORD)UI_CAMERAMONITOR_REC_ROWS) nvideos = (XDWORD)UI_CAMERAMONITOR_REC_ROWS;

  // M1: only dirty text cells when select/hover state for that row actually flips.
  static int last_selected  = -2;
  static int last_preselect = -2;
  const bool sel_changed = (last_selected != (int)videoselected) || (last_preselect != recs_preselect);
  last_selected  = (int)videoselected;
  last_preselect = recs_preselect;

  for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++)
    {
      UI_ELEMENT* row = rec_rows[c];
      if(!row) continue;

      bool inlist   = ((XDWORD)c < nvideos);
      bool selected = inlist && ((XDWORD)c == videoselected) && (videoselected < videofiles.GetSize());
      bool hovered  = inlist && (c == recs_preselect) && !selected;

      // Latch like UI_System nav-hit: TimeSelected(0) keeps :selected from auto-clearing (~100ms).
      UI_PROPERTY_SELECTABLE* selectable = dynamic_cast<UI_PROPERTY_SELECTABLE*>(row);
      if(selectable)
        {
          selectable->SetTimeSelected(selected ? 0 : UI_PROPERTY_SELECTABLE_DEFAULT_TIMESELECTED);
          if(selected && selectable->GetXTimerSelected()) selectable->GetXTimerSelected()->Reset();
        }
      row->SetSelected(selected);
      row->SetPreSelect(hovered);

      // Plates are painted list-relative in UI_PaintRecordingsRowBackgrounds. Keep GEN Option
      // fill/chrome off _ DrawFramedPanelBackground RoundRect and ACTIVE/PRESELECT rings on the
      // button AABB eat panel_recs edges (picos) and bake damage into FormBackdrop on console expand.
      if(row->GetBackgroundColor())
        {
          row->GetBackgroundColor()->SetFromString(UI_CAMERAMONITOR_REC_COLOR_IDLE);
          row->GetBackgroundColor()->SetAlpha(0);
          row->SetBackgroundColorSet(false);
        }
      row->SetRoundRect(0);
      UI_ELEMENT_OPTION* opt = dynamic_cast<UI_ELEMENT_OPTION*>(row);
      if(opt) opt->SetVisibleLimitType(UI_ELEMENT_OPTION_VISIBLE_LIMIT_NONE);

      if(!sel_changed) continue;

      // Text cells: ink only (no opaque text backdrop) _ wash shows through like UI_System nav-label.
      static XCHAR* cols[] = { NL("fecha"), NL("dia"), NL("hora"), NL("dur"), NL("size"), NL("name"), NL("estado") };
      for(XDWORD i=0; i<(XDWORD)(sizeof(cols)/sizeof(cols[0])); i++)
        {
          XSTRING ncell; ncell.Format(NL("rec_%d_%s"), c, cols[i]);
          UI_ELEMENT_TEXT* cell = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(ncell.Get(), UI_ELEMENT_TYPE_TEXT);
          if(!cell || !cell->GetColor()) continue;
          bool is_estado = (i == 6);
          if(selected)      cell->GetColor()->SetFromString(UI_CAMERAMONITOR_REC_COLOR_LABEL_SEL);
          else if(is_estado) cell->GetColor()->SetFromString(UI_CAMERAMONITOR_REC_COLOR_LABEL_IDLE);
          else               cell->GetColor()->SetFromString(NL("236,240,245"));
          cell->GetColor()->SetAlpha(255);
          cell->SetColorSet(true);
          cell->SetBackgroundColorSet(false);
          GEN_USERINTERFACE.Elements_SetToRedraw(cell);
        }

      // Do not force Option redraw _ avoid GEN RoundRect plates; text cells carry the dirty flag.
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_PaintRecordingsRowBackgrounds(GRP2DCANVAS* canvas)
* @brief      Paints list row plates (select/idle) under text _ backup when Option draw skips fill.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_PaintRecordingsRowBackgrounds(GRP2DCANVAS* canvas)
{
  if(!canvas) return false;

  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  if(!recslist || !recslist->GetBoundaryLine()) return false;

  // Same list-relative geometry as UI_RecsHitTest (row boundary Y is double-offset / unusable).
  const double step   = (double)(UI_CAMERAMONITOR_REC_ROW_HEIGHT + UI_CAMERAMONITOR_REC_ROW_GAP);
  const double pad    = 4.0;
  const double list_h = recslist->GetBoundaryLine()->height;
  const double list_w = recslist->GetBoundaryLine()->width;
  const double list_x = recslist->GetXPosition();
  const double list_y = recslist->GetYPosition();
  const double list_top = list_y - list_h;

  double scroll_x = 0.0;
  double scroll_y = 0.0;
  UI_PROPERTY_SCROLLEABLE* sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(recslist);
  if(sc)
    {
      scroll_x = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL);
      scroll_y = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);
    }

  XDWORD nvideos = videofiles.GetSize();
  if(nvideos > (XDWORD)UI_CAMERAMONITOR_REC_ROWS) nvideos = (XDWORD)UI_CAMERAMONITOR_REC_ROWS;

  // Clip to list viewport (GEN/AGG: left, bottom, right, top). Inset 1px so AA cannot nick
  // panel_recs' right border / rounded corner tips.
  XRECT clip_saved;
  canvas->GetClipBox(clip_saved);
  canvas->SetClipBox(list_x + 1.0, list_y - 1.0, list_x + list_w - 1.0, list_top + 1.0);

  GRP2DCOLOR_RGBA8 fill_idle(32, 38, 48, 255);      // color_panel _ wipe under glyphs every frame
  GRP2DCOLOR_RGBA8 fill_hover(40, 52, 72, 255);     // UI_System :hover wash (opaque for list)
  GRP2DCOLOR_RGBA8 fill_sel(33, 58, 105, 255);       // UI_System --nav-band
  GRP2DCOLOR_RGBA8 accent(56, 139, 253, 255);        // UI_System --nav-accent left bar
  GRP2DCOLOR_RGBA8 line_none(0, 0, 0, 0);

  for(int c=0; c<(int)nvideos; c++)
    {
      UI_ELEMENT* row = rec_rows[c];
      if(!row || !row->IsVisible()) continue;

      bool selected = ((XDWORD)c == videoselected);
      bool hovered  = (c == recs_preselect) && !selected;

      double h = (double)UI_CAMERAMONITOR_REC_ROW_HEIGHT;
      double x = 0.0;
      double y = 0.0;
      double w = 0.0;
      double top = 0.0;
      if(!UI_RecsRowPlateRect(row, c, list_x, list_top, list_h, list_w, scroll_x, scroll_y, pad, step, x, y, top, w, h))
        continue;
      if(!UI_RecsRowIntersectsList(top, y, list_top, list_y))
        continue;

      // Always fill: text is force-redrawn after this pass; skipping idle left old glyphs under new ink.
      GRP2DCOLOR_RGBA8* fill = &fill_idle;
      if(selected)      fill = &fill_sel;
      else if(hovered)  fill = &fill_hover;

      canvas->SetFillColor(fill);
      canvas->SetLineColor(&line_none);
      canvas->SetLineWidth(0.0f);
      // Sharp rect _ RoundRect AA on the plate right edge was leaving picos on panel_recs.
      canvas->Rectangle(x, y, x + w, top, true);

      // 4px left accent bar like form.nav-row:selected .nav-accent-mark
      if(selected)
        {
          canvas->SetFillColor(&accent);
          canvas->Rectangle(x, y, x + UI_CAMERAMONITOR_REC_ACCENT_WIDTH, top, true);
        }
    }

  canvas->SetClipBox(clip_saved);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_SetElementAABB(UI_ELEMENT* el, double abs_x, double abs_y, double width, double height)
* @brief      Sets absolute EdgeBottom AABB (+ local coords when parented).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_SetElementAABB(UI_ELEMENT* el, double abs_x, double abs_y, double width, double height)
{
  if(!el || !el->GetBoundaryLine() || width < 1.0 || height < 1.0) return false;

  double local_x = abs_x;
  double local_y = abs_y;
  UI_ELEMENT* host = el->GetFather();
  if(host)
    {
      local_x = abs_x - host->GetXPosition();
      local_y = host->GetYPosition() - abs_y;
    }

  UI_BOUNDARYLINE* bl = el->GetBoundaryLine();
  bl->x      = local_x;
  bl->y      = local_y;
  bl->width  = width;
  bl->height = height;
  el->SetIntrinsicWidth(width);
  el->SetIntrinsicHeight(height);
  el->SetXPosition(abs_x);
  el->SetYPosition(abs_y);

  UI_ELEMENT_FORM* form = dynamic_cast<UI_ELEMENT_FORM*>(el);
  if(form && form->GetVisibleRect())
    {
      form->GetVisibleRect()->x      = abs_x;
      form->GetVisibleRect()->y      = abs_y;
      form->GetVisibleRect()->width  = width;
      form->GetVisibleRect()->height = height;
    }

  GEN_USERINTERFACE.Elements_SetToRedraw(el, true);
  if(host) GEN_USERINTERFACE.Elements_SetToRedraw(host, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGEMODE mode)
* @brief      Enters/leaves maximized capture or playback view (below custom chrome).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGEMODE mode)
{
  if(mode == enlarge_mode) return true;

  if(mode != UI_CAMERAMONITOR_ENLARGE_NONE && console_expanded)
    {
      UI_ConsoleSetExpanded(false);
    }

  // Close capture combos before hiding their host panel.
  if(combo_cameras && combo_cameras->IsMenuVisible()) combo_cameras->CloseMenu();
  if(combo_cam_res && combo_cam_res->IsMenuVisible()) combo_cam_res->CloseMenu();

  enlarge_mode = mode;
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE) return UI_RestoreNormalLayout();
  return UI_ApplyEnlargeLayout();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_EnlargeExitHitTest(int screen_x, int screen_y)
* @brief      True when the point lies on the enlarge-mode return button.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_EnlargeExitHitTest(int screen_x, int screen_y)
{
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE) return false;
  if(!btn_view_exit || !btn_view_exit->IsVisible() || !btn_view_exit->GetBoundaryLine()) return false;

  const double x = btn_view_exit->GetXPosition();
  const double y = btn_view_exit->GetYPosition();
  const double w = btn_view_exit->GetBoundaryLine()->width;
  const double h = btn_view_exit->GetBoundaryLine()->height;
  const double top = y - h;

  if((double)screen_x < x || (double)screen_x >= (x + w)) return false;
  if((double)screen_y < top || (double)screen_y >= y) return false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_ApplyEnlargeLayout()
* @brief      Maximizes capture or playback preview under chrome; shows return button.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_ApplyEnlargeLayout()
{
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE) return false;

  UI_ELEMENT* livepanel = GEN_USERINTERFACE.Element_Get(NL("panel_live"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* playpanel = GEN_USERINTERFACE.Element_Get(NL("panel_play"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* recspanel = GEN_USERINTERFACE.Element_Get(NL("panel_recs"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* footer    = GEN_USERINTERFACE.Element_Get(NL("footer_bar"), UI_ELEMENT_TYPE_FORM);

  // Full band under custom chrome _ layout bottom. Return button floats on top of the image.
  const double content_x = 0.0;
  const double content_w = (double)UI_CAMERAMONITOR_LAYOUT_WIDTH;
  const double content_top = (double)UI_CAMERAMONITOR_CONTENT_TOP;
  const double content_y = (double)UI_CAMERAMONITOR_LAYOUT_HEIGHT; // EdgeBottom
  const double content_h = content_y - content_top;

  auto hide_el = [](XCHAR* name) -> void
    {
      UI_ELEMENT* el = GEN_USERINTERFACE.Element_Get(name, UI_ELEMENT_TYPE_UNKNOWN);
      if(el) el->SetVisible(false);
    };

  // Hide every non-preview surface (recs block was covering the lower half of playback).
  if(recspanel) recspanel->SetVisible(false);
  if(footer) footer->SetVisible(false);
  if(log_console) log_console->SetVisible(false);
  hide_el(NL("combo_videos"));
  hide_el(NL("recs_list"));
  hide_el(NL("recs_title"));
  hide_el(NL("recs_count"));
  hide_el(NL("col_h_fecha"));
  hide_el(NL("col_h_dia"));
  hide_el(NL("col_h_hora"));
  hide_el(NL("col_h_dur"));
  hide_el(NL("col_h_size"));
  hide_el(NL("col_h_name"));
  hide_el(NL("col_h_estado"));

  XCHAR* live_chrome[] = {
      NL("live_title"), NL("live_badge"),
      #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
      NL("live_surveillance"),
      #endif
      NL("live_hdr"),
      NL("live_ov_cam"), NL("live_ov_res"), NL("live_meta"), NL("live_res"),
      NL("combo_cameras"), NL("combo_cam_res"),
      NL("btn_cam_fps"), NL("btn_cam_rot"),
      NL("btn_record"), NL("btn_stoprec"), NL("btn_enlarge")
    };
  XCHAR* play_chrome[] = {
      NL("play_title"), NL("play_status"), NL("play_hdr"),
      NL("play_ov_when"), NL("play_ov_tag"),
      NL("play_time_cur"), NL("play_progress"), NL("play_time_tot"),
      NL("btn_prev"), NL("btn_rewind"), NL("btn_play"), NL("btn_pause"), NL("btn_stop"),
      NL("btn_forward"), NL("btn_next"), NL("btn_fullscreen")
    };
  for(XDWORD c=0; c<(XDWORD)(sizeof(live_chrome)/sizeof(live_chrome[0])); c++) hide_el(live_chrome[c]);
  for(XDWORD c=0; c<(XDWORD)(sizeof(play_chrome)/sizeof(play_chrome[0])); c++) hide_el(play_chrome[c]);
  for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++)
    {
      if(rec_rows[c]) rec_rows[c]->SetVisible(false);
    }

  auto flatten_host = [](UI_ELEMENT* panel) -> void
    {
      if(!panel) return;
      panel->SetBorderWidth(0.0);
      panel->SetRoundRect(0);
      if(panel->GetBackgroundColor())
        {
          // Same as layout background _ no framed _card_ around the image.
          panel->GetBackgroundColor()->SetFromString(NL("21,26,33"));
          panel->GetBackgroundColor()->SetAlpha(255);
          panel->SetBackgroundColorSet(true);
        }
    };

  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_CAPTURE)
    {
      // Playback side must not leave a ghost plate over the live enlarge surface.
      if(playpanel)
        {
          playpanel->SetVisible(false);
          if(playpanel->GetBoundaryLine())
            {
              playpanel->GetBoundaryLine()->width  = 0.0;
              playpanel->GetBoundaryLine()->height = 0.0;
            }
        }
      if(preview_playback) preview_playback->SetVisible(false);

      cam_slot_x = content_x;
      cam_slot_w = content_w;
      cam_slot_h = content_h;
      cam_slot_y = content_y;

      if(livepanel)
        {
          flatten_host(livepanel);
          livepanel->SetVisible(true);
          UI_SetElementAABB(livepanel, content_x, content_y, content_w, content_h);
          GEN_USERINTERFACE.Element_PutToLastPositionLayout(NL("panel_live"), UI_ELEMENT_TYPE_FORM);
        }
      if(preview_camera)
        {
          preview_camera->SetVisible(true);
          if(preview_camera->GetBackgroundColor())
            {
              preview_camera->GetBackgroundColor()->SetFromString(NL("21,26,33"));
              preview_camera->GetBackgroundColor()->SetAlpha(255);
              preview_camera->SetBackgroundColorSet(true);
            }
          // Full-slot plate; BlitScaled cover-fills it (no side letterbox).
          Preview_RestoreSlot(preview_camera, cam_slot_x, cam_slot_y, cam_slot_w, cam_slot_h);
        }
    }
   else if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_PLAYBACK)
    {
      // panel_live at authored AABB paints a dark block over the left of the enlarge surface.
      if(livepanel)
        {
          livepanel->SetVisible(false);
          if(livepanel->GetBoundaryLine())
            {
              livepanel->GetBoundaryLine()->width  = 0.0;
              livepanel->GetBoundaryLine()->height = 0.0;
            }
        }
      if(preview_camera) preview_camera->SetVisible(false);

      play_slot_x = content_x;
      play_slot_w = content_w;
      play_slot_h = content_h;
      play_slot_y = content_y;

      if(playpanel)
        {
          flatten_host(playpanel);
          playpanel->SetVisible(true);
          UI_SetElementAABB(playpanel, content_x, content_y, content_w, content_h);
          GEN_USERINTERFACE.Element_PutToLastPositionLayout(NL("panel_play"), UI_ELEMENT_TYPE_FORM);
        }
      if(preview_playback)
        {
          preview_playback->SetVisible(true);
          preview_playback->SetFitMode(UI_ELEMENT_VIDEO_FIT_COVER);
          // Hidden clips cover overflow; authored "visible" can leave a 1px fringe under the frame.
          UI_PROPERTY_SCROLLEABLE* play_sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(preview_playback);
          if(play_sc) play_sc->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_HIDDEN);
          if(preview_playback->GetBackgroundColor())
            {
              preview_playback->GetBackgroundColor()->SetFromString(NL("21,26,33"));
              preview_playback->GetBackgroundColor()->SetAlpha(255);
              preview_playback->SetBackgroundColorSet(true);
            }
          Preview_RestoreSlot(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h);
          GEN_USERINTERFACE.Element_PutToLastPositionLayout(NL("play_preview"), UI_ELEMENT_TYPE_VIDEO);
        }
    }

  if(btn_view_exit)
    {
      // Top-right overlay; square face, icon geometrically centered (no optical nudge that clips).
      const double exit_w = 40.0;
      const double exit_h = 40.0;
      const double exit_x = (double)UI_CAMERAMONITOR_LAYOUT_WIDTH - 16.0 - exit_w;
      const double exit_y = (double)UI_CAMERAMONITOR_CONTENT_TOP + 16.0 + exit_h; // EdgeBottom
      btn_view_exit->SetBorderWidth(1.0);
      btn_view_exit->SetRoundRect(4);
      UI_SetElementAABB(btn_view_exit, exit_x, exit_y, exit_w, exit_h);
      UI_ELEMENT* ic = GEN_USERINTERFACE.Element_Get(NL("ic_view_exit"), UI_ELEMENT_TYPE_ANIMATION);
      if(ic) ic->SetVisible(false); // DrawFrame blits return_back.png centered on the face.
      btn_view_exit->SetVisible(true);
      GEN_USERINTERFACE.Element_PutToLastPositionLayout(NL("btn_view_exit"), UI_ELEMENT_TYPE_BUTTON);
      GEN_USERINTERFACE.Elements_SetToRedraw(btn_view_exit, true);
    }

  if(livepanel) GEN_USERINTERFACE.Elements_SetToRedraw(livepanel, true);
  if(playpanel) GEN_USERINTERFACE.Elements_SetToRedraw(playpanel, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UI_RestoreNormalLayout()
* @brief      Restores the dual-panel Camera Monitor layout after enlarge mode.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UI_RestoreNormalLayout()
{
  UI_ELEMENT* livepanel = GEN_USERINTERFACE.Element_Get(NL("panel_live"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* playpanel = GEN_USERINTERFACE.Element_Get(NL("panel_play"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* recspanel = GEN_USERINTERFACE.Element_Get(NL("panel_recs"), UI_ELEMENT_TYPE_FORM);
  UI_ELEMENT* footer    = GEN_USERINTERFACE.Element_Get(NL("footer_bar"), UI_ELEMENT_TYPE_FORM);

  auto restore_host = [](UI_ELEMENT* panel, double border, XDWORD round) -> void
    {
      if(!panel) return;
      panel->SetBorderWidth(border);
      panel->SetRoundRect(round);
      if(panel->GetBackgroundColor())
        {
          panel->GetBackgroundColor()->SetFromString(NL("color_panel"));
          panel->GetBackgroundColor()->SetAlpha(255);
          panel->SetBackgroundColorSet(true);
        }
    };

  if(livepanel && panel_live_w > 0.0)
    {
      restore_host(livepanel, panel_live_border, panel_live_round);
      UI_SetElementAABB(livepanel, panel_live_x, panel_live_y, panel_live_w, panel_live_h);
      livepanel->SetVisible(true);
    }
  if(playpanel && panel_play_w > 0.0)
    {
      restore_host(playpanel, panel_play_border, panel_play_round);
      UI_SetElementAABB(playpanel, panel_play_x, panel_play_y, panel_play_w, panel_play_h);
      playpanel->SetVisible(true);
    }
  if(recspanel) recspanel->SetVisible(true);
  if(footer) footer->SetVisible(true);

  if(preview_playback)
    {
      preview_playback->SetFitMode(UI_ELEMENT_VIDEO_FIT_CONTAIN);
      // Restore authored overflow=visible (enlarge forces hidden to kill the bottom fringe).
      UI_PROPERTY_SCROLLEABLE* play_sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(preview_playback);
      if(play_sc) play_sc->Scroll_SetOverflow(UI_PROPERTY_SCROLLEABLE_TYPE_ALL, UI_OVERFLOW_VISIBLE);
      if(preview_playback->GetBackgroundColor())
        {
          preview_playback->GetBackgroundColor()->SetFromString(NL("color_preview"));
          preview_playback->GetBackgroundColor()->SetAlpha(255);
          preview_playback->SetBackgroundColorSet(true);
        }
    }

  XCHAR* show_again[] = {
      NL("live_title"), NL("live_badge"), NL("live_hdr"),
      NL("combo_cameras"), NL("combo_cam_res"),
      NL("btn_cam_fps"), NL("btn_cam_rot"),
      NL("btn_record"), NL("btn_enlarge"),
      NL("play_title"), NL("play_status"), NL("play_hdr"),
      NL("play_time_cur"), NL("play_progress"), NL("play_time_tot"),
      NL("btn_prev"), NL("btn_rewind"), NL("btn_play"), NL("btn_stop"),
      NL("btn_forward"), NL("btn_next"), NL("btn_fullscreen"),
      NL("recs_title"), NL("recs_count"), NL("recs_list"),
      NL("col_h_fecha"), NL("col_h_dia"), NL("col_h_hora"), NL("col_h_dur"),
      NL("col_h_size"), NL("col_h_name"), NL("col_h_estado")
    };
  for(XDWORD c=0; c<(XDWORD)(sizeof(show_again)/sizeof(show_again[0])); c++)
    {
      UI_ELEMENT* el = GEN_USERINTERFACE.Element_Get(show_again[c], UI_ELEMENT_TYPE_UNKNOWN);
      if(el) el->SetVisible(true);
    }
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  UI_UpdateSurveillanceChrome();
  #endif

  cam_slot_x = cam_slot_normal_x; cam_slot_y = cam_slot_normal_y;
  cam_slot_w = cam_slot_normal_w; cam_slot_h = cam_slot_normal_h;
  play_slot_x = play_slot_normal_x; play_slot_y = play_slot_normal_y;
  play_slot_w = play_slot_normal_w; play_slot_h = play_slot_normal_h;

  if(preview_camera && cam_slot_w > 0.0)
    {
      preview_camera->SetVisible(true);
      Preview_RestoreSlot(preview_camera, cam_slot_x, cam_slot_y, cam_slot_w, cam_slot_h);
    }
  if(preview_playback && play_slot_w > 0.0)
    {
      preview_playback->SetVisible(true);
      Preview_RestoreSlot(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h);
    }

  if(btn_view_exit) btn_view_exit->SetVisible(false);

  // App message console: force visible + re-apply collapsed geometry / draw order.
  // Enlarge hid it; PutToLast(btn_view_exit) can leave it under a stale rebuild plate.
  if(log_console)
    {
      log_console->SetVisible(true);
      if(console_foot_y <= 0.0) console_foot_y = log_console->GetYPosition();
      UI_ConsoleApplyGeometry();
      GEN_USERINTERFACE.Element_PutToLastPositionLayout(NL("footer_bar"), UI_ELEMENT_TYPE_FORM);
      GEN_USERINTERFACE.Element_PutToLastPositionLayout(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
      log_console->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
      console_gap_cleanup_frames = 8;
    }

  UI_AlignHeaderStatuses();
  UI_UpdateTransportChrome();
  Camera_UpdateCaptureChrome();
  UI_UpdatePreviewOverlays();
  UI_UpdateStatus();
  if(livepanel) GEN_USERINTERFACE.Elements_SetToRedraw(livepanel, true);
  if(playpanel) GEN_USERINTERFACE.Elements_SetToRedraw(playpanel, true);
  if(recspanel) GEN_USERINTERFACE.Elements_SetToRedraw(recspanel, true);
  if(footer) GEN_USERINTERFACE.Elements_SetToRedraw(footer, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Preview_CaptureSlots()
* @brief      Remembers authored preview AABBs as max fit slots (EdgeBottom y).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Preview_CaptureSlots()
{
  bool ok = false;
  if(preview_camera && preview_camera->GetBoundaryLine())
    {
      cam_slot_x = preview_camera->GetXPosition();
      cam_slot_y = preview_camera->GetYPosition();
      cam_slot_w = preview_camera->GetBoundaryLine()->width;
      cam_slot_h = preview_camera->GetBoundaryLine()->height;
      ok = true;
    }
  if(preview_playback && preview_playback->GetBoundaryLine())
    {
      play_slot_x = preview_playback->GetXPosition();
      play_slot_y = preview_playback->GetYPosition();
      play_slot_w = preview_playback->GetBoundaryLine()->width;
      play_slot_h = preview_playback->GetBoundaryLine()->height;
      ok = true;
    }
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Preview_FitElementToSource(...)
* @brief      Shrinks/centers the preview element to the contain-fit of src inside the slot.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Preview_FitElementToSource(UI_ELEMENT* el, double slot_x, double slot_y, double slot_w, double slot_h, int src_w, int src_h)
{
  if(!el || !el->GetBoundaryLine()) return false;
  if(src_w < 1 || src_h < 1 || slot_w < 1.0 || slot_h < 1.0) return false;

  float sx = (float)slot_w / (float)src_w;
  float sy = (float)slot_h / (float)src_h;
  float s  = (sx < sy) ? sx : sy;
  int   dw = (int)((float)src_w * s + 0.5f);
  int   dh = (int)((float)src_h * s + 0.5f);
  if(dw < 1) dw = 1;
  if(dh < 1) dh = 1;
  if(dw > (int)slot_w) dw = (int)slot_w;
  if(dh > (int)slot_h) dh = (int)slot_h;

  // Integer positions: fractional EdgeTop + (int)clip/PutBitmap truncation leaves a 1px
  // color_preview hairline under the playback frame.
  double abs_x = floor(slot_x + (slot_w - (double)dw) * 0.5 + 0.5);
  double abs_y = floor(slot_y - (slot_h - (double)dh) * 0.5 + 0.5);

  UI_BOUNDARYLINE* bl = el->GetBoundaryLine();
  const bool same = (fabs(bl->width - (double)dw) < 0.5) && (fabs(bl->height - (double)dh) < 0.5) &&
                    (fabs(el->GetXPosition() - abs_x) < 0.5) && (fabs(el->GetYPosition() - abs_y) < 0.5);
  if(same) return true;

  double local_x = abs_x;
  double local_y = abs_y;
  UI_ELEMENT* host = el->GetFather();
  if(host)
    {
      local_x = abs_x - host->GetXPosition();
      local_y = host->GetYPosition() - abs_y;
    }

  bl->x      = local_x;
  bl->y      = local_y;
  bl->width  = (double)dw;
  bl->height = (double)dh;
  el->SetIntrinsicWidth((double)dw);
  el->SetIntrinsicHeight((double)dh);
  el->SetXPosition(abs_x);
  el->SetYPosition(abs_y);

  UI_ELEMENT_FORM* form = dynamic_cast<UI_ELEMENT_FORM*>(el);
  if(form && form->GetVisibleRect())
    {
      form->GetVisibleRect()->x      = abs_x;
      form->GetVisibleRect()->y      = abs_y;
      form->GetVisibleRect()->width  = (double)dw;
      form->GetVisibleRect()->height = (double)dh;
    }

  if(host) GEN_USERINTERFACE.Elements_SetToRedraw(host, true);
  GEN_USERINTERFACE.Elements_SetToRedraw(el, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Preview_RestoreSlot(...)
* @brief      Restores a preview element to its authored max slot AABB.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Preview_RestoreSlot(UI_ELEMENT* el, double slot_x, double slot_y, double slot_w, double slot_h)
{
  if(!el || !el->GetBoundaryLine() || slot_w < 1.0 || slot_h < 1.0) return false;

  double local_x = slot_x;
  double local_y = slot_y;
  UI_ELEMENT* host = el->GetFather();
  if(host)
    {
      local_x = slot_x - host->GetXPosition();
      local_y = host->GetYPosition() - slot_y;
    }

  UI_BOUNDARYLINE* bl = el->GetBoundaryLine();
  bl->x      = local_x;
  bl->y      = local_y;
  bl->width  = slot_w;
  bl->height = slot_h;
  el->SetIntrinsicWidth(slot_w);
  el->SetIntrinsicHeight(slot_h);
  el->SetXPosition(slot_x);
  el->SetYPosition(slot_y);

  UI_ELEMENT_FORM* form = dynamic_cast<UI_ELEMENT_FORM*>(el);
  if(form && form->GetVisibleRect())
    {
      form->GetVisibleRect()->x      = slot_x;
      form->GetVisibleRect()->y      = slot_y;
      form->GetVisibleRect()->width  = slot_w;
      form->GetVisibleRect()->height = slot_h;
    }

  if(host) GEN_USERINTERFACE.Elements_SetToRedraw(host, true);
  GEN_USERINTERFACE.Elements_SetToRedraw(el, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::BlitScaled(GRP2DCANVAS* canvas, UI_ELEMENT* target, GRPBITMAP* source, GRPBITMAP*& scaledcache)
* @brief      Fits source into the preview slot, shrinks the black plate to that size, and blits.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::BlitScaled(GRP2DCANVAS* canvas, UI_ELEMENT* target, GRPBITMAP* source, GRPBITMAP*& scaledcache)
{
  if(!canvas || !target || !source) return false;

  double slot_x = cam_slot_x;
  double slot_y = cam_slot_y;
  double slot_w = cam_slot_w;
  double slot_h = cam_slot_h;
  if(target == preview_playback)
    {
      slot_x = play_slot_x; slot_y = play_slot_y; slot_w = play_slot_w; slot_h = play_slot_h;
    }
  if(slot_w < 1.0 || slot_h < 1.0)
    {
      UI_BOUNDARYLINE* box = target->GetBoundaryLine();
      if(!box || box->width < 1.0 || box->height < 1.0) return false;
      slot_x = target->GetXPosition();
      slot_y = target->GetYPosition();
      slot_w = box->width;
      slot_h = box->height;
    }

  const int src_w = (int)source->GetWidth();
  const int src_h = (int)source->GetHeight();
  if(src_w < 1 || src_h < 1) return false;

  // Enlarge capture: cover-fill the slot (crop overflow). Dual-panel keeps contain letterbox.
  const bool cover = (enlarge_mode == UI_CAMERAMONITOR_ENLARGE_CAPTURE && target == preview_camera);
  int box_w = 0;
  int box_h = 0;
  if(cover)
    {
      Preview_RestoreSlot(target, slot_x, slot_y, slot_w, slot_h);
      box_w = (int)(slot_w + 0.5);
      box_h = (int)(slot_h + 0.5);
    }
   else
    {
      Preview_FitElementToSource(target, slot_x, slot_y, slot_w, slot_h, src_w, src_h);
      UI_BOUNDARYLINE* box = target->GetBoundaryLine();
      if(!box) return false;
      box_w = (int)box->width;
      box_h = (int)box->height;
    }
  if(box_w < 1 || box_h < 1) return false;

  float sx = (float)box_w / (float)src_w;
  float sy = (float)box_h / (float)src_h;
  float s  = cover ? ((sx > sy) ? sx : sy) : ((sx < sy) ? sx : sy);
  int   dw = (int)((float)src_w * s + 0.5f);
  int   dh = (int)((float)src_h * s + 0.5f);
  if(dw < 1) dw = 1;
  if(dh < 1) dh = 1;
  if(cover)
    {
      if(dw < box_w) dw = box_w;
      if(dh < box_h) dh = box_h;
    }
   else
    {
      if(dw > box_w) dw = box_w;
      if(dh > box_h) dh = box_h;
      if(dw >= box_w - 2) dw = box_w;
      if(dh >= box_h - 2) dh = box_h;
    }

  const int out_w = (cover && (dw != box_w || dh != box_h)) ? box_w : dw;
  const int out_h = (cover && (dw != box_w || dh != box_h)) ? box_h : dh;

  // H3: reuse scaled plate when camera sequence + geometry unchanged (frozen/idle ticks).
  const bool cache_ok = scaledcache &&
                        (cam_blit_cache_seq == cameralastseq) &&
                        (cam_blit_cache_box_w == box_w) &&
                        (cam_blit_cache_box_h == box_h) &&
                        (cam_blit_cache_src_w == src_w) &&
                        (cam_blit_cache_src_h == src_h) &&
                        (cam_blit_cache_cover == cover) &&
                        ((int)scaledcache->GetWidth() == out_w) &&
                        ((int)scaledcache->GetHeight() == out_h);

  if(!cache_ok)
    {
      if(scaledcache) GRPFACTORY::GetInstance().DeleteBitmap(scaledcache);
      scaledcache = NULL;

      // H2 path: allocate at output size and ScaleCopyFrom (fast NN). Cover crops after scale-up.
      if(cover && (dw != box_w || dh != box_h))
        {
          GRPBITMAP* oversized = GRPFACTORY::GetInstance().CreateBitmap(dw, dh, source->GetMode(), source->IsBufferInverse());
          if(!oversized) return false;
          if(!oversized->ScaleCopyFrom(source))
            {
              // Legacy fallback
              GRPFACTORY::GetInstance().DeleteBitmap(oversized);
              oversized = GRPFACTORY::GetInstance().CreateBitmap(src_w, src_h, source->GetMode(), source->IsBufferInverse());
              if(!oversized) return false;
              if(!oversized->CopyFrom(source) || !oversized->Scale(dw, dh))
                {
                  GRPFACTORY::GetInstance().DeleteBitmap(oversized);
                  return false;
                }
            }

          const int crop_x = (dw - box_w) / 2;
          const int crop_y = (dh - box_h) / 2;
          GRPRECTINT crop(crop_x, crop_y, crop_x + box_w, crop_y + box_h);
          GRPBITMAP* sub = oversized->GetSubBitmap(crop);
          GRPFACTORY::GetInstance().DeleteBitmap(oversized);
          if(!sub) return false;
          scaledcache = sub;
          dw = box_w;
          dh = box_h;
        }
       else
        {
          scaledcache = GRPFACTORY::GetInstance().CreateBitmap(dw, dh, source->GetMode(), source->IsBufferInverse());
          if(!scaledcache) return false;
          if(!scaledcache->ScaleCopyFrom(source))
            {
              GRPFACTORY::GetInstance().DeleteBitmap(scaledcache);
              scaledcache = GRPFACTORY::GetInstance().CreateBitmap(src_w, src_h, source->GetMode(), source->IsBufferInverse());
              if(!scaledcache) return false;
              if(!scaledcache->CopyFrom(source) || !scaledcache->Scale(dw, dh))
                {
                  GRPFACTORY::GetInstance().DeleteBitmap(scaledcache);
                  scaledcache = NULL;
                  return false;
                }
            }
        }

      cam_blit_cache_seq   = cameralastseq;
      cam_blit_cache_box_w = box_w;
      cam_blit_cache_box_h = box_h;
      cam_blit_cache_src_w = src_w;
      cam_blit_cache_src_h = src_h;
      cam_blit_cache_cover = cover;
    }

  const int plate_x = (int)floor(target->GetXPosition() + 0.5);
  const int plate_y = (int)floor(target->GetYPosition() + 0.5);
  const int ix = plate_x;
  const int iy = plate_y - ((cover) ? box_h : (int)scaledcache->GetHeight());

  XRECT clip_saved;
  canvas->GetClipBox(clip_saved);
  if(cover)
    {
      const double clip_top = (double)(plate_y - box_h);
      canvas->SetClipBox((double)plate_x, (double)plate_y, (double)(plate_x + box_w), clip_top);
    }

  canvas->PutBitmapNoAlpha((double)ix, (double)iy, scaledcache);

  if(cover) canvas->SetClipBox(clip_saved);

  if(target == preview_camera)
    {
      cam_img_x = (double)plate_x;
      cam_img_y = (double)(plate_y - box_h);
      cam_img_w = (double)box_w;
      cam_img_h = (double)box_h;
    }
   else if(target == preview_playback)
    {
      play_img_x = (double)plate_x;
      play_img_y = (double)(plate_y - box_h);
      play_img_w = (double)box_w;
      play_img_h = (double)box_h;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::DrawFrame()
* @brief      Draws the current frame (UI + camera/playback previews).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::DrawFrame()
{  
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false; 

  GRPVIEWPORT* viewport = screen->GetViewport(APPLICATION_GUI_CAMERAMONITOR_VIEWPORT_ID);
  if(!viewport) return false;

  GRP2DCANVAS* canvas = viewport->GetCanvas();
  if(!canvas) return false;

  #ifdef DEBUG_ACTIVE
  canvas->ReleaseDrawFramerate();
  #endif

  // H4: per-frame blit flag _ Draw_Video sets it only when the plate is actually redrawn.
  if(preview_playback) preview_playback->ClearDrewThisFrame();

  UI_UpdateStatus();
  UI_UpdateTimeline();

  // Upward combo menus sit over cam_preview. Hide that opaque plate BEFORE Update
  // paints, otherwise the menu is drawn under the black preview AABB.
  // Never force-show the camera plate while playback owns enlarge mode.
  {
    const bool capture_menu_open = (combo_cameras && combo_cameras->IsMenuVisible()) ||
                                   (combo_cam_res && combo_cam_res->IsMenuVisible());
    if(preview_camera && enlarge_mode != UI_CAMERAMONITOR_ENLARGE_PLAYBACK)
      {
        if(capture_menu_open && preview_camera->IsVisible())
          {
            preview_camera->SetVisible(false);
          }
         else if(!capture_menu_open && !preview_camera->IsVisible() && enlarge_mode != UI_CAMERAMONITOR_ENLARGE_CAPTURE)
          {
            // In capture-enlarge the plate stays visible; only restore when menus close in normal mode.
            preview_camera->SetVisible(true);
          }
         else if(!capture_menu_open && enlarge_mode == UI_CAMERAMONITOR_ENLARGE_CAPTURE && !preview_camera->IsVisible())
          {
            preview_camera->SetVisible(true);
          }
      }
     else if(preview_camera && enlarge_mode == UI_CAMERAMONITOR_ENLARGE_PLAYBACK && preview_camera->IsVisible())
      {
        preview_camera->SetVisible(false);
      }
  }

  // Enlarge: keep the inactive dual-panel host collapsed so it cannot paint a ghost plate.
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_PLAYBACK)
    {
      UI_ELEMENT* livepanel = GEN_USERINTERFACE.Element_Get(NL("panel_live"), UI_ELEMENT_TYPE_FORM);
      if(livepanel)
        {
          livepanel->SetVisible(false);
          if(livepanel->GetBoundaryLine())
            {
              livepanel->GetBoundaryLine()->width  = 0.0;
              livepanel->GetBoundaryLine()->height = 0.0;
            }
        }
      if(preview_camera) preview_camera->SetVisible(false);
    }
   else if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_CAPTURE)
    {
      UI_ELEMENT* playpanel = GEN_USERINTERFACE.Element_Get(NL("panel_play"), UI_ELEMENT_TYPE_FORM);
      if(playpanel)
        {
          playpanel->SetVisible(false);
          if(playpanel->GetBoundaryLine())
            {
              playpanel->GetBoundaryLine()->width  = 0.0;
              playpanel->GetBoundaryLine()->height = 0.0;
            }
        }
      if(preview_playback) preview_playback->SetVisible(false);
    }

  // Size the black preview plates BEFORE Update paints them.
  #ifdef DIO_CAMERA_ACTIVE
  if(preview_camera && cam_slot_w > 0.0 && preview_camera->IsVisible())
    {
      if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_CAPTURE)
        {
          Preview_RestoreSlot(preview_camera, cam_slot_x, cam_slot_y, cam_slot_w, cam_slot_h);
        }
       else if(camera && camera->IsActive() && camerawidth > 0 && cameraheight > 0)
        {
          Preview_FitElementToSource(preview_camera, cam_slot_x, cam_slot_y, cam_slot_w, cam_slot_h,
                                     (int)camerawidth, (int)cameraheight);
        }
       else
        {
          Preview_RestoreSlot(preview_camera, cam_slot_x, cam_slot_y, cam_slot_w, cam_slot_h);
          cam_img_x = cam_img_y = cam_img_w = cam_img_h = 0.0;
        }
    }
  #endif
  if(preview_playback && play_slot_w > 0.0)
    {
      if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_PLAYBACK)
        {
          Preview_RestoreSlot(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h);
        }
       else if(preview_playback->IsOpen() && preview_playback->GetFrameBitmap())
        {
          GRPBITMAP* fb = preview_playback->GetFrameBitmap();
          Preview_FitElementToSource(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h,
                                     fb->GetWidth(), fb->GetHeight());
        }
       else
        {
          Preview_RestoreSlot(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h);
          play_img_x = play_img_y = play_img_w = play_img_h = 0.0;
        }
    }

  // Same compose path as UI_System: restore rebuild areas, then paint dirty UI.
  // Buttons with roundrect/border now use DrawFramedPanelBackground via DrawBackgroundColor
  // (GEN) _ no UI_CameraMonitor overpaint needed for transport frames.
  canvas->RebuildAllAreas();
  GEN_USERINTERFACE.Elements_RebuildDrawAreas();
  GEN_USERINTERFACE.Update();

  // List selection overpaint runs after Update and would stamp ink ON TOP of an expanded
  // console (looked "transparent"). Skip while the console owns the foot of the screen
  // or while enlarge mode hides the recordings column.
  if(!console_expanded && enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE)
    {
      UI_PaintRecordingsRowBackgrounds(canvas);
      {
        UI_LAYOUT*     layout     = GEN_USERINTERFACE.Layouts_Get(NL("video"));
        UI_SKIN*       skin       = layout ? layout->GetSkin() : NULL;
        UI_SKINCANVAS* skincanvas = (skin && skin->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS) ? (UI_SKINCANVAS*)skin : NULL;
        UI_ELEMENT*    recslist   = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
        XDWORD nvideos = videofiles.GetSize();
        if(nvideos > (XDWORD)UI_CAMERAMONITOR_REC_ROWS) nvideos = (XDWORD)UI_CAMERAMONITOR_REC_ROWS;
        if(skin && recslist && recslist->GetBoundaryLine())
          {
            const double step     = (double)(UI_CAMERAMONITOR_REC_ROW_HEIGHT + UI_CAMERAMONITOR_REC_ROW_GAP);
            const double pad      = 4.0;
            const double list_h   = recslist->GetBoundaryLine()->height;
            const double list_w   = recslist->GetBoundaryLine()->width;
            const double list_x   = recslist->GetXPosition();
            const double list_y   = recslist->GetYPosition();
            const double list_top = list_y - list_h;
            double scroll_x = 0.0;
            double scroll_y = 0.0;
            UI_PROPERTY_SCROLLEABLE* sc = dynamic_cast<UI_PROPERTY_SCROLLEABLE*>(recslist);
            if(sc)
              {
                scroll_x = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_HORIZONTAL);
                scroll_y = sc->Scroll_GetDisplacement(UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL);
              }

            // Must clip: skin->Draw(text) bypasses father overflow clip after Update().
            XRECT clip_saved;
            canvas->GetClipBox(clip_saved);
            canvas->SetClipBox(list_x + 1.0, list_y - 1.0, list_x + list_w - 1.0, list_top + 1.0);

            for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++)
              {
                UI_ELEMENT* row = rec_rows[c];
                if(!row || !row->GetComposeElements()) continue;
                if((XDWORD)c >= nvideos) continue;

                double h = 0.0, x = 0.0, y = 0.0, w = 0.0, top = 0.0;
                if(!UI_RecsRowPlateRect(row, c, list_x, list_top, list_h, list_w, scroll_x, scroll_y, pad, step, x, y, top, w, h))
                  continue;
                if(!UI_RecsRowIntersectsList(top, y, list_top, list_y))
                  continue;

                for(XDWORD i=0; i<row->GetComposeElements()->GetSize(); i++)
                  {
                    UI_ELEMENT* child = row->GetComposeElements()->Get(i);
                    if(!child) continue;
                    if(child->GetType() == UI_ELEMENT_TYPE_TEXT)
                      {
                        child->SetBackgroundColorSet(false);
                        if(skincanvas) skincanvas->DiscardTextBackdrop(child);
                      }
                    child->SetMustReDraw(true);
                    skin->Draw(child);
                  }
              }

            canvas->SetClipBox(clip_saved);
          }
      }
    }
   else if(log_console)
    {
      // Keep the modal console plate opaque on top every frame.
      log_console->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
      UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
      UI_SKIN*   skin   = layout ? layout->GetSkin() : NULL;
      if(skin) skin->Draw(log_console);
    }

  // After collapse, rebuild restore / neighbour redraw can re-ink the 8px chrome gap above the
  // console. Re-blit layout background there after Update so the gap stays clean.
  if(console_gap_cleanup_frames > 0 && log_console && log_console->GetBoundaryLine() && !console_expanded)
    {
      UI_ELEMENT* panel_recs = GEN_USERINTERFACE.Element_Get(NL("panel_recs"), UI_ELEMENT_TYPE_FORM);
      double foot_y = (console_foot_y > 0.0) ? console_foot_y : log_console->GetYPosition();
      double new_top = foot_y - log_console->GetBoundaryLine()->height;
      double gap_top = panel_recs ? panel_recs->GetYPosition() : new_top;
      if(gap_top < new_top)
        {
          UI_ConsoleWipeRect(log_console->GetXPosition(), gap_top,
                             log_console->GetXPosition() + log_console->GetBoundaryLine()->width,
                             new_top, 0.0);
        }
      console_gap_cleanup_frames--;
      if(console_gap_cleanup_frames == 0)
        {
          log_console->SetMustReDraw(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
        }
    }

  // Camera blit after UI (playback is drawn by UI_ELEMENT_VIDEO inside Update).
  // Cameras + resolution combos open upward over cam_preview. Blitting every frame
  // after Update would erase the dropdown plate _ skip the blit while either is open,
  // but keep the stall watchdog alive so HotplugUpdate does not spam close/reopen.
  const bool cameras_menu_open = (combo_cameras && combo_cameras->IsMenuVisible()) ||
                                 (combo_cam_res && combo_cam_res->IsMenuVisible());
  if(cameras_menu_was_open && !cameras_menu_open)
    {
      // Menu just closed: force live panel + preview to repaint over any leftover plate.
      camera_menu_cleanup_frames = 4;
      if(preview_camera) GEN_USERINTERFACE.Elements_SetToRedraw(preview_camera, true);
      if(combo_cameras && combo_cameras->GetFather())
        {
          GEN_USERINTERFACE.Elements_SetToRedraw(combo_cameras->GetFather(), true);
        }
    }
  cameras_menu_was_open = cameras_menu_open;

  if(cameras_menu_open)
    {
      // Hide the opaque preview plate so upward combo menus are not covered by it
      // (compose draw order alone still left the menu under the black cam_preview AABB).
      if(preview_camera && preview_camera->IsVisible())
        {
          preview_camera->SetVisible(false);
          GEN_USERINTERFACE.Elements_SetToRedraw(preview_camera->GetFather() ? preview_camera->GetFather() : preview_camera, true);
        }
      Camera_MarkFrameAlive();
    }
   else
    {
      // Never resurrect the camera plate while playback owns the enlarge surface.
      if(preview_camera && !preview_camera->IsVisible() && enlarge_mode != UI_CAMERAMONITOR_ENLARGE_PLAYBACK)
        {
          preview_camera->SetVisible(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(preview_camera, true);
        }
      if(enlarge_mode != UI_CAMERAMONITOR_ENLARGE_PLAYBACK)
        {
          // Camera blit is direct to canvas (not Draw_Video). No per-frame SetToRedraw _
          // that was cascading rebuild/overlap work every tick (same class of cost as H4).
          Camera_UpdatePreview(canvas);
        }
      if(camera_menu_cleanup_frames > 0) camera_menu_cleanup_frames--;
    }
  if(enlarge_mode != UI_CAMERAMONITOR_ENLARGE_CAPTURE)
    {
      Videos_UpdatePlayback(canvas);
    }

  // Playback enlarge: re-paint the video plate after Update so no collapsed host/rebuild
  // ghost (panel_live AABB) can sit on top of the frame.
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_PLAYBACK && preview_playback && preview_playback->IsVisible())
    {
      preview_playback->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
      UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
      UI_SKIN*   skin   = layout ? layout->GetSkin() : NULL;
      if(skin) skin->Draw(preview_playback);
    }

  // Meta pills only in the dual-panel layout (enlarge: chrome + image + return only).
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE)
    {
      UI_DrawPreviewOverlays();
    }

  // Keep the return button above the maximized blit every frame.
  if(enlarge_mode != UI_CAMERAMONITOR_ENLARGE_NONE && btn_view_exit && btn_view_exit->IsVisible() && btn_view_exit->GetBoundaryLine())
    {
      // Hide the XML animation child _ CalculePosition/Draw_Animation often clips or
      // misplaces it. Paint the button face, then blit a cached 24x24 glyph centered.
      UI_ELEMENT* ic = GEN_USERINTERFACE.Element_Get(NL("ic_view_exit"), UI_ELEMENT_TYPE_ANIMATION);
      if(ic) ic->SetVisible(false);

      btn_view_exit->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(btn_view_exit, true);
      UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
      UI_SKIN*   skin   = layout ? layout->GetSkin() : NULL;
      if(skin) skin->Draw(btn_view_exit);

      const double exit_x = btn_view_exit->GetXPosition();
      const double exit_y = btn_view_exit->GetYPosition();
      const double exit_w = btn_view_exit->GetBoundaryLine()->width;
      const double exit_h = btn_view_exit->GetBoundaryLine()->height;
      const double iw = 24.0;
      const double ih = 24.0;
      GRPPROPERTYMODE mode = canvas->GetMode();
      if(mode == GRPPROPERTYMODE_XX_UNKNOWN) mode = GRPPROPERTYMODE_32_RGBA_8888;
      // Versioned cache key _ forces reload when the PNG asset is replaced.
      UI_ANIMATION* glyph = GEN_USERINTERFACE.GetOrAddAnimationCache(UI_SKIN_DRAWMODE_CANVAS, mode, NL("ui_cameramonitor_return_back_v3"),
                                                                     NL("icons/return_back.png"), canvas, iw, ih);
      if(glyph && glyph->GetBitmap())
        {
          GRPBITMAP* bm = glyph->GetBitmap();
          // Integer pixel align; same top-left origin as UI_SKINCANVAS::Draw_Image.
          const double gx = floor(exit_x + (exit_w - (double)bm->GetWidth())  * 0.5 + 0.5);
          const double gy = floor(exit_y - (exit_h + (double)bm->GetHeight()) * 0.5 + 0.5);
          // Face Draw may leave a tight clip _ open to the button plate so the glyph is complete.
          XRECT clip_saved;
          canvas->GetClipBox(clip_saved);
          canvas->SetClipBox(exit_x, exit_y, exit_x + exit_w, exit_y - exit_h);
          for(XDWORD yb = 0; yb < bm->GetHeight(); yb++)
            {
              for(XDWORD xb = 0; xb < bm->GetWidth(); xb++)
                {
                  GRP2DCOLOR* raw = bm->GetPixel((int)xb, (int)yb);
                  if(!raw) continue;
                  GRP2DCOLOR_RGBA8* px = (GRP2DCOLOR_RGBA8*)raw;
                  if(!px->a) continue;
                  if((px->a >= 250) && (px->r < 18) && (px->g < 18) && (px->b < 18)) continue;
                  GRP2DCOLOR_RGBA8 c(px->r, px->g, px->b, px->a);
                  canvas->PutBlendPixel(gx + (double)xb, gy + (double)yb, &c, 255.0);
                }
            }
          canvas->SetClipBox(clip_saved);
        }
    }

  #ifdef DEBUG_ACTIVE
  // Bottom-right, same contract as XTraceMonitor (auto X + baseline near foot).
  // Hide while enlarged _ only chrome + image + return should remain.
  if(enlarge_mode == UI_CAMERAMONITOR_ENLARGE_NONE)
    {
      canvas->DrawFramerate(screen, GRP2DCANVASTYPE_DRAWFRAMERATE_ADJUSTSCREEN, (double)(screen->GetHeight() - 7));
    }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_SyncDeviceList(bool* listchanged)
* @brief      Re-searches capture devices and refreshes the cameras combo when the set changes.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_SyncDeviceList(bool* listchanged)
{
  #ifdef DIO_CAMERA_ACTIVE

  if(listchanged) (*listchanged) = false;

  if(!cameraenum)
    {
      cameraenum = GEN_DIOFACTORY.CreateCameraEnumDevices();
      if(!cameraenum) return false;
    }

  cameraenum->Search();

  XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum->GetDevices();
  XDWORD                     n       = devices ? devices->GetSize() : 0;

  XSTRING fingerprint;
  for(XDWORD c=0; c<n; c++)
    {
      DIOCAMERADEVICE* device = devices->Get(c);
      if(!device) continue;
      fingerprint.Add(device->GetID()->Get());
      fingerprint.Add(NL("|"));
      fingerprint.Add(device->GetName()->Get());
      fingerprint.Add(NL(";"));
    }

  bool changed = fingerprint.Compare(camera_list_fingerprint.Get()) != 0;
  if(!changed && !camera_combo_refresh_pending) return true;

  // Dropdown open: never CloseMenu/ClearItems here _ hotplug Search() can flap the fingerprint
  // and would dismiss mid-pick ("USB no cambia") leaving FlushClearPending "rastros".
  if(combo_cameras && combo_cameras->IsMenuVisible())
    {
      if(changed)
        {
          camera_list_fingerprint = fingerprint;
          camera_combo_refresh_pending = true;
          if(listchanged) (*listchanged) = true;
        }
      return true;
    }

  const bool had_pending = camera_combo_refresh_pending;
  camera_list_fingerprint = fingerprint;
  camera_combo_refresh_pending = false;
  if(listchanged) (*listchanged) = changed || had_pending;

  if(combo_cameras)
    {
      combo_cameras->ClearItems();

      for(XDWORD c=0; c<n; c++)
        {
          DIOCAMERADEVICE* device = devices->Get(c);
          if(!device) continue;

          XSTRING display = (*device->GetName());
          if(display.IsEmpty()) display = (*device->GetID());

          // Always number rows when more than one device _ duplicate friendly names are common
          // ("USB Camera") and even distinct names benefit from a stable ordinal in the combo.
          if(n > 1)
            {
              XSTRING unique;
              unique.Format(NL("[%u] %s"), (XDWORD)(c + 1), display.Get());
              display = unique;
            }

          combo_cameras->AddItem(display, (*device->GetID()));

                    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_DETECTADA, display.Get());
        }

      if(n > 0)
        {
          if(combo_cameras->GetLayout()) combo_cameras->EnsureMenu(combo_cameras->GetLayout());
        }
       else
        {
          if(combo_cameras->GetText()) combo_cameras->GetText()->Set(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_CAMERAS));
          cameraselectedid.Empty();
          cameraselectedname.Empty();
        }

      // Keep the field label in sync with the (possibly renumbered) item displays.
      if(n > 0 && !cameraselectedid.IsEmpty() && combo_cameras->GetText())
        {
          bool set = false;
          const int nitems = combo_cameras->GetItemCount();
          for(int i=0; i<nitems; i++)
            {
              UI_ELEMENT_COMBO_ITEM* item = combo_cameras->GetItem(i);
              if(!item) continue;
              if(item->value.Compare(cameraselectedid.Get(), true) != 0) continue;
              if(!item->display.IsEmpty()) combo_cameras->GetText()->Set(item->display.Get());
              set = true;
              break;
            }
          if(!set && !cameraselectedname.IsEmpty())
            {
              combo_cameras->GetText()->Set(cameraselectedname.Get());
            }
        }

      // Chevron dim / drop hit depends on item count _ force a redraw of the field chrome.
      GEN_USERINTERFACE.Elements_SetToRedraw(combo_cameras, true);
    }

  return true;

  #else

  if(listchanged) (*listchanged) = false;
  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_ResolveSelectedFromList()
* @brief      Keeps cameraselectedid aligned with the current enum (name-stable across index shifts).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_ResolveSelectedFromList()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!cameraenum) return false;

  XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum->GetDevices();
  XDWORD                     n       = devices ? devices->GetSize() : 0;
  if(!n) return false;

  if(!cameraselectedid.IsEmpty() || !cameraselectedname.IsEmpty())
    {
      for(XDWORD c=0; c<n; c++)
        {
          DIOCAMERADEVICE* device = devices->Get(c);
          if(!device) continue;

          bool hit = (!cameraselectedid.IsEmpty() && !device->GetID()->Compare(cameraselectedid.Get(), true)) ||
                     (!cameraselectedname.IsEmpty() && !device->GetName()->Compare(cameraselectedname.Get(), true));
          if(!hit) continue;

          cameraselectedid   = (*device->GetID());
          cameraselectedname = (*device->GetName());
          if(combo_cameras && combo_cameras->GetText())
            {
              // Prefer combo item display (may include "[1] " / "[2] "); raw device names
              // alone made every pick look like it "did not change".
              bool set = false;
              const int nitems = combo_cameras->GetItemCount();
              for(int i=0; i<nitems; i++)
                {
                  UI_ELEMENT_COMBO_ITEM* item = combo_cameras->GetItem(i);
                  if(!item) continue;
                  if(item->value.Compare(cameraselectedid.Get(), true) != 0) continue;
                  if(!item->display.IsEmpty()) combo_cameras->GetText()->Set(item->display.Get());
                   else                        combo_cameras->GetText()->Set(cameraselectedid.Get());
                  set = true;
                  break;
                }
              if(!set)
                {
                  XSTRING display = cameraselectedname;
                  if(display.IsEmpty()) display = cameraselectedid;
                  combo_cameras->GetText()->Set(display.Get());
                }
            }
          return true;
        }
    }

  return false;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_SelectedStillPresent()
* @brief      True when the preferred camera id/name is still in the live enum list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_SelectedStillPresent()
{
  return Camera_ResolveSelectedFromList();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_PickFallbackDevice()
* @brief      Selects the first enumerated camera (failover / first-connect).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_PickFallbackDevice()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!cameraenum) return false;

  XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum->GetDevices();
  if(!devices || !devices->GetSize()) return false;

  DIOCAMERADEVICE* first = devices->Get(0);
  if(!first) return false;

  cameraselectedid     = (*first->GetID());
  cameraselectedname   = (*first->GetName());
  camera_user_selected = false;

  if(combo_cameras && combo_cameras->GetText())
    {
      XSTRING display = cameraselectedname;
      if(display.IsEmpty()) display = cameraselectedid;
      combo_cameras->GetText()->Set(display.Get());
    }

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_MarkFrameAlive()
* @brief      Resets the capture stall watchdog after a fresh frame.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_MarkFrameAlive()
{
  camera_stream_stalled = false;
  if(camera_frame_timer) camera_frame_timer->Reset();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_IsStreamStalled()
* @brief      True when an "active" camera stopped delivering frames.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_IsStreamStalled()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!camera || !camera->IsActive()) return false;
  if(camera_stream_stalled) return true;
  if(camera_frame_timer && camera_frame_timer->GetMeasureMilliSeconds() >= UI_CAMERAMONITOR_CAMERA_STALL_MS)
    {
      camera_stream_stalled = true;
      return true;
    }

  #endif

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_HotplugUpdate()
* @brief      Dynamic plug/unplug: refresh enum, failover, auto-connect, disconnected LED state.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_HotplugUpdate()
{
  #ifdef DIO_CAMERA_ACTIVE

  bool listchanged = false;
  Camera_SyncDeviceList(&listchanged);

  XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum ? cameraenum->GetDevices() : NULL;
  XDWORD                     n       = devices ? devices->GetSize() : 0;

  bool selected_ok = Camera_ResolveSelectedFromList();
  bool stream_dead = Camera_IsStreamStalled();
  bool need_open   = false;
  bool need_close  = false;

  if(camera)
    {
      if(!camera->IsActive() || stream_dead || !selected_ok)
        {
          need_close = true;
        }
    }

  if(need_close)
    {
      XSTRING oldname = cameraselectedname;
      Camera_Close();

      if(selected_ok)
        {
          // Same device still listed: try reopen (transient stall).
          if(Camera_OpenSelected())
            {
                            UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_RECONECTADA, cameraselectedname.IsEmpty() ? cameraselectedid.Get() : cameraselectedname.Get());
              return true;
            }
        }

      // Never steal a deliberate combo pick: only failover when the chosen device is gone.
      if(!camera_user_selected || !selected_ok)
        {
          if(n > 0 && Camera_PickFallbackDevice() && Camera_OpenSelected())
            {
              XCHAR* newname = cameraselectedname.IsEmpty() ? cameraselectedid.Get() : cameraselectedname.Get();
              if(!oldname.IsEmpty())
                    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_CAMBIADA, newname, oldname.Get());
               else UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_CAMBIADA, newname);
              return true;
            }
        }

      if(!selected_ok)
        {
          cameraselectedid.Empty();
          cameraselectedname.Empty();
          if(combo_cameras && combo_cameras->GetText()) combo_cameras->GetText()->Set(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_CAMERAS));
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_DESCONECTADA_2);
        }
       else
        {
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_REABRIR_LA_CAMARA_SELECCIONADA);
        }
      return true;
    }

  if(!camera && n > 0)
    {
      if(!selected_ok && !camera_user_selected) Camera_PickFallbackDevice();
      if(!cameraselectedid.IsEmpty()) need_open = true;
    }

  if(need_open)
    {
      if(Camera_OpenSelected())
        {
                    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_CONECTADA_2, cameraselectedname.IsEmpty() ? cameraselectedid.Get() : cameraselectedname.Get());
          return true;
        }

      // Listed but failed to open _ try any other device once (unless the user just picked one).
      if(!camera_user_selected && Camera_PickFallbackDevice() && Camera_OpenSelected())
        {
                    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_CONECTADA_2, cameraselectedname.IsEmpty() ? cameraselectedid.Get() : cameraselectedname.Get());
          return true;
        }

      if(!camera_user_selected)
        {
          Camera_Close();
          if(combo_cameras && combo_cameras->GetText() && n == 0)
            {
              combo_cameras->GetText()->Set(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_CAMERAS));
            }
        }
    }
   else if(listchanged && camera && selected_ok && combo_cameras && combo_cameras->GetText())
    {
      XSTRING display = cameraselectedname;
      if(display.IsEmpty()) display = cameraselectedid;
      combo_cameras->GetText()->Set(display.Get());
    }

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_Enum()
* @brief      Enumerates cameras and fills the selection combo (startup).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_Enum()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(cameraenum)
    {
      GEN_DIOFACTORY.DeleteCameraEnumDevices(cameraenum);
      cameraenum = NULL;
    }

  camera_list_fingerprint.Empty();
  Camera_SyncDeviceList(NULL);

  if(!Camera_ResolveSelectedFromList())
    {
      Camera_PickFallbackDevice();
    }

  if(camera_hotplug_timer) camera_hotplug_timer->Reset();

  return Camera_OpenSelected();

  #else

  if(combo_cameras && combo_cameras->GetText())
    {
      combo_cameras->GetText()->Set(TL(UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMERA_FEATURE_OFF));
    }

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_ApplyPickedComboItem()
* @brief      Opens the camera from combo_cameras last-applied index/value and logs the result.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_ApplyPickedComboItem()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!combo_cameras) return false;

  // Prefer menu index _ item value (stable symlink). Never match by display
  // label ("USB Camera (1)") against raw device names ("USB Camera").
  cameraselectedid.Empty();
  cameraselectedname.Empty();

  const int idx = combo_cameras->GetLastAppliedIndex();
  UI_ELEMENT_COMBO_ITEM* picked = (idx >= 0) ? combo_cameras->GetItem(idx) : NULL;
  if(picked && !picked->value.IsEmpty())
    {
      cameraselectedid = picked->value;
    }
   else if(combo_cameras->GetLastAppliedValue() && !combo_cameras->GetLastAppliedValue()->IsEmpty())
    {
      cameraselectedid = (*combo_cameras->GetLastAppliedValue());
    }

  if(cameraenum && !cameraselectedid.IsEmpty())
    {
      XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum->GetDevices();
      XDWORD n = devices ? devices->GetSize() : 0;
      for(XDWORD c=0; c<n; c++)
        {
          DIOCAMERADEVICE* device = devices->Get(c);
          if(!device) continue;
          if(device->GetID()->Compare(cameraselectedid.Get(), true) != 0) continue;
          cameraselectedid   = (*device->GetID());
          cameraselectedname = (*device->GetName());
          break;
        }
    }
  camera_user_selected = true;

  XSTRING before = cameraselectedid;
  if(!Camera_OpenSelected())
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_ABRIR_LA_CAMARA_SELECCIONADA);
      return false;
    }

    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_SELECCIONADA, cameraselectedname.IsEmpty() ? before.Get() : cameraselectedname.Get());
  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_TryPickOpenMenuOption(int design_x, int design_y)
* @brief      If the cameras dropdown is open and (x,y) hits an option, apply it.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_TryPickOpenMenuOption(int design_x, int design_y)
{
  UI_ELEMENT_COMBO* combos[2] = { combo_cameras, combo_cam_res };

  for(int c = 0; c < 2; c++)
    {
      UI_ELEMENT_COMBO* combo = combos[c];
      if(!combo || !combo->IsMenuVisible()) continue;

      UI_ELEMENT_MENU* menu = combo->Get_UIMenu();
      if(!menu || !menu->IsVisible() || !menu->GetComposeElements()) continue;

      UI_ELEMENT* hit = NULL;
      for(XDWORD i=0; i<menu->GetComposeElements()->GetSize(); i++)
        {
          UI_ELEMENT* child = menu->GetComposeElements()->Get(i);
          if(!child || child->GetType() != UI_ELEMENT_TYPE_OPTION || !child->GetBoundaryLine()) continue;

          UI_BOUNDARYLINE bline;
          bline.x      = child->GetXPositionWithScroll();
          bline.y      = child->GetYPositionWithScroll();
          bline.width  = child->GetBoundaryLine()->width;
          bline.height = child->GetBoundaryLine()->height;
          if(!bline.IsWithin(design_x, design_y)) continue;
          hit = child;
        }

      if(!hit) continue;

      if(!combo->ApplyMenuOption(hit)) return false;
      if(combo == combo_cameras) Camera_ApplyPickedComboItem();
       else if(combo == combo_cam_res) Camera_ApplyPickedResolution();
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_OpenSelected()
* @brief      Opens / activates the selected camera.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_OpenSelected()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(cameraselectedid.IsEmpty()) return false;

  Camera_ResolveSelectedFromList();

  // Same device short-circuit only when capture mode already matches. Otherwise a
  // resolution/FPS pick (Camera_ApplyPickedResolution / Camera_CycleFPS) would
  // Close+OpenSelected and still no-op here if IsActive flickered, or would leave
  // CFG updated while the MF stream stayed on the previous native mode.
  if(camera && camera->IsActive() && camera->GetConfig())
    {
      XSTRING* cur = camera->GetConfig()->GetDeviceID();
      if(cur && !cur->Compare(cameraselectedid.Get(), true))
        {
          const XDWORD want_w   = Camera_GetCaptureSourceWidth();
          const XDWORD want_h   = Camera_GetCaptureSourceHeight();
          const XDWORD want_fps = Camera_GetCaptureFPS();
          const XDWORD have_w   = camera->GetConfig()->GetWidth();
          const XDWORD have_h   = camera->GetConfig()->GetHeight();
          const XDWORD have_fps = camera->GetConfig()->GetFPS();
          const bool output_ok = (!APPFLOW_CFG.GetCaptureClipEnable()) ? (want_w == camerawidth && want_h == cameraheight) : true;
          // Clip may open a native mode larger than origin+size; keep it if the ROI still fits.
          const bool size_ok = APPFLOW_CFG.GetCaptureClipEnable()
                               ? (have_w >= want_w && have_h >= want_h)
                               : (want_w == have_w && want_h == have_h);
          const bool mode_ok = (size_ok && want_fps == have_fps && output_ok);
          if(mode_ok)
            {
              // Even on short-circuit, ensure ROI/clipping settings are applied.
              Camera_ApplyCaptureClipping();

              if(combo_cameras && combo_cameras->GetText())
                {
                  const int nitems = combo_cameras->GetItemCount();
                  for(int i=0; i<nitems; i++)
                    {
                      UI_ELEMENT_COMBO_ITEM* item = combo_cameras->GetItem(i);
                      if(!item) continue;
                      if(item->value.Compare(cameraselectedid.Get(), true) != 0) continue;
                      if(!item->display.IsEmpty()) combo_cameras->GetText()->Set(item->display.Get());
                      break;
                    }
                }
              Camera_MarkFrameAlive();
              return true;
            }
        }
    }

  Camera_Close();

  bool snapped_native = false;
  XDWORD open_w = Camera_GetCaptureSourceWidth();
  XDWORD open_h = Camera_GetCaptureSourceHeight();
  for(int open_try = 0; open_try < 2; open_try++)
    {
      // Owned for the life of `camera`: CreateCamera/SetConfig store a non-owning pointer.
      cameraconfig = GEN_NEW DIOCAMERACONFIG();
      if(!cameraconfig) return false;

      cameraconfig->SetType(DIOCAMERA_TYPE_USB_WEB);
      (*cameraconfig->GetDeviceID()) = cameraselectedid;
      cameraconfig->SetWidth(open_w);
      cameraconfig->SetHeight(open_h);
      cameraconfig->SetFPS(Camera_GetCaptureFPS());
      cameraconfig->SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);

      camera = GEN_DIOFACTORY.CreateCamera(cameraconfig);
      if(!camera)
        {
          GEN_DELETE cameraconfig;
          cameraconfig = NULL;
          return false;
        }

      if(!camera->Ini())
        {
          camera->SetConfig(NULL);
          GEN_DIOFACTORY.DeleteCamera(camera);
          camera = NULL;
          GEN_DELETE cameraconfig;
          cameraconfig = NULL;
          return false;
        }

      // Apply capture clipping (ROI) before starting the capture thread.
      Camera_ApplyCaptureClipping();

      if(!camera->Activate())
        {
          camera->End();
          camera->SetConfig(NULL);
          GEN_DIOFACTORY.DeleteCamera(camera);
          camera = NULL;
          GEN_DELETE cameraconfig;
          cameraconfig = NULL;
          return false;
        }

      // Prefer negotiated size from the backend (MF/V4L2 write it back into config).
      const XDWORD requested_w = open_w;
      const XDWORD requested_h = open_h;
      if(camera->GetConfig() && camera->GetConfig()->GetWidth() && camera->GetConfig()->GetHeight())
        {
          camerawidth  = camera->GetConfig()->GetWidth();
          cameraheight = camera->GetConfig()->GetHeight();
          if(camerawidth == requested_w && cameraheight == requested_h)
            {
              // Honored: keep CFG/ini aligned with the live stream. When clipping is
              // on, width/height stay the preferred source; the ROI may need a larger
              // native mode and must not rewrite [capture] width/height.
              if(!APPFLOW_CFG.GetCaptureClipEnable())
                {
                  APPFLOW_CFG.SetCaptureWidth((int)camerawidth);
                  APPFLOW_CFG.SetCaptureHeight((int)cameraheight);
                  Camera_PersistCaptureCFG();
                }
            }
           else
            {
              // Rematch: show live size in UI but keep the preferred WxH in CFG so a
              // later device/open (or retry) still asks for what the user picked.
              XSTRING want;
              XSTRING got;
              Camera_FormatResolutionLabel(requested_w, requested_h, want);
              Camera_FormatResolutionLabel(camerawidth, cameraheight, got);
                            UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_MF_NEGOCI_PEDIDO, got.Get(), want.Get());
            }
        }
       else
        {
          camerawidth  = requested_w;
          cameraheight = requested_h;
        }
      cameralastseq = 0;
      camera_orient_ccw = Camera_GetCaptureOrientCCW();

      // First successful open: if preferred WxH is not a native mode, snap to closest and reopen once.
      // With clipping, also reopen when the live frame cannot contain clip origin+size.
      if(open_try == 0 && !snapped_native)
        {
          XVECTOR<DIOCAMERARESOLUTION*> modes;
          bool need_reopen = false;
          if(Camera_CollectResolutions(modes) && modes.GetSize())
            {
              if(APPFLOW_CFG.GetCaptureClipEnable())
                {
                  const XDWORD need_w = Camera_GetCaptureSourceWidth();
                  const XDWORD need_h = Camera_GetCaptureSourceHeight();
                  if(camerawidth < need_w || cameraheight < need_h)
                    {
                      DIOCAMERARESOLUTION* best = NULL;
                      XQWORD bestpx = (XQWORD)-1;
                      DIOCAMERARESOLUTION* largest = modes.Get(0);
                      XQWORD largestpx = 0;
                      for(XDWORD i = 0; i < modes.GetSize(); i++)
                        {
                          DIOCAMERARESOLUTION* r = modes.Get(i);
                          if(!r) continue;
                          const XQWORD px = (XQWORD)r->GetWidth() * (XQWORD)r->GetHeight();
                          if(px > largestpx) { largestpx = px; largest = r; }
                          if(r->GetWidth() < need_w || r->GetHeight() < need_h) continue;
                          if(!best || px < bestpx) { best = r; bestpx = px; }
                        }
                      if(!best) best = largest;
                      if(best && (best->GetWidth() != camerawidth || best->GetHeight() != cameraheight))
                        {
                          camerawidth  = best->GetWidth();
                          cameraheight = best->GetHeight();
                          open_w = camerawidth;
                          open_h = cameraheight;
                          need_reopen = true;
                          snapped_native = true;
                        }
                    }
                }
               else
                {
                  bool found = false;
                  for(XDWORD i = 0; i < modes.GetSize(); i++)
                    {
                      DIOCAMERARESOLUTION* r = modes.Get(i);
                      if(!r) continue;
                      if(r->GetWidth() == camerawidth && r->GetHeight() == cameraheight) { found = true; break; }
                    }
                  if(!found)
                    {
                      DIOCAMERARESOLUTION* best = modes.Get(0);
                      const XQWORD prefer = (XQWORD)camerawidth * (XQWORD)cameraheight;
                      XQWORD bestdelta = (XQWORD)-1;
                      for(XDWORD i = 0; i < modes.GetSize(); i++)
                        {
                          DIOCAMERARESOLUTION* r = modes.Get(i);
                          if(!r) continue;
                          const XQWORD px = (XQWORD)r->GetWidth() * (XQWORD)r->GetHeight();
                          const XQWORD d  = (px > prefer) ? (px - prefer) : (prefer - px);
                          if(d < bestdelta) { bestdelta = d; best = r; }
                        }
                      if(best && (best->GetWidth() != camerawidth || best->GetHeight() != cameraheight))
                        {
                          camerawidth  = best->GetWidth();
                          cameraheight = best->GetHeight();
                          APPFLOW_CFG.SetCaptureWidth((int)camerawidth);
                          APPFLOW_CFG.SetCaptureHeight((int)cameraheight);
                          Camera_PersistCaptureCFG();
                          need_reopen = true;
                          snapped_native = true;
                        }
                    }
                }
            }
          modes.DeleteContents();
          modes.DeleteAll();

          if(need_reopen)
            {
              Camera_Close();
              continue;
            }
        }

      break;
    }

  // When capture clipping (ROI) is enabled, UI's effective resolution equals the ROI output size.
  if(APPFLOW_CFG.GetCaptureClipEnable())
    {
      camerawidth  = (XDWORD)APPFLOW_CFG.GetCaptureClipWidth();
      cameraheight = (XDWORD)APPFLOW_CFG.GetCaptureClipHeight();
    }

  Camera_RefreshResolutionCombo();
  Camera_UpdateCaptureChrome();

  {
    XSTRING rlabel;
    XSTRING fps_s;
    XSTRING orient_s;
    Camera_FormatResolutionLabel(camerawidth, cameraheight, rlabel);
    fps_s.Format(NL("%u"), Camera_GetCaptureFPS());
    orient_s.Format(NL("%d"), camera_orient_ccw);
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_CAMARA_ABIERTA_FPS_ORIENT_DEG,
                  rlabel.Get(), fps_s.Get(), orient_s.Get());
  }

  Camera_MarkFrameAlive();

  if(combo_cameras && combo_cameras->GetText())
    {
      // Prefer the combo item's display (may include "[2] " disambiguation).
      bool set = false;
      const int nitems = combo_cameras->GetItemCount();
      for(int i=0; i<nitems; i++)
        {
          UI_ELEMENT_COMBO_ITEM* item = combo_cameras->GetItem(i);
          if(!item) continue;
          if(item->value.Compare(cameraselectedid.Get(), true) != 0) continue;
          if(!item->display.IsEmpty()) combo_cameras->GetText()->Set(item->display.Get());
           else                        combo_cameras->GetText()->Set(cameraselectedid.Get());
          set = true;
          break;
        }
      if(!set)
        {
          XSTRING display = cameraselectedname;
          if(display.IsEmpty()) display = cameraselectedid;
          combo_cameras->GetText()->Set(display.Get());
        }
    }

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  Camera_MotionArmSurveillance();
  #endif

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_Close()
* @brief      Closes the active camera.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_Close()
{
  #ifdef DIO_CAMERA_ACTIVE

  Camera_StopRecord();

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  if(motiondetect) motiondetect->SetEnabled(false);
  #endif

  if(camera)
    {
      if(camera->IsActive()) camera->Deactivate();
      camera->End();
      // Drop config pointer before freeing owned cameraconfig (SetConfig is non-owning).
      camera->SetConfig(NULL);
      GEN_DIOFACTORY.DeleteCamera(camera);
      camera = NULL;
    }

  if(cameraconfig)
    {
      GEN_DELETE cameraconfig;
      cameraconfig = NULL;
    }

  if(camerabmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(camerabmp);
      camerabmp = NULL;
    }

  if(camerapreviewbmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(camerapreviewbmp);
      camerapreviewbmp = NULL;
    }

  cameralastseq        = 0;
  cam_blit_cache_seq   = (XQWORD)-1;
  cam_blit_cache_box_w = 0;
  cam_blit_cache_box_h = 0;
  cam_blit_cache_src_w = 0;
  cam_blit_cache_src_h = 0;
  cam_blit_cache_cover = false;

  return true;

  #else

  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_LoadFrameBitmap(DIOCAMERAFRAME& frame)
* @brief      Copies a top-down RGB24 camera frame into camerabmp (positive AGG stride) and applies
*             camera_orient_ccw so live preview and MP4 recording share the same pixels.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_LoadFrameBitmap(DIOCAMERAFRAME& frame)
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!frame.GetBuffer() || !frame.GetBuffer()->Get()) return false;
  if(frame.GetPixelFormat() != DIOCAMERA_PIXELFORMAT_RGB24) return false;

  XDWORD sw = frame.GetWidth();
  XDWORD sh = frame.GetHeight();
  if(!sw || !sh) return false;

  const XBYTE* src = frame.GetBuffer()->Get();
  const XDWORD srcstride = sw * 3;
  if(frame.GetBuffer()->GetSize() < srcstride * sh) return false;

  // Prefer live member (cycled in UI); fall back to [capture] if somehow unset.
  int rot = camera_orient_ccw;
  if(rot % 90 != 0) rot = Camera_GetCaptureOrientCCW();
  rot = rot % 360;
  if(rot < 0) rot += 360;

  XDWORD dw = sw;
  XDWORD dh = sh;
  if(rot == 90 || rot == 270) { dw = sh; dh = sw; }

  const XDWORD dststride = dw * 3;
  const XDWORD dstsize   = dststride * dh;

  // Top-down RGB _ isbufferinverse=true (positive stride). Keeps PutBitmap and FFmpeg aligned.
  if(!camerabmp || (XDWORD)camerabmp->GetWidth() != dw || (XDWORD)camerabmp->GetHeight() != dh || !camerabmp->IsBufferInverse())
    {
      if(camerabmp) GRPFACTORY::GetInstance().DeleteBitmap(camerabmp);
      camerabmp = GRPFACTORY::GetInstance().CreateBitmap((int)dw, (int)dh, GRPPROPERTYMODE_24_RGB_888, true);
      if(!camerabmp) return false;
    }

  if((XDWORD)camerabmp->GetBufferSize() < dstsize) return false;
  XBYTE* dst = camerabmp->GetBuffer();
  if(!dst) return false;

  if(rot == 0)
    {
      memcpy(dst, src, dstsize);
    }
   else if(rot == 180)
    {
      for(XDWORD y=0; y<sh; y++)
        {
          const XBYTE* srow = src + y * srcstride;
          XBYTE*       drow = dst + (sh - 1 - y) * dststride;
          for(XDWORD x=0; x<sw; x++)
            {
              drow[(sw - 1 - x) * 3 + 0] = srow[x * 3 + 0];
              drow[(sw - 1 - x) * 3 + 1] = srow[x * 3 + 1];
              drow[(sw - 1 - x) * 3 + 2] = srow[x * 3 + 2];
            }
        }
    }
   else
    {
      for(XDWORD y=0; y<sh; y++)
        {
          for(XDWORD x=0; x<sw; x++)
            {
              XDWORD nx, ny;
              if(rot == 90)
                { nx = y; ny = sw - 1 - x; }
               else
                { nx = sh - 1 - y; ny = x; }

              dst[ny * dststride + nx * 3 + 0] = src[y * srcstride + x * 3 + 0];
              dst[ny * dststride + nx * 3 + 1] = src[y * srcstride + x * 3 + 1];
              dst[ny * dststride + nx * 3 + 2] = src[y * srcstride + x * 3 + 2];
            }
        }
    }

  camerawidth  = dw;
  cameraheight = dh;
  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD UI_CAMERAMONITOR::Camera_GetCaptureFPS()
* @brief      Runtime capture/record FPS from [capture] (normalized).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_CAMERAMONITOR::Camera_GetCaptureFPS()
{
  int fps = APPFLOW_CFG.GetCaptureFPS();
  if(fps < UI_CAMERAMONITOR_CAM_FPS_MIN) fps = UI_CAMERAMONITOR_CAM_DEFAULT_FPS;
  if(fps > UI_CAMERAMONITOR_CAM_FPS_MAX) fps = UI_CAMERAMONITOR_CAM_FPS_MAX;
  return (XDWORD)fps;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR::Camera_GetCaptureOrientCCW()
* @brief      Shared capture orientation from [capture] (0 = landscape).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR::Camera_GetCaptureOrientCCW()
{
  return APPFLOW_CFG.GetCaptureOrientCCW();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_PersistCaptureCFG()
* @brief      Writes current FPS + orientation into ui_cameramonitor.ini [capture].
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_PersistCaptureCFG()
{
  APPFLOW_CFG.SetCaptureFPS((int)Camera_GetCaptureFPS());
  APPFLOW_CFG.SetCaptureOrientCCW(camera_orient_ccw);
  APPFLOW_CFG.SetCaptureWidth((int)Camera_GetCaptureWidth());
  APPFLOW_CFG.SetCaptureHeight((int)Camera_GetCaptureHeight());
  return APPFLOW_CFG.Save();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD UI_CAMERAMONITOR::Camera_GetCaptureWidth()
* @brief      Preferred capture width from [capture].
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_CAMERAMONITOR::Camera_GetCaptureWidth()
{
  int w = APPFLOW_CFG.GetCaptureWidth();
  if(w < 160) w = UI_CAMERAMONITOR_CAM_DEFAULT_WIDTH;
  return (XDWORD)w;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD UI_CAMERAMONITOR::Camera_GetCaptureHeight()
* @brief      Preferred capture height from [capture].
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_CAMERAMONITOR::Camera_GetCaptureHeight()
{
  int h = APPFLOW_CFG.GetCaptureHeight();
  if(h < 120) h = UI_CAMERAMONITOR_CAM_DEFAULT_HEIGHT;
  return (XDWORD)h;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD UI_CAMERAMONITOR::Camera_GetCaptureSourceWidth()
* @brief      Source capture width. With clipping, at least clip_x + clip_width.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_CAMERAMONITOR::Camera_GetCaptureSourceWidth()
{
  XDWORD w = Camera_GetCaptureWidth();

  #ifdef DIO_CAMERA_ACTIVE
  if(APPFLOW_CFG.GetCaptureClipEnable())
    {
      const int cx_i = APPFLOW_CFG.GetCaptureClipX();
      const XDWORD cx = (cx_i < 0) ? 0 : (XDWORD)cx_i;
      const XDWORD cw = (XDWORD)APPFLOW_CFG.GetCaptureClipWidth();
      if(cw && ((cx + cw) > w)) w = cx + cw;
    }
  #endif

  return w;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD UI_CAMERAMONITOR::Camera_GetCaptureSourceHeight()
* @brief      Source capture height. With clipping, at least clip_y + clip_height.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_CAMERAMONITOR::Camera_GetCaptureSourceHeight()
{
  XDWORD h = Camera_GetCaptureHeight();

  #ifdef DIO_CAMERA_ACTIVE
  if(APPFLOW_CFG.GetCaptureClipEnable())
    {
      const int cy_i = APPFLOW_CFG.GetCaptureClipY();
      const XDWORD cy = (cy_i < 0) ? 0 : (XDWORD)cy_i;
      const XDWORD ch = (XDWORD)APPFLOW_CFG.GetCaptureClipHeight();
      if(ch && ((cy + ch) > h)) h = cy + ch;
    }
  #endif

  return h;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_ApplyCaptureClipping()
* @brief      Applies [capture] clip_enable / clip_x / clip_y / clip_width / clip_height.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_ApplyCaptureClipping()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!camera) return false;

  camera->SetCaptureClippingEnabled(APPFLOW_CFG.GetCaptureClipEnable());

  const int cx_i = APPFLOW_CFG.GetCaptureClipX();
  const int cy_i = APPFLOW_CFG.GetCaptureClipY();
  const XDWORD cx = (cx_i < 0) ? 0 : (XDWORD)cx_i;
  const XDWORD cy = (cy_i < 0) ? 0 : (XDWORD)cy_i;
  camera->SetCaptureClippingRect(cx, cy,
                                  (XDWORD)APPFLOW_CFG.GetCaptureClipWidth(),
                                  (XDWORD)APPFLOW_CFG.GetCaptureClipHeight());
  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XCHAR* UI_CAMERAMONITOR::Camera_ResolutionClassLabel(XDWORD width, XDWORD height)
* @brief      SD / HD / FHD / QHD / UHD tag for a resolution.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
XCHAR* UI_CAMERAMONITOR::Camera_ResolutionClassLabel(XDWORD width, XDWORD height)
{
  const XDWORD longedge = (width > height) ? width : height;
  if(longedge >= 3840) return NL("UHD");
  if(longedge >= 2560) return NL("QHD");
  if(longedge >= 1920) return NL("FHD");
  if(longedge >= 1280) return NL("HD");
  return NL("SD");
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_FormatResolutionLabel(XDWORD width, XDWORD height, XSTRING& out)
* @brief      Formats "[1920x1080] FHD" style caption.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_FormatResolutionLabel(XDWORD width, XDWORD height, XSTRING& out)
{
  if(!width)  width  = Camera_GetCaptureWidth();
  if(!height) height = Camera_GetCaptureHeight();
  out.Format(NL("%ux%u %s"), width, height, Camera_ResolutionClassLabel(width, height));
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_CollectResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
* @brief      Resolutions for the UI combo. Native modes (_640x480); if [capture]
*             allresolutions=yes, also merges common presets (ini-only, startup).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_CollectResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
{
  resolutions.DeleteContents();
  resolutions.DeleteAll();

  XVECTOR<DIOCAMERARESOLUTION*> natives;
  if(camera && camera->IsOpen())
    {
      camera->GetNativeResolutions(natives);   // full native list from DIOCAMERA
    }

  const XDWORD min_w = 640;
  const XDWORD min_h = 480;

  for(XDWORD i = 0; i < natives.GetSize(); i++)
    {
      DIOCAMERARESOLUTION* n = natives.Get(i);
      if(!n) continue;
      if(n->GetWidth() < min_w || n->GetHeight() < min_h) continue;   // UI_CameraMonitor filter only

      bool exists = false;
      for(XDWORD j = 0; j < resolutions.GetSize(); j++)
        {
          DIOCAMERARESOLUTION* e = resolutions.Get(j);
          if(e && e->GetWidth() == n->GetWidth() && e->GetHeight() == n->GetHeight())
            {
              exists = true;
              break;
            }
        }
      if(exists) continue;

      DIOCAMERARESOLUTION* r = new DIOCAMERARESOLUTION(n->GetWidth(), n->GetHeight(), n->GetMaxFPS());
      if(r) resolutions.Add(r);
    }

  natives.DeleteContents();
  natives.DeleteAll();

  // Optional presets (ini [capture] allresolutions). Off by default: only what
  // the camera advertises. On: common sizes too (unlisted native / MF scale).
  if(APPFLOW_CFG.GetCaptureAllResolutions())
    {
      static const XDWORD presets[][2] = {
        { 640, 480 }, { 800, 600 }, { 1024, 576 }, { 1280, 720 },
        { 1600, 900 }, { 1920, 1080 }
      };
      for(XDWORD i = 0; i < (XDWORD)(sizeof(presets)/sizeof(presets[0])); i++)
        {
          const XDWORD pw = presets[i][0];
          const XDWORD ph = presets[i][1];
          if(pw < min_w || ph < min_h) continue;

          bool exists = false;
          for(XDWORD j = 0; j < resolutions.GetSize(); j++)
            {
              DIOCAMERARESOLUTION* e = resolutions.Get(j);
              if(e && e->GetWidth() == pw && e->GetHeight() == ph) { exists = true; break; }
            }
          if(exists) continue;

          DIOCAMERARESOLUTION* r = new DIOCAMERARESOLUTION(pw, ph, 0);
          if(r) resolutions.Add(r);
        }
    }
   else if(resolutions.GetSize() == 0)
    {
      // Camera closed / empty enum: keep a minimal list so chrome can render.
      static const XDWORD presets[][2] = {
        { 640, 480 }, { 800, 600 }, { 1280, 720 }, { 1920, 1080 }
      };
      for(XDWORD i = 0; i < (XDWORD)(sizeof(presets)/sizeof(presets[0])); i++)
        {
          DIOCAMERARESOLUTION* r = new DIOCAMERARESOLUTION(presets[i][0], presets[i][1], 0);
          if(r) resolutions.Add(r);
        }
    }

  // Optional ROI: expose ROI size as an extra resolution option in the UI combo.
  if(APPFLOW_CFG.GetCaptureClipEnable())
    {
      const XDWORD cw = (XDWORD)APPFLOW_CFG.GetCaptureClipWidth();
      const XDWORD ch = (XDWORD)APPFLOW_CFG.GetCaptureClipHeight();
      if(cw >= min_w && ch >= min_h)
        {
          bool exists = false;
          for(XDWORD j = 0; j < resolutions.GetSize(); j++)
            {
              DIOCAMERARESOLUTION* e = resolutions.Get(j);
              if(e && e->GetWidth() == cw && e->GetHeight() == ch) { exists = true; break; }
            }
          if(!exists)
            {
              DIOCAMERARESOLUTION* r = new DIOCAMERARESOLUTION(cw, ch, 0);
              if(r) resolutions.Add(r);
            }
        }
    }

  for(XDWORD i = 0; i + 1 < resolutions.GetSize(); i++)
    {
      for(XDWORD j = i + 1; j < resolutions.GetSize(); j++)
        {
          DIOCAMERARESOLUTION* a = resolutions.Get(i);
          DIOCAMERARESOLUTION* b = resolutions.Get(j);
          if(!a || !b) continue;
          const XQWORD pa = (XQWORD)a->GetWidth() * (XQWORD)a->GetHeight();
          const XQWORD pb = (XQWORD)b->GetWidth() * (XQWORD)b->GetHeight();
          if(pb < pa)
            {
              resolutions.Set(i, b);
              resolutions.Set(j, a);
            }
        }
    }

  return resolutions.GetSize() > 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_UpdateCaptureChrome()
* @brief      Refreshes resolution / FPS / orientation button captions.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_UpdateCaptureChrome()
{
  auto set_btn_tx = [](XCHAR* btnname, XCHAR* text) -> void
    {
      UI_ELEMENT* btn = GEN_USERINTERFACE.Element_Get(btnname, UI_ELEMENT_TYPE_BUTTON);
      if(!btn || !btn->GetComposeElements()) return;
      for(XDWORD i=0; i<btn->GetComposeElements()->GetSize(); i++)
        {
          UI_ELEMENT* child = btn->GetComposeElements()->Get(i);
          if(!child || !child->GetName() || child->GetName()->Compare(NL("tx"), true)) continue;
          UI_ELEMENT_TEXT* tx = (UI_ELEMENT_TEXT*)child;
          if(tx->GetText())
            {
              tx->GetText()->Set(text);
              GEN_USERINTERFACE.Elements_SetToRedraw(tx);
            }
        }
      GEN_USERINTERFACE.Elements_SetToRedraw(btn, true);
    };

  // Resolution caption lives on combo_cam_res (refreshed by Camera_RefreshResolutionCombo).
  if(combo_cam_res && combo_cam_res->GetText())
    {
      XSTRING reslabel;
      const XDWORD rw = camerawidth  ? camerawidth  : Camera_GetCaptureWidth();
      const XDWORD rh = cameraheight ? cameraheight : Camera_GetCaptureHeight();
      Camera_FormatResolutionLabel(rw, rh, reslabel);
      combo_cam_res->GetText()->Set(reslabel.Get());
      GEN_USERINTERFACE.Elements_SetToRedraw(combo_cam_res, true);
    }

  XSTRING fpslabel;
  fpslabel.Format(NL("%u"), Camera_GetCaptureFPS());
  set_btn_tx(NL("btn_cam_fps"), fpslabel.Get());

  XSTRING rotlabel;
  rotlabel.Format(NL("%d\u00B0"), camera_orient_ccw);
  set_btn_tx(NL("btn_cam_rot"), rotlabel.Get());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_RefreshResolutionCombo()
* @brief      Fills combo_cam_res with native modes. Arrow hidden automatically if _1 item.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_RefreshResolutionCombo()
{
  if(!combo_cam_res) return false;

  XVECTOR<DIOCAMERARESOLUTION*> modes;
  Camera_CollectResolutions(modes);

  combo_cam_res->ClearItems();

  const XDWORD cur_w = camerawidth  ? camerawidth  : Camera_GetCaptureWidth();
  const XDWORD cur_h = cameraheight ? cameraheight : Camera_GetCaptureHeight();
  int selected = -1;

  for(XDWORD i = 0; i < modes.GetSize(); i++)
    {
      DIOCAMERARESOLUTION* r = modes.Get(i);
      if(!r) continue;

      XSTRING display;
      Camera_FormatResolutionLabel(r->GetWidth(), r->GetHeight(), display);

      XSTRING value;
      value.Format(NL("%ux%u"), r->GetWidth(), r->GetHeight());
      combo_cam_res->AddItem(display, value);

      if(r->GetWidth() == cur_w && r->GetHeight() == cur_h) selected = (int)i;
    }

  if(combo_cam_res->GetLayout()) combo_cam_res->EnsureMenu(combo_cam_res->GetLayout());

  if(selected < 0 && modes.GetSize() > 0) selected = 0;

  if(selected >= 0)
    {
      UI_ELEMENT_COMBO_ITEM* item = combo_cam_res->GetItem(selected);
      if(item && combo_cam_res->GetText())
        {
          if(!item->display.IsEmpty()) combo_cam_res->GetText()->Set(item->display.Get());
           else                        combo_cam_res->GetText()->Set(item->value.Get());
        }
    }
   else if(combo_cam_res->GetText())
    {
      XSTRING reslabel;
      Camera_FormatResolutionLabel(cur_w, cur_h, reslabel);
      combo_cam_res->GetText()->Set(reslabel.Get());
    }

  GEN_USERINTERFACE.Elements_SetToRedraw(combo_cam_res, true);

  modes.DeleteContents();
  modes.DeleteAll();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_ApplyPickedResolution()
* @brief      Applies combo_cam_res selection: persist WxH and reopen camera.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_ApplyPickedResolution()
{
  if(!combo_cam_res) return false;

  if(recording)
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_DETEN_LA_GRABACION_PARA_CAMBIAR_RESOLUCION);
      Camera_RefreshResolutionCombo();
      return false;
    }

  XSTRING value;
  const int idx = combo_cam_res->GetLastAppliedIndex();
  UI_ELEMENT_COMBO_ITEM* picked = (idx >= 0) ? combo_cam_res->GetItem(idx) : NULL;
  if(picked && !picked->value.IsEmpty()) value = picked->value;
   else if(combo_cam_res->GetLastAppliedValue() && !combo_cam_res->GetLastAppliedValue()->IsEmpty())
    value = (*combo_cam_res->GetLastAppliedValue());
   else if(combo_cam_res->GetText())
    value = (*combo_cam_res->GetText());

  XDWORD w = 0;
  XDWORD h = 0;
  if(!value.UnFormat(NL("%ux%u"), &w, &h) || !w || !h)
    {
      // Display text fallback: "1920x1080 FHD"
      XSTRING head = value;
      int sp = head.Find(NL(" "), true);
      if(sp > 0) head.DeleteCharactersToEnd((XDWORD)sp);
      if(!head.UnFormat(NL("%ux%u"), &w, &h) || !w || !h)
        {
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_RESOLUCION_INVALIDA_EN_EL_COMBO);
          return false;
        }
    }

  // Compare against the live stream too _ CFG/camerawidth can already match the pick
  // after a failed reopen, and the old "same WxH" early-out left MF on the previous mode.
  XDWORD live_w = 0;
  XDWORD live_h = 0;
  if(camera && camera->IsActive() && camera->GetConfig())
    {
      live_w = camera->GetConfig()->GetWidth();
      live_h = camera->GetConfig()->GetHeight();
    }

  const bool already = (w == Camera_GetCaptureWidth() && h == Camera_GetCaptureHeight() &&
                        w == camerawidth && h == cameraheight &&
                        live_w && live_h && w == live_w && h == live_h);
  if(already)
    {
      Camera_RefreshResolutionCombo();
      return true;
    }

  APPFLOW_CFG.SetCaptureWidth((int)w);
  APPFLOW_CFG.SetCaptureHeight((int)h);
  camerawidth  = w;
  cameraheight = h;
  Camera_PersistCaptureCFG();

  XSTRING label;
  Camera_FormatResolutionLabel(w, h, label);
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_RESOLUCION_CAPTURA, label.Get());

  // Always tear down + reopen when a device is selected so MF rebinds the native mode.
  if(!cameraselectedid.IsEmpty())
    {
      Camera_Close();
      if(!Camera_OpenSelected())
        {
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_REAPERTURAR_LA_CAMARA_CON_ESA_RESOLUC);
          Camera_RefreshResolutionCombo();
          Camera_UpdateCaptureChrome();
          return false;
        }
    }
   else
    {
      Camera_RefreshResolutionCombo();
      Camera_UpdateCaptureChrome();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_CycleFPS()
* @brief      Cycles capture FPS 10_15_20_25_30_10. Persists [capture]; reopens camera if idle.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_CycleFPS()
{
  if(recording)
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_DETEN_LA_GRABACION_PARA_CAMBIAR_FPS);
      return false;
    }

  int fps = (int)Camera_GetCaptureFPS() + UI_CAMERAMONITOR_CAM_FPS_STEP;
  if(fps > UI_CAMERAMONITOR_CAM_FPS_MAX) fps = UI_CAMERAMONITOR_CAM_FPS_MIN;
  APPFLOW_CFG.SetCaptureFPS(fps);
  Camera_PersistCaptureCFG();
  Camera_UpdateCaptureChrome();

  {
    XSTRING fps_s;
    fps_s.Format(NL("%u"), Camera_GetCaptureFPS());
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_FPS_CAPTURA, fps_s.Get());
  }

  // Force re-open so MF picks the new frame rate (OpenSelected short-circuits same device).
  if(camera && camera->IsActive() && !cameraselectedid.IsEmpty())
    {
      Camera_Close();
      Camera_OpenSelected();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_CycleOrientation()
* @brief      Cycles shared capture orientation 0_90_180_270 (CCW). 0_ = landscape. Persists [capture].
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_CycleOrientation()
{
  camera_orient_ccw = (camera_orient_ccw + 90) % 360;
  cameralastseq = 0; // force reload of next frame

  APPFLOW_CFG.SetCaptureOrientCCW(camera_orient_ccw);
  Camera_PersistCaptureCFG();
  Camera_UpdateCaptureChrome();

  {
    XSTRING orient_s;
    orient_s.Format(NL("%d"), camera_orient_ccw);
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_ORIENTACION_CAPTURA_DEG_CCW, orient_s.Get());
  }
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_UpdatePreview(GRP2DCANVAS* canvas)
* @brief      Blits the latest camera frame into the camera preview area.
* @ingroup    EXAMPLES
*
* @param[in]  canvas : Destination canvas.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_UpdatePreview(GRP2DCANVAS* canvas)
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!canvas || !camera || !camera->IsActive()) return false;

  DIOCAMERAFRAME frame;
  if(!camera->GetLastFrame(frame)) return false;
  if(!frame.GetBuffer() || !frame.GetBuffer()->GetSize()) return false;
  if(frame.GetPixelFormat() != DIOCAMERA_PIXELFORMAT_RGB24) return false;
  if(!frame.GetWidth() || !frame.GetHeight()) return false;
  if(frame.GetSequence() == cameralastseq) 
    {
      // Do not reset the stall watchdog on a frozen sequence (unplug often leaves last frame).
      if(camerabmp && preview_camera)
        {
          BlitScaled(canvas, preview_camera, camerabmp, camerapreviewbmp);
        }
      return true;
    }

  cameralastseq = frame.GetSequence();
  Camera_MarkFrameAlive();

  if(!Camera_LoadFrameBitmap(frame)) return false;

  if(preview_camera)
    {
      BlitScaled(canvas, preview_camera, camerabmp, camerapreviewbmp);
    }

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::BuildRecordFileName(XPATH& outpath)
* @brief      Builds assets/videos/YYYYMMDD_HHMMSS.mp4 path.
* @ingroup    EXAMPLES
*
* @param[out] outpath : Full output path.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::BuildRecordFileName(XPATH& outpath)
{
  XDATETIME* dt = GEN_XFACTORY.CreateDateTime();
  if(!dt) return false;

  dt->Read(true);

  XSTRING name;
  name.Format(NL("%04d%02d%02d_%02d%02d%02d.mp4")
             , dt->GetYear()
             , dt->GetMonth()
             , dt->GetDay()
             , dt->GetHours()
             , dt->GetMinutes()
             , dt->GetSeconds());

  GEN_XFACTORY.DeleteDateTime(dt);

  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, outpath);
  outpath.Slash_Add();
  outpath.Add(name.Get());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_StartRecord()
* @brief      Starts recording camera frames to assets/videos with date-time filename.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_StartRecord()
{
  #if defined(DIO_CAMERA_ACTIVE) && defined(GRP_VIDEO_FILE_MP4_ACTIVE)

  if(recording) return true;
  if(!camera || !camera->IsActive()) return false;

  // Release playback handle so a stale/corrupt list entry cannot fight the encoder.
  Videos_Close();

  // Lock size from last preview / wait briefly for a frame.
  DIOCAMERAFRAME frame;
  bool           got = false;
  for(int t=0; t<50 && !got; t++)
    {
      if(camera->GetLastFrame(frame) &&
         frame.GetBuffer() && frame.GetBuffer()->GetSize() &&
         frame.GetPixelFormat() == DIOCAMERA_PIXELFORMAT_RGB24 &&
         frame.GetWidth() && frame.GetHeight())
        {
          got = true;
        }
       else
        {
          GEN_XSLEEP.MilliSeconds(20);
        }
    }

  if(!got) return false;
  if(!Camera_LoadFrameBitmap(frame)) return false;
  if(!camerabmp) return false;

  XPATH outpath;
  if(!BuildRecordFileName(outpath)) return false;

  // Encoder size must match the oriented bitmap (rotation swaps WxH).
  // H264/yuv420 requires even dimensions.
  const XDWORD enc_w = (XDWORD)camerabmp->GetWidth();
  const XDWORD enc_h = (XDWORD)camerabmp->GetHeight();
  if(!enc_w || !enc_h || (enc_w & 1u) || (enc_h & 1u))
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_RESOLUCION_DE_GRABACION_INVALIDA_SE_REQUIEREN_DI);
      return false;
    }

  GRPVIDEOFILE_PROPERTYS props;
  props.width     = enc_w;
  props.height    = enc_h;
  props.framerate = Camera_GetCaptureFPS();
  props.bitrate   = 1500000;
  props.quality   = 75;
  props.codecstr  = NL("H264");

  // Open mic before Create so AAC stream matches the live capture format.
  props.hasaudio = false;
  if(Mic_StartForRecord())
    {
      props.hasaudio        = true;
      props.audiosamplerate = (micconfig && micconfig->GetSampleRate()) ? micconfig->GetSampleRate() : GRPVIDEOFILE_DEFAULTAUDIOSAMPLERATE;
      props.audiochannels   = (micconfig && micconfig->GetChannels())   ? micconfig->GetChannels()   : GRPVIDEOFILE_DEFAULTAUDIOCHANNELS;
      props.audiobitrate    = GRPVIDEOFILE_DEFAULTAUDIOBITRATE;
      props.audiocodecstr   = NL("AAC");

      #ifdef DIO_MIC_ACTIVE
      DIOMICSAMPLE probe;
      for(int t=0; t<25; t++)
        {
          if(mic && mic->GetLastSample(probe) && probe.GetBuffer() && probe.GetBuffer()->GetSize() &&
             probe.GetSampleRate() && probe.GetChannels())
            {
              props.audiosamplerate = probe.GetSampleRate();
              props.audiochannels   = probe.GetChannels();
              if(micconfig)
                {
                  micconfig->SetSampleRate(props.audiosamplerate);
                  micconfig->SetChannels(props.audiochannels);
                }
              break;
            }
          GEN_XSLEEP.MilliSeconds(20);
        }
      #endif
    }
   else
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_MICROFONO_NO_DISPONIBLE_SE_GRABA_SOLO_VIDEO);
    }

  recordfile = GRPVIDEOFILE::CreateByExtension(outpath.Get());
  if(!recordfile)
    {
      Mic_StopForRecord();
      return false;
    }

  if(!recordfile->Create(outpath.Get(), props))
    {
      GRPVIDEOFILE::DeleteInstance(recordfile);
      recordfile = NULL;
      Mic_StopForRecord();
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_CREAR_EL_ARCHIVO_DE_GRABACION);
      return false;
    }

  // Pace MP4 frames to the tagged FPS (wall clock). Writing only on new camera sequences
  // under-fills the file when the UI loop is slower than 30 Hz _ playback runs fast.
  if(record_timer) record_timer->Reset();
  record_next_ms = 0;

  if(!recordfile->AddBitmapFrame(camerabmp))
    {
      recordfile->Close();
      GRPVIDEOFILE::DeleteInstance(recordfile);
      recordfile = NULL;
      Mic_StopForRecord();
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_ERROR_AL_ESCRIBIR_EL_PRIMER_FRAME_DE_GRABACION);
      return false;
    }

  // Drop mic pre-roll from Open/probe so AAC PTS 0 matches the first video frame.
  #ifdef DIO_MIC_ACTIVE
  if(mic) mic->ClearPendingPCM();
  #endif

  // Sidecar WAV for in-app SND playback (MP4 carries AAC for VLC/external players).
  if(props.hasaudio)
    {
      if(!MicWav_Open(outpath.Get(), props.audiosamplerate, props.audiochannels))
        {
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_CREAR_WAV_COMPANION_EL_MP4_LLEVA_AAC);
        }
    }

  recording = true;
  cameralastseq = frame.GetSequence();
  {
    XDWORD fps = Camera_GetCaptureFPS();
    if(!fps) fps = UI_CAMERAMONITOR_CAM_DEFAULT_FPS;
    record_next_ms = (XQWORD)(1000 / fps);
  }

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  // Pause motion analysis for the whole take (surveillance re-arms on StopRecord).
  if(motiondetect) motiondetect->SetEnabled(false);
  #endif

  Mic_UpdateRecord();

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[UI_CameraMonitor] Recording -> %s%s"), outpath.Get(),
                    record_from_motion ? NL(" [motion]") : NL(""));
  #else
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[UI_CameraMonitor] Recording -> %s"), outpath.Get());
  #endif
  {
    XSTRING fps_s;
    fps_s.Format(NL("%u"), Camera_GetCaptureFPS());
    if(props.hasaudio)
      {
        XSTRING rate_s;
        XSTRING ch_s;
        rate_s.Format(NL("%u"), props.audiosamplerate);
        ch_s.Format(NL("%u"), props.audiochannels);
        UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_GRABACION_INICIADA_FPS_AUDIO_HZ_CH,
                      outpath.Get(), fps_s.Get(), rate_s.Get(), ch_s.Get());
      }
     else
      {
        UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_GRABACION_INICIADA_FPS,
                      outpath.Get(), fps_s.Get());
      }
  }

  UI_UpdateTransportChrome();
  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_StopRecord()
* @brief      Stops recording and refreshes the video list.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_StopRecord()
{
  if(!recording && !recordfile && !micrecording) return true;

  // Drain live queue, stop device (pulls residual ring _ pending), drain again, then mux flush.
  Mic_UpdateRecord();
  #ifdef DIO_MIC_ACTIVE
  if(mic && mic->IsCapturing()) mic->Stop();
  #endif
  Mic_UpdateRecord();
  MicWav_Close();
  Mic_StopForRecord();

  if(recordfile)
    {
      recordfile->Close();
      GRPVIDEOFILE::DeleteInstance(recordfile);
      recordfile = NULL;
    }

  recording = false;
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  record_from_motion = false;
  #endif
  UI_UpdateTransportChrome();

  UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GREEN, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_GRABACION_FINALIZADA);
  Videos_RefreshList();

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  Camera_MotionArmSurveillance();
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_UpdateRecord()
* @brief      Appends new camera frames while recording.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_UpdateRecord()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!recording || !recordfile || !camera || !record_timer) return false;

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  // Timed clip: wall-clock duration from record_timer (also used for frame pacing).
  if(record_duration_sec > 0)
    {
      const XQWORD limit_ms = (XQWORD)record_duration_sec * 1000ULL;
      if(record_timer->GetMeasureMilliSeconds() >= limit_ms)
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[UI_CameraMonitor] Record duration %u s elapsed - stop + surveillance"),
                            record_duration_sec);
          Camera_StopRecord();
          return true;
        }
    }
  #endif

  XDWORD fps = Camera_GetCaptureFPS();
  if(!fps) fps = UI_CAMERAMONITOR_CAM_DEFAULT_FPS;
  const XDWORD period = 1000 / fps;
  if(!period) return false;

  // Refresh camerabmp whenever the capture thread published a newer sequence.
  DIOCAMERAFRAME frame;
  if(camera->GetLastFrame(frame) &&
     frame.GetBuffer() && frame.GetBuffer()->GetSize() &&
     frame.GetPixelFormat() == DIOCAMERA_PIXELFORMAT_RGB24 &&
     frame.GetWidth() && frame.GetHeight() &&
     frame.GetSequence() != cameralastseq)
    {
      if(Camera_LoadFrameBitmap(frame)) cameralastseq = frame.GetSequence();
    }

  // Drain mic PCM every tick (independent of video slot pacing).
  Mic_UpdateRecord();

  if(!camerabmp) return false;

  // At most one encoded frame per UI tick. Catching up dozens of 1080p H264
  // frames on the main thread freezes preview (0 FPS) and leaves corrupt MP4s.
  XQWORD now = record_timer->GetMeasureMilliSeconds();
  if(record_next_ms > now) return true;

  if(!recordfile->AddBitmapFrame(camerabmp))
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_ERROR_AL_GRABAR_FRAME_SE_DETIENE_LA_GRABACION);
      Camera_StopRecord();
      return false;
    }

  // Advance media clock; if we are still behind, skip slots (drop) instead of encoding a backlog.
  record_next_ms += period;
  while(record_next_ms <= now) record_next_ms += period;

  return true;

  #else

  return false;

  #endif
}


#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_MotionCreate()
* @brief      Allocates the optional motion detector (camera package, app-owned).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_MotionCreate()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(motiondetect) return true;
  motiondetect = GEN_NEW DIOCAMERAMOTIONDETECT();
  return (motiondetect != NULL);

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_MotionDestroy()
* @brief      Releases the motion detector.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_MotionDestroy()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(motiondetect)
    {
      GEN_DELETE motiondetect;
      motiondetect = NULL;
    }

  return true;

  #else

  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_MotionApplyCFG()
* @brief      Pushes [motion] INI settings into the detector and record duration policy.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_MotionApplyCFG()
{
  #ifdef DIO_CAMERA_ACTIVE

  record_duration_sec = (XDWORD)APPFLOW_CFG.GetMotionRecordDurationSec();

  if(!motiondetect) return false;

  motiondetect->SetAnalysisIntervalMs((XDWORD)APPFLOW_CFG.GetMotionIntervalMs());
  motiondetect->SetDownscaleMaxWidth((XDWORD)APPFLOW_CFG.GetMotionDownscaleWidth());
  motiondetect->SetSensitivity((XBYTE)APPFLOW_CFG.GetMotionSensitivity());
  motiondetect->SetMinChangedRatio(APPFLOW_CFG.GetMotionMinChanged());
  motiondetect->SetCooldownMs((XDWORD)APPFLOW_CFG.GetMotionCooldownMs());
  motiondetect->SetStartupIgnoreMs((XDWORD)APPFLOW_CFG.GetMotionStartupIgnoreMs());

  if(!recording) Camera_MotionArmSurveillance();
   else          motiondetect->SetEnabled(false);

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_MotionArmSurveillance()
* @brief      Enables detection when CFG says so and camera is live (not while recording).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_MotionArmSurveillance()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!motiondetect) return false;
  if(recording) 
    {
      motiondetect->SetEnabled(false);
      return false;
    }

  const bool arm = APPFLOW_CFG.GetMotionEnable() && camera && camera->IsActive();
  motiondetect->Reset();
  motiondetect->SetEnabled(arm);

  if(arm)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[UI_CameraMonitor] Motion surveillance armed"));
    }

  return arm;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Camera_MotionUpdate()
* @brief      Feeds the latest camera frame into the detector; starts record on trigger.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Camera_MotionUpdate()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(recording) return false;
  if(!motiondetect || !motiondetect->GetEnabled()) return false;
  if(!camera || !camera->IsActive()) return false;

  DIOCAMERAFRAME frame;
  if(!camera->GetLastFrame(frame)) return false;
  if(!frame.GetBuffer() || !frame.GetBuffer()->GetSize()) return false;
  if(frame.GetPixelFormat() != DIOCAMERA_PIXELFORMAT_RGB24) return false;
  if(frame.GetSequence() == cameralastseq) return false;

  if(!motiondetect->ProcessFrame(frame)) return false;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_PURPLE, NL("[UI_CameraMonitor] Motion detected (score=%.3f)"),
                    motiondetect->GetLastMotionScore());

  {
    XSTRING dia;
    XSTRING fecha;
    XSTRING hora;
    XDATETIME* dt = GEN_XFACTORY.CreateDateTime();
    if(dt)
      {
        dt->Read(true);
        dt->GetDayOfWeekString(dia);
        fecha.Format(NL("%02d/%02d/%04d"), dt->GetDay(), dt->GetMonth(), dt->GetYear());
        hora.Format(NL("%02d:%02d:%02d"), dt->GetHours(), dt->GetMinutes(), dt->GetSeconds());
        GEN_XFACTORY.DeleteDateTime(dt);
      }
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_MOVIMIENTO_DETECTADO,
                  dia.Get(), fecha.Get(), hora.Get());
  }

  if(!APPFLOW_CFG.GetMotionRecordOnDetect()) return true;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_PURPLE, NL("[UI_CameraMonitor] Motion record_on_detect - start record"));

  record_from_motion = true;
  if(!Camera_StartRecord())
    {
      record_from_motion = false;
      Camera_MotionArmSurveillance();
      return false;
    }

  return true;

  #else

  return false;

  #endif
}

#endif // DIO_CAMERA_MOTIONDETECT_ACTIVE


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Mic_StartForRecord()
* @brief      Opens default capture mic for the current recording take.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Mic_StartForRecord()
{
  #ifdef DIO_MIC_ACTIVE

  Mic_StopForRecord();

  micconfig = GEN_NEW DIOMICCONFIG();
  if(!micconfig) return false;

  micconfig->SetSampleRate(GRPVIDEOFILE_DEFAULTAUDIOSAMPLERATE);
  micconfig->SetChannels(GRPVIDEOFILE_DEFAULTAUDIOCHANNELS);
  micconfig->SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);

  #ifdef WINDOWS
  micconfig->SetType(DIOMIC_TYPE_WINDOWS);
  #elif defined(LINUX)
  micconfig->SetType(DIOMIC_TYPE_LINUX);
  #elif defined(ANDROID)
  micconfig->SetType(DIOMIC_TYPE_ANDROID);
  #endif

  mic = GEN_DIOFACTORY.CreateMic(micconfig);
  if(!mic)
    {
      GEN_DELETE micconfig;
      micconfig = NULL;
      return false;
    }

  mic->SetConfig(micconfig);

  if(!mic->Ini() || !mic->Open() || !mic->Start())
    {
      Mic_StopForRecord();
      return false;
    }

  miclastseq   = 0;
  micrecording = true;
  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Mic_StopForRecord()
* @brief      Stops and releases the recording mic.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Mic_StopForRecord()
{
  #ifdef DIO_MIC_ACTIVE

  if(mic)
    {
      // Stop may already have been called by Camera_StopRecord (to drain residual PCM).
      if(mic->IsCapturing()) mic->Stop();
      mic->Close();
      mic->End();
      GEN_DIOFACTORY.DeleteMic(mic);
      mic = NULL;
    }

  if(micconfig)
    {
      GEN_DELETE micconfig;
      micconfig = NULL;
    }

  miclastseq   = 0;
  micrecording = false;
  return true;

  #else

  mic          = NULL;
  micconfig    = NULL;
  miclastseq   = 0;
  micrecording = false;
  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Mic_UpdateRecord()
* @brief      Pushes new mic PCM into the open MP4 (dedup by sample sequence).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Mic_UpdateRecord()
{
  #ifdef DIO_MIC_ACTIVE

  if(!micrecording || !mic || !recordfile) return false;
  if(!recordfile->GetPropertys() || !recordfile->GetPropertys()->hasaudio) return false;

  XBUFFER pcm;
  XDWORD  samplerate = 0;
  XDWORD  channels   = 0;
  XDWORD  nsamples   = 0;

  if(!mic->TakePendingPCM(pcm, samplerate, channels, nsamples)) return false;
  if(!pcm.GetSize() || !nsamples || !samplerate || !channels) return true;

  MicWav_WritePCM(pcm.Get(), pcm.GetSize());

  if(!recordfile->AddAudioSamples(pcm.Get(), pcm.GetSize(), nsamples, samplerate, channels))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_PURPLE, NL("[UI_CameraMonitor] AddAudioSamples rejected (%u Hz %uch, %u samples)."), samplerate, channels, nsamples);
      return false;
    }

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::MicWav_Open(XCHAR* mp4path, XDWORD samplerate, XDWORD channels)
* @brief      Creates a PCM WAV sidecar next to the MP4 (same stem).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::MicWav_Open(XCHAR* mp4path, XDWORD samplerate, XDWORD channels)
{
  MicWav_Close();

  if(!mp4path || !samplerate || !channels) return false;

  micwavpath = mp4path;
  micwavpath.DeleteExt();
  micwavpath.Add(NL(".wav"));

  micwavfile = GEN_XFACTORY.Create_File();
  if(!micwavfile) return false;

  // Create() fails if the file already exists _ erase a stale companion first.
  if(micwavfile->Exist(micwavpath.Get())) micwavfile->Erase(micwavpath.Get());

  if(!micwavfile->Create(micwavpath.Get()))
    {
      GEN_XFACTORY.Delete_File(micwavfile);
      micwavfile = NULL;
      return false;
    }

  micwavdatasize   = 0;
  micwavsamplerate = samplerate;
  micwavchannels   = channels;

  // Placeholder RIFF/WAVE header; sizes patched in MicWav_Close.
  XBYTE hdr[44];
  memset(hdr, 0, sizeof(hdr));
  memcpy(hdr + 0,  "RIFF", 4);
  memcpy(hdr + 8,  "WAVE", 4);
  memcpy(hdr + 12, "fmt ", 4);
  XDWORD fmtlen = 16;
  XWORD  fmt    = 1; // PCM
  XWORD  ch     = (XWORD)channels;
  XDWORD rate   = samplerate;
  XWORD  bps    = 16;
  XWORD  align  = (XWORD)(ch * (bps / 8));
  XDWORD byterate = rate * align;
  memcpy(hdr + 16, &fmtlen, 4);
  memcpy(hdr + 20, &fmt, 2);
  memcpy(hdr + 22, &ch, 2);
  memcpy(hdr + 24, &rate, 4);
  memcpy(hdr + 28, &byterate, 4);
  memcpy(hdr + 32, &align, 2);
  memcpy(hdr + 34, &bps, 2);
  memcpy(hdr + 36, "data", 4);

  if(!micwavfile->Write(hdr, sizeof(hdr)))
    {
      MicWav_Close();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::MicWav_WritePCM(XBYTE* pcm, XDWORD nbytes)
* @brief      Appends interleaved S16LE PCM to the open sidecar WAV.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::MicWav_WritePCM(XBYTE* pcm, XDWORD nbytes)
{
  if(!micwavfile || !pcm || !nbytes) return false;
  if(!micwavfile->Write(pcm, nbytes)) return false;
  micwavdatasize += nbytes;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::MicWav_Close()
* @brief      Patches RIFF/data sizes and closes the sidecar WAV.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::MicWav_Close()
{
  if(micwavfile)
    {
      if(micwavdatasize)
        {
          XDWORD riffsize = 36 + micwavdatasize;
          micwavfile->SetPosition(4);
          micwavfile->Write((XBYTE*)&riffsize, 4);
          micwavfile->SetPosition(40);
          micwavfile->Write((XBYTE*)&micwavdatasize, 4);
        }

      micwavfile->Close();
      GEN_XFACTORY.Delete_File(micwavfile);
      micwavfile = NULL;
    }

  micwavdatasize   = 0;
  micwavsamplerate = 0;
  micwavchannels   = 0;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR::SetPlaybackAudioMode(UI_CAMERAMONITOR_PLAYAUDIO_MODE mode)
* @brief      Selects WAV companion vs MP4 AAC decode (software only; applied on next Open).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR::SetPlaybackAudioMode(UI_CAMERAMONITOR_PLAYAUDIO_MODE mode)
{
  playaudio_mode = mode;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR_PLAYAUDIO_MODE UI_CAMERAMONITOR::GetPlaybackAudioMode()
* @brief      Current playback audio mode.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR_PLAYAUDIO_MODE UI_CAMERAMONITOR::GetPlaybackAudioMode()
{
  return playaudio_mode;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_WriteTempWav(XBYTE* pcm, XDWORD nbytes, XDWORD samplerate, XDWORD channels, XDWORD startsample)
* @brief      Writes interleaved S16LE from startsample into playwav_temp as a playable WAV.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_WriteTempWav(XBYTE* pcm, XDWORD nbytes, XDWORD samplerate, XDWORD channels, XDWORD startsample)
{
  if(!pcm || !nbytes || !samplerate || !channels) return false;

  const XDWORD bpsframe = channels * (XDWORD)sizeof(XWORD);
  XDWORD       skip     = startsample * bpsframe;
  if(skip >= nbytes) return false;

  XBYTE*  src  = pcm + skip;
  XDWORD  size = nbytes - skip;

  if(playwav_temp.IsEmpty()) return false;

  XFILE* file = GEN_XFACTORY.Create_File();
  if(!file) return false;

  if(file->Exist(playwav_temp.Get())) file->Erase(playwav_temp.Get());
  if(!file->Create(playwav_temp.Get()))
    {
      GEN_XFACTORY.Delete_File(file);
      return false;
    }

  XBYTE hdr[44];
  memset(hdr, 0, sizeof(hdr));
  memcpy(hdr + 0,  "RIFF", 4);
  memcpy(hdr + 8,  "WAVE", 4);
  memcpy(hdr + 12, "fmt ", 4);
  XDWORD fmtlen   = 16;
  XWORD  fmt      = 1;
  XWORD  ch       = (XWORD)channels;
  XDWORD rate     = samplerate;
  XWORD  bps      = 16;
  XWORD  align    = (XWORD)(ch * (bps / 8));
  XDWORD byterate = rate * align;
  XDWORD riffsize = 36 + size;
  memcpy(hdr + 16, &fmtlen, 4);
  memcpy(hdr + 20, &fmt, 2);
  memcpy(hdr + 22, &ch, 2);
  memcpy(hdr + 24, &rate, 4);
  memcpy(hdr + 28, &byterate, 4);
  memcpy(hdr + 32, &align, 2);
  memcpy(hdr + 34, &bps, 2);
  memcpy(hdr + 36, "data", 4);
  memcpy(hdr + 4,  &riffsize, 4);
  memcpy(hdr + 40, &size, 4);

  bool ok = file->Write(hdr, sizeof(hdr)) && file->Write(src, size);
  file->Close();
  GEN_XFACTORY.Delete_File(file);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_PrepareFromPCM(XDWORD startsample)
* @brief      Rebuilds the playable WAV/OpenAL item from decoded PCM at startsample (MP4 mode sync).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_PrepareFromPCM(XDWORD startsample)
{
  #ifdef SND_ACTIVE
  if(playaudio)
    {
      // Sound_Stop only queues the play-thread stop; wait before freeing the item.
      GEN_SNDFACTORY.Sound_Stop(playaudio);
      {
        SNDITEM_STATUS st = playaudio->GetStatus();
        if(st == SNDITEM_STATUS_PLAY || st == SNDITEM_STATUS_PAUSE || st == SNDITEM_STATUS_STOP)
          {
            GEN_SNDFACTORY.Sound_WaitToEnd(playaudio, 500);
          }
      }
      XVECTOR<SNDITEM*>* items = GEN_SNDFACTORY.GetItems();
      if(items) items->Delete(playaudio);
      GEN_DELETE playaudio;
      playaudio = NULL;
    }
  #endif

  if(!playpcm.GetSize() || !playpcm_rate || !playpcm_channels) return false;
  if(!PlaybackAudio_WriteTempWav(playpcm.Get(), playpcm.GetSize(), playpcm_rate, playpcm_channels, startsample))
    {
      return false;
    }

  playwavpath   = playwav_temp;
  playwav_istemp = true;

  #ifdef SND_ACTIVE
  if(GEN_SNDFACTORY.IsSoundActive())
    {
      playaudio = GEN_SNDFACTORY.CreateItem(playwavpath.Get());
    }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_Open(XCHAR* mp4path)
* @brief      Prepares playback audio for the selected take (WAV companion or MP4 AAC, per mode).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_Open(XCHAR* mp4path)
{
  PlaybackAudio_Close();

  if(!mp4path) return false;

  if(playaudio_mode == UI_CAMERAMONITOR_PLAYAUDIO_MODE_MP4)
    {
      GRPVIDEOFILE* vf = GRPVIDEOFILE::CreateByExtension(mp4path);
      if(!vf) return false;

      bool ok = false;
      if(vf->Open(mp4path))
        {
          ok = vf->DecodeAudioPCM(playpcm, playpcm_rate, playpcm_channels);
          vf->Close();
        }
      GRPVIDEOFILE::DeleteInstance(vf);

      if(!ok || !playpcm.GetSize())
        {
          playpcm.Delete();
          playpcm_rate = playpcm_channels = 0;
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_MP4_SIN_AUDIO_DECODIFICABLE_SE_INTENTA_WAV_COMPA);
          // Fall through to WAV companion.
        }
       else
        {
          playwav_temp = mp4path;
          playwav_temp.DeleteExt();
          playwav_temp.Add(NL(".play.wav"));

          if(!PlaybackAudio_PrepareFromPCM(0))
            {
              playpcm.Delete();
              playpcm_rate = playpcm_channels = 0;
              return false;
            }

          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_AUDIO_DESDE_MP4_AAC_PCM);
          return true;
        }
    }

  // Default / fallback: companion .wav next to the MP4.
  playwavpath = mp4path;
  playwavpath.DeleteExt();
  playwavpath.Add(NL(".wav"));
  playwav_istemp = false;

  XFILE* probe = GEN_XFACTORY.Create_File();
  if(!probe) return false;
  bool exists = probe->Exist(playwavpath.Get());
  GEN_XFACTORY.Delete_File(probe);
  if(!exists)
    {
      playwavpath.Empty();
      return false;
    }

  #ifdef SND_ACTIVE
  if(GEN_SNDFACTORY.IsSoundActive())
    {
      playaudio = GEN_SNDFACTORY.CreateItem(playwavpath.Get());
      if(!playaudio)
        {
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_OPENAL_NO_CARGO_EL_WAV_SE_USARA_WINMM);
        }
    }
   else
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_OPENAL_INACTIVO_AUDIO_VIA_WINMM);
    }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_Close()
* @brief      Stops and drops the current playback audio item.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_Close()
{
  PlaybackAudio_Stop();

  #ifdef SND_ACTIVE
  if(playaudio)
    {
      // Sound_Stop is async; wait so the play thread releases the item before delete.
      {
        SNDITEM_STATUS st = playaudio->GetStatus();
        if(st == SNDITEM_STATUS_PLAY || st == SNDITEM_STATUS_PAUSE || st == SNDITEM_STATUS_STOP)
          {
            GEN_SNDFACTORY.Sound_WaitToEnd(playaudio, 500);
          }
      }
      XVECTOR<SNDITEM*>* items = GEN_SNDFACTORY.GetItems();
      if(items) items->Delete(playaudio);

      GEN_DELETE playaudio;
      playaudio = NULL;
    }
  #else
  playaudio = NULL;
  #endif

  if(playwav_istemp && !playwav_temp.IsEmpty())
    {
      XFILE* f = GEN_XFACTORY.Create_File();
      if(f)
        {
          if(f->Exist(playwav_temp.Get())) f->Erase(playwav_temp.Get());
          GEN_XFACTORY.Delete_File(f);
        }
    }

  playwavpath.Empty();
  playwav_temp.Empty();
  playwav_istemp       = false;
  playpcm.Delete();
  playpcm_rate         = 0;
  playpcm_channels     = 0;
  playaudio_lastvstate = UI_ELEMENT_VIDEO_STATE_STOP;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_Play()
* @brief      Starts companion audio (from the beginning).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_Play()
{
  PlaybackAudio_Stop();

  // MP4 mode: rebuild WAV from the current video frame so audio starts in sync with the picture.
  if(playaudio_mode == UI_CAMERAMONITOR_PLAYAUDIO_MODE_MP4 && playpcm.GetSize() && preview_playback)
    {
      XDWORD fps = preview_playback->GetFrameRate();
      if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;
      XDWORD startsample = 0;
      if(playpcm_rate && fps)
        {
          startsample = (XDWORD)(((XQWORD)preview_playback->GetFrame() * (XQWORD)playpcm_rate) / (XQWORD)fps);
        }
      if(!PlaybackAudio_PrepareFromPCM(startsample)) return false;
    }

  #ifdef SND_ACTIVE
  if(playaudio)
    {
      GEN_SNDFACTORY.Sound_SetVolume(playaudio, 100);
      if(GEN_SNDFACTORY.Sound_Play(playaudio))
        {
          playwav_winmm = false;
          return true;
        }
    }
  #endif

  #ifdef WINDOWS
  // WinMM: reliable PCM WAV playback when OpenAL is down or rejects the file.
  if(!playwavpath.IsEmpty())
    {
      if(PlaySoundW(playwavpath.Get(), NULL, SND_ASYNC | SND_FILENAME | SND_NODEFAULT))
        {
          playwav_winmm = true;
          return true;
        }
    }
  #endif

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_Pause()
* @brief      Pauses companion audio.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_Pause()
{
  #ifdef SND_ACTIVE
  if(playaudio && !playwav_winmm) return GEN_SNDFACTORY.Sound_Pause(playaudio);
  #endif

  // WinMM has no pause _ stop; Play will restart from the beginning.
  return PlaybackAudio_Stop();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::PlaybackAudio_Stop()
* @brief      Stops companion audio.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::PlaybackAudio_Stop()
{
  #ifdef SND_ACTIVE
  if(playaudio) GEN_SNDFACTORY.Sound_Stop(playaudio);
  #endif

  #ifdef WINDOWS
  if(playwav_winmm)
    {
      PlaySoundW(NULL, NULL, 0);
      playwav_winmm = false;
    }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR_RECMETA* UI_CAMERAMONITOR::Videos_GetMeta(XDWORD index)
* @brief      Returns cached list/overlay meta for a recordings row.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR_RECMETA* UI_CAMERAMONITOR::Videos_GetMeta(XDWORD index)
{
  if(index >= videometa.GetSize()) return NULL;
  return videometa.Get(index);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_CacheFileMeta(XDWORD index, XCHAR* filename)
* @brief      Fills/caches fecha, dia, hora, size, dur and overlay when-label for one file.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_CacheFileMeta(XDWORD index, XCHAR* filename)
{
  while(videometa.GetSize() <= index)
    {
      UI_CAMERAMONITOR_RECMETA* slot = GEN_NEW UI_CAMERAMONITOR_RECMETA();
      if(!slot) return false;
      videometa.Add(slot);
    }

  UI_CAMERAMONITOR_RECMETA* meta = videometa.Get(index);
  if(!meta) return false;
  meta->Clear();
  if(!filename || !(*filename)) return false;

  ParseVideoFileMeta(filename, meta->fecha, meta->dia, meta->hora, meta->size);
  Videos_ProbeDurationLabel(filename, meta->dur);

  const bool have_dia   = (meta->dia.Compare(NL("--"), true) != 0);
  const bool have_fecha = (meta->fecha.Compare(NL("--/--/----"), true) != 0);
  if(have_dia && have_fecha)
        meta->when.Format(NL("%s %s - %s"), meta->dia.Get(), meta->fecha.Get(), meta->hora.Get());
   else if(have_fecha)
        meta->when.Format(NL("%s - %s"), meta->fecha.Get(), meta->hora.Get());
   else meta->when = NL("-- - --/--/---- - --:--:--");

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_RefreshLocalizedMeta()
* @brief      Rebuilds cached day-of-week / when labels after GEN language change (GEN_TL).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_RefreshLocalizedMeta()
{
  const XDWORD n = videofiles.GetSize();
  for(XDWORD i=0; i<n; i++)
    {
      XSTRING* name = videofiles.Get(i);
      UI_CAMERAMONITOR_RECMETA* meta = Videos_GetMeta(i);
      if(!name || !meta) continue;

      XSTRING fecha;
      XSTRING dia;
      XSTRING hora;
      XSTRING size;
      ParseVideoFileMeta(name->Get(), fecha, dia, hora, size);

      // Keep size/dur from the existing cache; only language-dependent fields change.
      meta->dia = dia;
      if(fecha.Compare(NL("--/--/----"), true) != 0) meta->fecha = fecha;
      if(hora.Compare(NL("--:--:--"), true) != 0)   meta->hora  = hora;

      const bool have_dia   = (meta->dia.Compare(NL("--"), true) != 0);
      const bool have_fecha = (meta->fecha.Compare(NL("--/--/----"), true) != 0);
      if(have_dia && have_fecha)
            meta->when.Format(NL("%s %s - %s"), meta->dia.Get(), meta->fecha.Get(), meta->hora.Get());
       else if(have_fecha)
            meta->when.Format(NL("%s - %s"), meta->fecha.Get(), meta->hora.Get());
       else meta->when = NL("-- - --/--/---- - --:--:--");
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_ProbeDurationLabel(XCHAR* filename, XSTRING& out)
* @brief      Probes container metadata for MM:SS duration without decoding frames.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_ProbeDurationLabel(XCHAR* filename, XSTRING& out)
{
  out = NL("--:--");
  if(!filename || !(*filename)) return false;

  XPATH xpath;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, xpath);
  xpath.Slash_Add();
  xpath.Add(filename);

  GRPVIDEOFILE_PROPERTYS props;
  if(!GRPVIDEOFILE::ProbePropertys(xpath.Get(), props)) return false;

  FormatTimeMMSS(props.nframes ? (props.nframes - 1) : 0, props.framerate, out);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_SetCachedDuration(XDWORD index, XDWORD nframes, XDWORD fps)
* @brief      Stores a formatted duration for a recordings-list row.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_SetCachedDuration(XDWORD index, XDWORD nframes, XDWORD fps)
{
  while(videometa.GetSize() <= index)
    {
      UI_CAMERAMONITOR_RECMETA* slot = GEN_NEW UI_CAMERAMONITOR_RECMETA();
      if(!slot) return false;
      videometa.Add(slot);
    }

  UI_CAMERAMONITOR_RECMETA* meta = videometa.Get(index);
  if(!meta) return false;

  if(!nframes)
    {
      meta->dur = NL("--:--");
      return false;
    }

  FormatTimeMMSS(nframes - 1, fps, meta->dur);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_RefreshList()
* @brief      Scans assets/videos for AVI/MP4 and fills the combo.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_RefreshList()
{
  Videos_Close();

  videofiles.DeleteContents();
  videofiles.DeleteAll();
  videometa.DeleteContents();
  videometa.DeleteAll();
  videoselected = 0;

  if(combo_videos)
    {
      combo_videos->ClearItems();
    }

  XPATH dirpath;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, dirpath);

  XDIR* xdir = GEN_XFACTORY.Create_Dir();
  if(!xdir) return false;

  XDIRELEMENT element;
  bool        found = xdir->FirstSearch(dirpath, NL("*.*"), &element);

  while(found)
    {
      if(element.GetType() != XDIRELEMENTTYPE_FILE) 
        {
          found = xdir->NextSearch(&element);
          continue;
        }

      XPATH* name = element.GetNameFile();
      if(name && !name->IsEmpty())
        {
          XSTRING ext;
          if(name->GetExt(ext))
            {
              if(!ext.Compare(NL(".avi"), true) || !ext.Compare(NL("avi"), true) ||
                 !ext.Compare(NL(".mp4"), true) || !ext.Compare(NL("mp4"), true) ||
                 !ext.Compare(NL(".m4v"), true) || !ext.Compare(NL("m4v"), true))
                {
                  XSTRING* entry = GEN_NEW XSTRING();
                  if(entry)
                    {
                      entry->Set(name->Get());
                      videofiles.Add(entry);

                      if(combo_videos)
                        {
                          combo_videos->AddItem((*entry), (*entry));
                        }
                    }
                }
            }
        }

      found = xdir->NextSearch(&element);
    }

  GEN_XFACTORY.Delete_Dir(xdir);

  // Newest first (YYYYMMDD_HHMMSS names sort lexicographically).
  for(XDWORD i = 0; i + 1 < videofiles.GetSize(); i++)
    {
      for(XDWORD j = i + 1; j < videofiles.GetSize(); j++)
        {
          XSTRING* a = videofiles.Get(i);
          XSTRING* b = videofiles.Get(j);
          if(!a || !b) continue;
          if(b->Compare(a->Get(), true) > 0)
            {
              videofiles.Set(i, b);
              videofiles.Set(j, a);
            }
        }
    }

  if(combo_videos)
    {
      combo_videos->ClearItems();
      for(XDWORD i = 0; i < videofiles.GetSize(); i++)
        {
          XSTRING* entry = videofiles.Get(i);
          if(entry) combo_videos->AddItem((*entry), (*entry));
        }
      if(videofiles.GetSize() > 0 && combo_videos->GetText())
        {
          combo_videos->GetText()->Set(videofiles.Get(0)->Get());
        }
    }

  // Cache fecha/dia/hora/size/dur/when once per file (list + play overlay reuse it).
  for(XDWORD i = 0; i < videofiles.GetSize(); i++)
    {
      XSTRING* name = videofiles.Get(i);
      if(name) Videos_CacheFileMeta(i, name->Get());
    }

  UI_UpdateRecordingsRows();

  // Selected row must show its first frame in REPRODUCCION while idle (not only after a click).
  // Skip corrupt entries quietly (avoid spamming "Error al abrir" for every bad leftover MP4).
  bool opened = false;
  for(XDWORD i = 0; i < videofiles.GetSize(); i++)
    {
      XSTRING* name = videofiles.Get(i);
      if(!name || name->IsEmpty() || !preview_playback) continue;

      XPATH xpath;
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, xpath);
      xpath.Slash_Add();
      xpath.Add(name->Get());

      if(!preview_playback->Open(xpath.Get()))
        {
          preview_playback->Close();
          continue;
        }

      // Idle preview used to skip companion audio; first Play then had nothing to play
      // until the user opened another take (which calls Videos_OpenIndex _ PlaybackAudio_Open).
      if(PlaybackAudio_Open(xpath.Get()))
            UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_AUDIO_COMPANION_LISTO_WAV);
       else UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GRAY, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_SIN_WAV_COMPANION_SOLO_VIDEO_TOMA_ANTIGUA);

      videoselected = i;
      if(combo_videos && combo_videos->GetText()) combo_videos->GetText()->Set(name->Get());
      {
        XDWORD nframes = preview_playback->GetNFrames();
        XDWORD fps     = preview_playback->GetFrameRate();
        if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;
        Videos_SetCachedDuration(i, nframes, fps);
      }
      UI_ApplyRecordingsSelectionChrome();
      UI_UpdateRecordingsRows();
      UI_UpdateTimeline();
      UI_UpdatePreviewOverlays();
      opened = true;
      break;
    }
  if(!opened && preview_playback)
    {
      GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_OpenSelected()
* @brief      Opens the video selected in the combo for playback.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_OpenSelected()
{
  return Videos_OpenIndex(videoselected);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_OpenIndex(XDWORD index)
* @brief      Opens a recordings-list entry by index.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_OpenIndex(XDWORD index)
{
  Videos_Close();

  if(index >= videofiles.GetSize() || !videofiles.Get(index)) return false;

  videoselected = index;
  UI_ApplyRecordingsSelectionChrome();
  XSTRING* name = videofiles.Get(index);
  if(!name || name->IsEmpty()) return false;

  if(combo_videos && combo_videos->GetText()) combo_videos->GetText()->Set(name->Get());

  XPATH xpath;
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, xpath);
  xpath.Slash_Add();
  xpath.Add(name->Get());

  if(!preview_playback)
    {
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_PLAY_PREVIEW_NO_DISPONIBLE);
      UI_UpdateRecordingsRows();
      return false;
    }

  if(!preview_playback->Open(xpath.Get()))
    {
            UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_ERROR_AL_ABRIR, xpath.Get());
      UI_UpdateRecordingsRows();
      return false;
    }

  if(PlaybackAudio_Open(xpath.Get()))
        UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_AUDIO_COMPANION_LISTO_WAV);
   else UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GRAY, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_SIN_WAV_COMPANION_SOLO_VIDEO_TOMA_ANTIGUA);

  playaudio_lastvstate = preview_playback->GetState();

  XDWORD nframes = preview_playback->GetNFrames();
  XDWORD fps     = preview_playback->GetFrameRate();
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;

  Videos_SetCachedDuration(index, nframes, fps);

  UI_UpdateRecordingsRows();
  UI_UpdateTimeline();
  UI_UpdatePreviewOverlays();

  if(!nframes)
    {
            UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_VIDEO_SIN_FOTOGRAMAS, name->Get());
      return false;
    }

  if(!preview_playback->GetFrameBitmap())
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_LEER_EL_PRIMER_FOTOGRAMA, name->Get());
   else
    {
      GRPBITMAP* fb = preview_playback->GetFrameBitmap();
      Preview_FitElementToSource(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h,
                                 fb->GetWidth(), fb->GetHeight());
    }

  UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_SELECCIONADO_2, name->Get());

  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_Close()
* @brief      Closes the playback video.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_Close()
{
  PlaybackAudio_Close();

  if(preview_playback) preview_playback->Close();

  play_img_x = play_img_y = play_img_w = play_img_h = 0.0;
  if(preview_playback && play_slot_w > 0.0)
    {
      Preview_RestoreSlot(preview_playback, play_slot_x, play_slot_y, play_slot_w, play_slot_h);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_UpdatePlayback(GRP2DCANVAS* canvas)
* @brief      Syncs playback overlay rect / timeline after UI_ELEMENT_VIDEO drew.
* @ingroup    EXAMPLES
*
* @param[in]  canvas : Destination canvas (unused; draw is owned by the element).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_UpdatePlayback(GRP2DCANVAS* canvas)
{
  (void)canvas;

  if(!preview_playback) return false;

  // Sync app overlay rect after the skin drew / advanced the element.
  // Timeline is owned by DrawFrame (M2: avoid a second UI_UpdateTimeline pass).
  // H4: do not force dirty here _ Draw_Video keeps PLAY dirty; STOP/PAUSE stay clean.
  // Alpha overlays gate on DrewThisFrame so they only paint when the plate was refreshed.
  preview_playback->GetBlitRect(play_img_x, play_img_y, play_img_w, play_img_h);

  // Edge-trigger only: polling STOP every frame was fine for idle, but keep it explicit.
  UI_ELEMENT_VIDEO_STATE vstate = preview_playback->GetState();
  if(vstate == UI_ELEMENT_VIDEO_STATE_STOP && playaudio_lastvstate != UI_ELEMENT_VIDEO_STATE_STOP)
    {
      PlaybackAudio_Stop();
    }
  playaudio_lastvstate = vstate;

  return preview_playback->IsOpen();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_SelectRelative(int delta)
* @brief      Moves selection in the recordings list and opens it.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_SelectRelative(int delta)
{
  if(!videofiles.GetSize()) return false;

  int next = (int)videoselected + delta;
  if(next < 0) next = 0;
  if(next >= (int)videofiles.GetSize()) next = (int)videofiles.GetSize() - 1;

  return Videos_OpenIndex((XDWORD)next);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_Play()
* @brief      Starts or resumes playback.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_Play()
{
  if(!preview_playback || !preview_playback->IsOpen())
    {
      if(!Videos_OpenSelected()) return false;
    }
   else if(!playpcm.GetSize() && playwavpath.IsEmpty())
    {
      // Video may already be open from list idle-preview without audio prepared.
      if(videoselected < videofiles.GetSize() && videofiles.Get(videoselected))
        {
          XPATH xpath;
          GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, xpath);
          xpath.Slash_Add();
          xpath.Add(videofiles.Get(videoselected)->Get());
          PlaybackAudio_Open(xpath.Get());
        }
    }

  if(!preview_playback) return false;

  bool ok = preview_playback->Play();
  if(ok)
    {
      if(!PlaybackAudio_Play())
        {
          UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_PURPLE, UI_CAMERAMONITOR_TRANSLATEID_UI_CAMERAMONITOR_NO_SE_PUDO_REPRODUCIR_EL_AUDIO_COMPANION);
        }
      playaudio_lastvstate = UI_ELEMENT_VIDEO_STATE_PLAY;
    }
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_Pause()
* @brief      Pauses playback.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_Pause()
{
  if(!preview_playback) return false;

  bool ok = preview_playback->Pause();
  if(ok) PlaybackAudio_Pause();
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_Stop()
* @brief      Stops playback and rewinds to the first frame.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_Stop()
{
  if(!preview_playback) return false;

  bool ok = preview_playback->Stop();
  PlaybackAudio_Stop();
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  UI_UpdateTimeline();
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::Videos_SeekRelative(int seconds)
* @brief      Seeks playback relative to the current frame.
* @ingroup    EXAMPLES
*
* @param[in]  seconds : Signed seconds to seek.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::Videos_SeekRelative(int seconds)
{
  if(!preview_playback || !preview_playback->IsOpen() || !preview_playback->GetNFrames()) return false;

  XDWORD fps = preview_playback->GetFrameRate();
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;

  int delta = seconds * (int)fps;
  int next  = (int)preview_playback->GetFrame() + delta;
  int nframes = (int)preview_playback->GetNFrames();

  if(next < 0) next = 0;
  if(next >= nframes) next = nframes - 1;

  const bool wasplaying = (preview_playback->GetState() == UI_ELEMENT_VIDEO_STATE_PLAY);
  PlaybackAudio_Stop();

  bool ok = preview_playback->SetFrame((XDWORD)next);
  if(preview_playback->GetXTimerPlay()) preview_playback->GetXTimerPlay()->Reset();

  // If we were playing, resume audio from the new picture time (MP4 mode rebuilds PCM slice).
  if(ok && wasplaying)
    {
      preview_playback->Play();
      PlaybackAudio_Play();
      playaudio_lastvstate = UI_ELEMENT_VIDEO_STATE_PLAY;
    }

  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  UI_UpdateTimeline();
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UserInterface_CFGChromes(GRPSCREEN* screen)
* @brief      Configures GEN standard Windows Custom Chrome (defaultwindowschromes.zip).
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen that receives the chromes configuration.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UserInterface_CFGChromes(GRPSCREEN* screen)
{
  if(!screen) return false;

  // Same pattern as UI_System: defaultwindowschromes.zip under UI_LAYOUTS (layout name "chrome").
  GRPSCREENCFGCHROMES cfgchromes;

  #ifdef GRP_SCREEN_CUSTOMCHROMES_ACTIVE

  // Custom chrome from assets/ui_layouts/defaultwindowschromes.zip (UI_System bundle).
  // 1px client focus frame while the window has mouse/keyboard focus (gen_ink).
  cfgchromes.SetFocusFrameActive(true);
  cfgchromes.SetFocusFrameColor(102, 153, 255, 255);

  #else

  cfgchromes.SetNativeCaptionActive(true);
  cfgchromes.SetNativeIconActive(true);
  cfgchromes.SetNativeTitleActive(true);
  cfgchromes.SetNativeMinimizeActive(true);
  cfgchromes.SetNativeMaximizeActive(false);
  cfgchromes.SetNativeCloseActive(true);

  #endif

  // Fixed 1400x886 demo (8px form margins) -- no thick-frame resize / maximize.
  cfgchromes.SetResizeActive(false);

  screen->SetCFGChromes(cfgchromes);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR::UserInterface_ElementSelected(UI_ELEMENT* element)
* @brief      Processes the selected user interface element (chrome roles + app buttons).
* @ingroup    EXAMPLES
*
* @param[in]  element : User interface element to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR::UserInterface_ElementSelected(UI_ELEMENT* element)
{
  if(!element) return false;

  // Multioption chrome faces (and nested animation/text) may not carry role=; walk fathers.
  UI_ELEMENT_CHROMEROLE chromerole = element->GetChromeRole();
  if(chromerole == UI_ELEMENT_CHROMEROLE_NONE)
    {
      UI_ELEMENT* walk = element->GetFather();
      while(walk && chromerole == UI_ELEMENT_CHROMEROLE_NONE)
        {
          chromerole = walk->GetChromeRole();
          walk = walk->GetFather();
        }
    }

  // Resolve button/checkbox name even when the click lands on a child icon/text.
  XSTRING* ename = element->GetName();
  {
    UI_ELEMENT* walk = element;
    while(walk)
      {
        XSTRING* n = walk->GetName();
        if(n && (!n->Compare(NL("btn_view_exit"), true) ||
                 !n->Compare(NL("btn_enlarge"), true) ||
                 !n->Compare(NL("btn_fullscreen"), true)))
          {
            ename = n;
            break;
          }
        walk = walk->GetFather();
      }
  }

  // Enlarged preview: only chrome + return button remain interactive.
  if(enlarge_mode != UI_CAMERAMONITOR_ENLARGE_NONE && chromerole == UI_ELEMENT_CHROMEROLE_NONE)
    {
      if(!ename || ename->Compare(NL("btn_view_exit"), true)) return true;
    }

  // Expanded message console is app-modal: ignore all non-chrome selections.
  if(console_expanded && (chromerole == UI_ELEMENT_CHROMEROLE_NONE))
    {
      return true;
    }

  switch(chromerole)
    {
      case UI_ELEMENT_CHROMEROLE_ICON     : break;

      case UI_ELEMENT_CHROMEROLE_MINIMIZE : if(GetMainScreen()) GetMainScreen()->Minimize(true);
                                            return true;

      case UI_ELEMENT_CHROMEROLE_LANGUAGE :
                                            #ifdef XTRANSLATION_ACTIVE
                                            if(GEN_XTRANSLATION.IsInitialized() && GEN_XTRANSLATION.SetActual_Next())
                                              {
                                                GEN_USERINTERFACE.Layouts_ApplyTranslations();
                                                UI_AfterLanguageChange();
                                                #ifdef APPFLOW_CFG_GENERAL_ACTIVE
                                                APPFLOW_CFG.Language_PersistActual();
                                                #endif
                                              }
                                            #endif
                                            return true;

      case UI_ELEMENT_CHROMEROLE_MAXIMIZE : // Fixed-size demo (ResizeActive=false).
                                            return true;

      case UI_ELEMENT_CHROMEROLE_CLOSE    : exitapp = true;
                                            SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                            return true;

      default                             : break;
    }

  if(!ename) return true;

  if(!ename->Compare(NL("btn_record"), true))
    {
      if(recording) Camera_StopRecord();
       else
        {
          #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
          record_from_motion = false;
          #endif
          Camera_StartRecord();
        }
    }
  else if(!ename->Compare(NL("btn_stoprec"), true))
    {
      Camera_StopRecord();
    }
  else if(!ename->Compare(NL("btn_rewind"), true))
    {
      Videos_SeekRelative(-UI_CAMERAMONITOR_SEEK_SECONDS);
    }
  else if(!ename->Compare(NL("btn_pause"), true))
    {
      Videos_Pause();
    }
  else if(!ename->Compare(NL("btn_play"), true))
    {
      if(preview_playback && preview_playback->GetState() == UI_ELEMENT_VIDEO_STATE_PLAY) Videos_Pause();
       else                                                                              Videos_Play();
    }
  else if(!ename->Compare(NL("btn_stop"), true))
    {
      Videos_Stop();
    }
  else if(!ename->Compare(NL("btn_forward"), true))
    {
      Videos_SeekRelative(UI_CAMERAMONITOR_SEEK_SECONDS);
    }
  else if(!ename->Compare(NL("btn_prev"), true))
    {
      Videos_SelectRelative(-1);
    }
  else if(!ename->Compare(NL("btn_next"), true))
    {
      Videos_SelectRelative(1);
    }
  else if(!ename->Compare(NL("btn_cam_fps"), true))
    {
      Camera_CycleFPS();
    }
  else if(!ename->Compare(NL("btn_cam_rot"), true))
    {
      Camera_CycleOrientation();
    }
  else if(!ename->Compare(NL("btn_enlarge"), true))
    {
      UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGE_CAPTURE);
    }
  else if(!ename->Compare(NL("btn_fullscreen"), true))
    {
      UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGE_PLAYBACK);
    }
  else if(!ename->Compare(NL("btn_view_exit"), true))
    {
      UI_SetEnlargeMode(UI_CAMERAMONITOR_ENLARGE_NONE);
    }
  else if(ename->Find(NL("rec_"), true) == 0 && ename->Find(NL("recs_"), true) != 0)
    {
      UI_ELEMENT* row = element;
      int         index = -1;

      // Clicks may land on child texts (rec_N_fecha...); resolve parent row button.
      while(row)
        {
          XSTRING* rname = row->GetName();
          if(rname)
            {
              XSTRING expect;
              for(int i = 0; i < UI_CAMERAMONITOR_REC_ROWS; i++)
                {
                  expect.Format(NL("rec_%d"), i);
                  if(!rname->Compare(expect.Get(), true))
                    {
                      index = i;
                      break;
                    }
                }
            }
          if(index >= 0)
            {
              Videos_OpenIndex((XDWORD)index);
              break;
            }
          row = row->GetFather();
          index = -1;
        }
    }
  else
    {
      UI_ELEMENT_COMBO* owner = UI_ELEMENT_COMBO::FindOwnerOfMenu(element);
      if(owner)
        {
          // SelectedElement may already have applied; re-apply is idempotent and refreshes last_*.
          owner->ApplyMenuOption(element);
          if(owner == combo_cameras)
            {
              Camera_ApplyPickedComboItem();
            }
           else if(owner == combo_cam_res)
            {
              Camera_ApplyPickedResolution();
            }
           else if(owner == combo_videos && owner->GetText())
            {
              // Combo pick _ same as list select: open + park on first frame while stopped.
              for(XDWORD c=0; c<videofiles.GetSize(); c++)
                {
                  XSTRING* entry = videofiles.Get(c);
                  if(entry && !entry->Compare(owner->GetText()->Get(), true))
                    {
                      Videos_OpenIndex(c);
                      break;
                    }
                }
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR::HandleEvent_UserInterface(UI_XEVENT* event)
* @brief      Handles user interface events.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR::HandleEvent_UserInterface(UI_XEVENT* event)
{
  switch(event->GetEventType())
    {
      case UI_XEVENT_TYPE_OUTPUT_SELECTED        : { UI_ELEMENT* element = event->GetElement();
                                                      if(element) UserInterface_ElementSelected(element);
                                                    }
                                                    break;

      case UI_XEVENT_TYPE_OUTPUT_TEXTTOCHANGE     : break;
      case UI_XEVENT_TYPE_OUTPUT_CHANGECONTENTS   : break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR::HandleEvent_Graphics(GRPXEVENT* event)
* @brief      Handles graphics events.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR::HandleEvent_Graphics(GRPXEVENT* event)
{
  switch(event->GetEventType())
    {
      case GRPXEVENT_TYPE_SCREEN_CREATING         : { GRPSCREEN* screen  = event->GetScreen();
                                                      if(!screen) break;
                                                      Ini_Graphics(screen);                                         
                                                    }
                                                    break;

      case GRPXEVENT_TYPE_SCREEN_CANVASCREATING   : { GRPSCREEN* screen  = event->GetScreen();
                                                      if(!screen) break;
                                                      Ini_Canvas(screen);                                         
                                                    }
                                                    break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR::HandleEvent(XEVENT* xevent)
* @brief      Handles an event.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_GRAPHICS                   : { GRPXEVENT* event = (GRPXEVENT*)xevent;
                                                      if(!event) return;
                                                      HandleEvent_Graphics(event);
                                                    }
                                                    break;

      case XEVENT_TYPE_USERINTERFACE              : { UI_XEVENT* event = (UI_XEVENT*)xevent;
                                                      if(!event) return;
                                                      HandleEvent_UserInterface(event);
                                                    }
                                                    break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR::Clean()
{
  xtimer                 = NULL;
  camera_hotplug_timer   = NULL;
  camera_frame_timer     = NULL;
  record_timer           = NULL;
  record_next_ms         = 0;

  for(int c=0; c<UI_CAMERAMONITOR_BUTTON_MAX; c++)
    {
      button[c] = NULL;
    }

  cursor            = NULL;
  exitapp           = false;

  combo_cameras     = NULL;
  combo_cam_res     = NULL;
  combo_videos      = NULL;
  preview_camera    = NULL;
  preview_playback  = NULL;
  play_progress         = NULL;
  log_console           = NULL;
  console_expanded             = false;
  console_msg_count            = 0;
  console_foot_y               = 0.0;
  console_gap_cleanup_frames   = 0;
  btn_view_exit                = NULL;
  enlarge_mode                 = UI_CAMERAMONITOR_ENLARGE_NONE;
  panel_live_x = panel_live_y = panel_live_w = panel_live_h = 0.0;
  panel_play_x = panel_play_y = panel_play_w = panel_play_h = 0.0;
  panel_live_border = panel_play_border = 0.0;
  panel_live_round = panel_play_round = 0;
  cam_slot_normal_x = cam_slot_normal_y = cam_slot_normal_w = cam_slot_normal_h = 0.0;
  play_slot_normal_x = play_slot_normal_y = play_slot_normal_w = play_slot_normal_h = 0.0;

  for(int c=0; c<UI_CAMERAMONITOR_REC_ROWS; c++)
    {
      rec_rows[c] = NULL;
    }
  recs_preselect    = -1;

  cameraenum             = NULL;
  camera                 = NULL;
  cameraconfig           = NULL;
  cameraselectedid.Empty();
  cameraselectedname.Empty();
  camera_list_fingerprint.Empty();
  camera_combo_refresh_pending = false;
  camera_stream_stalled       = false;
  camera_user_selected        = false;
  cameras_menu_was_open       = false;
  camera_menu_cleanup_frames  = 0;
  camerabmp                   = NULL;
  camerapreviewbmp       = NULL;
  cameralastseq          = 0;
  cam_blit_cache_seq     = (XQWORD)-1;
  cam_blit_cache_box_w   = 0;
  cam_blit_cache_box_h   = 0;
  cam_blit_cache_src_w   = 0;
  cam_blit_cache_src_h   = 0;
  cam_blit_cache_cover   = false;
  camerawidth            = 0;
  cameraheight           = 0;
  camera_orient_ccw      = 0;
  cam_img_x = cam_img_y = cam_img_w = cam_img_h = 0.0;
  cam_slot_x = cam_slot_y = cam_slot_w = cam_slot_h = 0.0;

  recordfile             = NULL;
  recording              = false;
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  record_duration_sec    = 0;
  record_from_motion     = false;
  motiondetect           = NULL;
  #endif

  mic               = NULL;
  micconfig         = NULL;
  miclastseq        = 0;
  micrecording      = false;

  micwavfile        = NULL;
  micwavdatasize    = 0;
  micwavsamplerate  = 0;
  micwavchannels    = 0;

  playaudio_mode       = UI_CAMERAMONITOR_PLAYAUDIO_MODE_MP4;
  playaudio            = NULL;
  playwav_winmm        = false;
  playwav_istemp       = false;
  playaudio_lastvstate = UI_ELEMENT_VIDEO_STATE_STOP;
  playpcm_rate         = 0;
  playpcm_channels     = 0;

  videoselected     = 0;
  play_img_x = play_img_y = play_img_w = play_img_h = 0.0;
  play_slot_x = play_slot_y = play_slot_w = play_slot_h = 0.0;
}




