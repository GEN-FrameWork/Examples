/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Video.cpp
* 
* @class      UI_VIDEO
* @brief      Graphics UI Video Example: camera record + AVI/MP4 playback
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
#endif



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "UI_Video.h"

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
#include "UI_Element_Text.h"
#include "UI_Element_Combo.h"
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

#include "UI_Video_CFG.h"
#include "UI_Video_TranslateID.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

 APPLICATIONCREATEINSTANCE(UI_VIDEO, uivideo)



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_VIDEO::UI_VIDEO()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_VIDEO::UI_VIDEO() :  XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_VIDEO::~UI_VIDEO()
* @brief      Destructor.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_VIDEO::~UI_VIDEO()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::InitFSMachine()
* @brief      Initializes the finite state machine.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::InitFSMachine()
{
  if(!AddState( UI_VIDEO_XFSMSTATE_NONE           ,
                UI_VIDEO_XFSMEVENT_INI            , UI_VIDEO_XFSMSTATE_INI          ,
                UI_VIDEO_XFSMEVENT_END            , UI_VIDEO_XFSMSTATE_END          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( UI_VIDEO_XFSMSTATE_INI            ,
                UI_VIDEO_XFSMEVENT_NONE           , UI_VIDEO_XFSMSTATE_NONE         ,
                UI_VIDEO_XFSMEVENT_END            , UI_VIDEO_XFSMSTATE_END          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( UI_VIDEO_XFSMSTATE_END            ,
                UI_VIDEO_XFSMEVENT_NONE           , UI_VIDEO_XFSMSTATE_NONE         ,
                UI_VIDEO_XFSMEVENT_INI            , UI_VIDEO_XFSMSTATE_INI          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::AppProc_Ini()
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

  SetEvent(UI_VIDEO_XFSMEVENT_INI);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::AppProc_FirstUpdate()
{
  INPDEVICE* inpdevice;

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
  if(inpdevice)
    {
      button[UI_VIDEO_BUTTON_ESC] = inpdevice->GetButton(INPBUTTON_ID_ESCAPE);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
  if(inpdevice)
    {
      button[UI_VIDEO_BUTTON_MOUSE] = inpdevice->GetButton(INPBUTTON_ID_MOUSE_LEFT);
      cursor = inpdevice->GetCursor(0);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_TOUCHSCREEN);
  if(inpdevice)
    {     
      button[UI_VIDEO_BUTTON_TOUCHSCREEN] = inpdevice->GetButton(INPBUTTON_ID_TOUCHSCREEN);     
      cursor = inpdevice->GetCursor(0);
    }

  if(!Ini_UserInterface(true)) 
    {
      return false;
    }

  Camera_Enum();
  Videos_RefreshList();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::AppProc_Update()
{
  if(GetEvent()==UI_VIDEO_XFSMEVENT_NONE)
    {
      switch(GetCurrentState())
        {
          case UI_VIDEO_XFSMSTATE_NONE      : break;

          case UI_VIDEO_XFSMSTATE_INI       : UpdateInput();
                                              if(recording) Camera_UpdateRecord();
                                              DrawFrame();
                                              GetMainScreen()->UpdateViewports();

                                              if(exitapp)
                                                {
                                                  SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                  exitapp = false;
                                                }
                                              break;

          case UI_VIDEO_XFSMSTATE_END       : break;
        }
    }
   else
    {
      if(GetEvent()<UI_VIDEO_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case UI_VIDEO_XFSMSTATE_NONE  : break;
              case UI_VIDEO_XFSMSTATE_INI   : break;
              case UI_VIDEO_XFSMSTATE_END   : break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::AppProc_End()
* @brief      Ends the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::AppProc_End()
{
  SetCurrentState(UI_VIDEO_XFSMSTATE_END);

  Camera_StopRecord();
  Camera_Close();
  Videos_Close();

  Ini_UserInterface(false);

  videofiles.DeleteContents();
  videofiles.DeleteAll();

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
  APPFLOW_CFG.DelInstance();
  APPFLOW_EXTENDED.DelInstance();  

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UpdateInput()
* @brief      Updates input state.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UpdateInput()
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

          bool mouseheld = (button[UI_VIDEO_BUTTON_MOUSE] && button[UI_VIDEO_BUTTON_MOUSE]->IsPressed());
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

          if(button[UI_VIDEO_BUTTON_TOUCHSCREEN])
            {
              if(button[UI_VIDEO_BUTTON_TOUCHSCREEN]->IsPressed())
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

      if(button[UI_VIDEO_BUTTON_MOUSE] && button[UI_VIDEO_BUTTON_MOUSE]->IsPressedWithRelease())
        {
          const bool skip_click = recs_scrolled || GEN_USERINTERFACE.ScrollBar_IsDragging();
          recs_scrolled = false;

          if(!edit_owned)
            {
              edit_owned = GEN_USERINTERFACE.EditText_OnPointer(now_cursor_x, now_cursor_y, false);
            }
          GEN_USERINTERFACE.ScrollBar_OnPointer(now_cursor_x, now_cursor_y, false);

          if(skip_click)
            {
              // Scroll gesture ended on release — do not open the row under the pointer.
            }
           else if(!edit_owned && UI_ConsoleHitTest(now_cursor_x, now_cursor_y))
            {
              UI_ConsoleOnClick();
            }
           else if(!edit_owned && console_expanded)
            {
              // Modal: only custom chrome controls remain clickable (caption drag is platform-side).
              if(UI_IsChromeHit(now_cursor_x, now_cursor_y))
                {
                  GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, now_cursor_x, now_cursor_y);
                }
            }
           else if(!edit_owned)
            {
              // Nested scroll rows can miss PreSelect clip tests — resolve recordings clicks here.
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

  if(button[UI_VIDEO_BUTTON_ESC])
    {
      if(button[UI_VIDEO_BUTTON_ESC]->IsPressed())
        {
          // Expanded console: Esc collapses instead of quitting.
          if(console_expanded) UI_ConsoleSetExpanded(false);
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
* @fn         bool UI_VIDEO::Ini_Graphics(GRPSCREEN* screen)
* @brief      Initializes graphics screen options.
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen to configure.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Ini_Graphics(GRPSCREEN* screen)
{
  if(!screen) return false;

  //--------------------------------------------------------------------------------------

  screen->SetPosition(40, 40);
  screen->SetWidth(UI_VIDEO_LAYOUT_WIDTH);
  screen->SetHeight(UI_VIDEO_LAYOUT_HEIGHT);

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
* @fn         bool UI_VIDEO::Ini_Canvas(GRPSCREEN* screen)
* @brief      Initializes the canvas / viewport.
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen where the viewport is created.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Ini_Canvas(GRPSCREEN* screen)
{
  if(!screen) return false;
    
  return screen->CreateViewport(APPLICATION_GUI_VIDEO_VIEWPORT_ID, 0.0f, 0.0f, (float)screen->GetWidth(), (float)screen->GetHeight(), 0, 0, screen->GetWidth(), screen->GetHeight());   
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Ini_UserInterface(bool on)
* @brief      Initializes or ends the user interface.
* @ingroup    EXAMPLES
*
* @param[in]  on : true to enable; false to disable.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Ini_UserInterface(bool on)
{  
  if(!on)
    { 
      GEN_USERINTERFACE.SubscribeOutputEvents(false, this, &GEN_USERINTERFACE.GetInstance());
      GEN_USERINTERFACE.SubscribeInputEvents(false);
      GEN_USERINTERFACE.DelInstance();

      combo_cameras     = NULL;
      combo_videos      = NULL;
      preview_camera    = NULL;
      preview_playback  = NULL;
      play_progress     = NULL;
      for(int c=0; c<UI_VIDEO_REC_ROWS; c++) rec_rows[c] = NULL;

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
* @fn         bool UI_VIDEO::UI_BindElements()
* @brief      Caches UI element pointers for the Camera Monitor layout.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_BindElements()
{
  combo_cameras    = (UI_ELEMENT_COMBO*)GEN_USERINTERFACE.Element_Get(NL("combo_cameras"), UI_ELEMENT_TYPE_COMBO);
  combo_videos     = (UI_ELEMENT_COMBO*)GEN_USERINTERFACE.Element_Get(NL("combo_videos") , UI_ELEMENT_TYPE_COMBO);
  preview_camera   = GEN_USERINTERFACE.Element_Get(NL("cam_preview") , UI_ELEMENT_TYPE_FORM);
  preview_playback = (UI_ELEMENT_VIDEO*)GEN_USERINTERFACE.Element_Get(NL("play_preview"), UI_ELEMENT_TYPE_VIDEO);
  play_progress    = (UI_ELEMENT_PROGRESSBAR*)GEN_USERINTERFACE.Element_Get(NL("play_progress"), UI_ELEMENT_TYPE_PROGRESSBAR);
  log_console      = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);

  for(int c=0; c<UI_VIDEO_REC_ROWS; c++)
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
  UI_AlignHeaderStatuses();

  return (preview_camera != NULL && preview_playback != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_SetFooterBrandVersion()
* @brief      Sets footer "Ver. x.x.x" like XTraceMonitor (bold + gen_ink), centered under brand icon.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_SetFooterBrandVersion()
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
* @fn         bool UI_VIDEO::UI_CacheTransportIcons()
* @brief      Pre-rasterizes transport SVG icons into GEN's animation bitmap cache.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_CacheTransportIcons()
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;

  GRPVIEWPORT* viewport = screen->GetViewport(APPLICATION_GUI_VIDEO_VIEWPORT_ID);
  if(!viewport) return false;

  GRP2DCANVAS* canvas = viewport->GetCanvas();
  if(!canvas) return false;

  // Pre-warm GEN SVG→bitmap cache (same key as layout animation <image width height>).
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
      { NL("icons/fullscreen.svg"), 20.0, 20.0 },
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
          XTRACE_PRINTCOLOR(XTRACE_COLOR_WARNING, NL("[UI_Video] SVG cache miss: %s @%.0fx%.0f"), icons[c].resource, icons[c].width, icons[c].height);
          ok = false;
        }
    }

  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_SetText(XCHAR* name, XCHAR* value)
* @brief      Sets a text element by name.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_SetText(XCHAR* name, XCHAR* value)
{
  if(!name || !value) return false;

  UI_ELEMENT_TEXT* text = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(name, UI_ELEMENT_TYPE_TEXT);
  if(!text || !text->GetText()) return false;

  text->GetText()->Set(value);
  GEN_USERINTERFACE.Elements_SetToRedraw(text);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::FormatTimeMMSS(XDWORD frames, XDWORD fps, XSTRING& out)
* @brief      Formats frame index as MM:SS.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::FormatTimeMMSS(XDWORD frames, XDWORD fps, XSTRING& out)
{
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;
  XDWORD total = frames / fps;
  out.Format(NL("%02d:%02d"), (int)(total / 60), (int)(total % 60));
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::FormatFileSize(XQWORD bytes, XSTRING& out)
* @brief      Formats a byte size for the recordings list.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::FormatFileSize(XQWORD bytes, XSTRING& out)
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
* @fn         bool UI_VIDEO::ParseVideoFileMeta(XCHAR* filename, XSTRING& fecha, XSTRING& hora, XSTRING& size)
* @brief      Parses YYYYMMDD_HHMMSS name and file size for list columns.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::ParseVideoFileMeta(XCHAR* filename, XSTRING& fecha, XSTRING& hora, XSTRING& size)
{
  fecha = NL("--/--/----");
  hora  = NL("--:--:--");
  size  = NL("--");

  if(!filename) return false;

  XSTRING name(filename);
  // Expected: YYYYMMDD_HHMMSS.ext — parse by fixed offsets (UnFormat %0Nd does not advance).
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
* @fn         bool UI_VIDEO::UI_InitAppConsole()
* @brief      Binds the footer app-message console (XTraceMonitor-style UI_ELEMENT_CONSOLE).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_InitAppConsole()
{
  if(!log_console) log_console = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  if(!log_console) return false;

  console_expanded            = false;
  console_foot_y              = log_console->GetYPosition();
  console_gap_cleanup_frames  = 0;

  // Fixed 20-line history; bars stay hidden. Collapsed uses AUTO so lim pins the last 4 lines.
  log_console->SetAutoscroll(true);
  log_console->SetMaxLines(UI_VIDEO_CONSOLE_LINES_EXPANDED);
  log_console->SetMaxLinesOff(UI_VIDEO_CONSOLE_LINES_EXPANDED);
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

  log_console->Clear();
  log_console->PrintColor(UI_ELEMENT_CONSOLE_COLOR_GREEN, NL("Camara Monitor listo."));
  log_console->PrintColor(UI_ELEMENT_CONSOLE_COLOR_GRAY,  NL("Consola de mensajes de aplicacion."));
  log_console->PrintColor(UI_ELEMENT_CONSOLE_COLOR_GRAY,  NL("Clic para expandir / contraer."));

  UI_ConsoleApplyGeometry();
  UI_ConsolePinToTail();
  GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_ConsoleLog(XBYTE colorindex, XCHAR* text)
* @brief      Appends a line to the footer console (colors align with XTRACE_COLOR_*).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleLog(XBYTE colorindex, XCHAR* text)
{
  if(!text) return false;
  if(!log_console) log_console = (UI_ELEMENT_CONSOLE*)GEN_USERINTERFACE.Element_Get(NL("log_console"), UI_ELEMENT_TYPE_CONSOLE);
  if(!log_console) return false;

  log_console->PrintColor(colorindex, text);
  if(!console_expanded) UI_ConsolePinToTail();
  GEN_USERINTERFACE.Elements_SetToRedraw(log_console, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         double UI_VIDEO::UI_ConsoleHeightForLines(XDWORD lines)
* @brief      Console box height for N visible text rows (matches Draw_Console pad/line pitch).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
double UI_VIDEO::UI_ConsoleHeightForLines(XDWORD lines)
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

  return ((double)lines * (sf + ls)) + (UI_VIDEO_CONSOLE_PAD_Y * 2.0) + (bw * 2.0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_ConsoleWipeRect(double left, double top, double right, double bottom)
* @brief      Copies the layout background into an AABB (clears expand/collapse ghosts).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleWipeRect(double left, double top, double right, double bottom, double pad)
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

  // Solid page color (layout backgroundcolor) — NOT layout->GetBackground() bitmap: that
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
* @fn         bool UI_VIDEO::UI_ConsolePinToTail()
* @brief      Forces vertical displacement to the last visible lines (collapsed console).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsolePinToTail()
{
  if(!log_console || !log_console->GetBoundaryLine()) return false;

  // ContentExtent matches Draw_Console: visual rows * pitch + 2*pad_y (border is outside content).
  double sf = (double)log_console->GetSizeFont();
  if(sf < 1.0) sf = 11.0;
  double ls         = (double)log_console->GetLineSpacing();
  double lineheight = sf + ls;
  if(lineheight < 1.0) lineheight = 1.0;

  XDWORD nlines = log_console->GetLineCount();
  double content_h = ((double)nlines * lineheight) + (UI_VIDEO_CONSOLE_PAD_Y * 2.0);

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
* @fn         bool UI_VIDEO::UI_ConsoleApplyGeometry()
* @brief      Sizes the app console for collapsed (4 lines) or expanded (20 lines); grows upward from foot_y.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleApplyGeometry()
{
  if(!log_console || !log_console->GetBoundaryLine()) return false;

  // Exact Draw_Console fit → equal pad_y above first / below last line.
  double new_h = console_expanded ? UI_ConsoleHeightForLines(UI_VIDEO_CONSOLE_LINES_EXPANDED)
                                  : UI_ConsoleHeightForLines(UI_VIDEO_CONSOLE_LINES_COLLAPSED);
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
  // background bitmaps can still hold the expanded console — do NOT blit those), shrink, then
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
* @fn         bool UI_VIDEO::UI_ConsoleSetExpanded(bool expanded)
* @brief      Expands or collapses the app-message console (XTraceMonitor opstatus behaviour).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleSetExpanded(bool expanded)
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
* @fn         bool UI_VIDEO::UI_ConsoleToggleExpanded()
* @brief      Toggles the app-message console between 3-line and 20-line heights.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleToggleExpanded()
{
  return UI_ConsoleSetExpanded(!console_expanded);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_ConsoleHitTest(int screen_x, int screen_y)
* @brief      Returns whether a screen point lies inside the app-message console.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleHitTest(int screen_x, int screen_y)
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
* @fn         bool UI_VIDEO::UI_ConsoleOnClick()
* @brief      Single-click expands or collapses the app-message console.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ConsoleOnClick()
{
  return UI_ConsoleToggleExpanded();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_IsChromeHit(int screen_x, int screen_y)
* @brief      True when the design-space point lies on custom window chrome (caption / controls).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_IsChromeHit(int screen_x, int screen_y)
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

  h = (double)UI_VIDEO_REC_ROW_HEIGHT;
  // Keep clear of list/panel right border + RoundRect AA (panel_recs roundrect=8).
  const double inset_l = 4.0;
  const double inset_r = 8.0;
  w = list_w - inset_l - inset_r;
  if(w < 1.0) w = 1.0;
  x = list_x + inset_l + scroll_x;

  // Always index-based: unused XML slots keep negative ypos that must not drive paint/hit.
  // GEN child ypos is measured up from the father's BOTTOM edge. Screen bottom-edge:
  //   y = list_y - design_ypos + scroll_y, with design_ypos = list_h - pad - h - index*step
  // (rec_0 ypos=196 → near the top of the list).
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
* @fn         int UI_VIDEO::UI_RecsHitTest(int screen_x, int screen_y)
* @brief      Returns recordings-row index under a design-space point, or -1.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_VIDEO::UI_RecsHitTest(int screen_x, int screen_y)
{
  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  if(!recslist || !recslist->GetBoundaryLine()) return -1;

  const double step   = (double)(UI_VIDEO_REC_ROW_HEIGHT + UI_VIDEO_REC_ROW_GAP);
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

  for(int c = 0; c < UI_VIDEO_REC_ROWS; c++)
    {
      if((XDWORD)c >= videofiles.GetSize()) break;
      UI_ELEMENT* row = rec_rows[c];
      if(!row || !row->IsVisible()) continue;

      double h = (double)UI_VIDEO_REC_ROW_HEIGHT;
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
* @fn         bool UI_VIDEO::UI_AlignHeaderStatuses()
* @brief      Right-aligns live/play header status with a 16px frame margin (mockup).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_AlignHeaderStatuses()
{
  UI_LAYOUT* layout = GEN_USERINTERFACE.Layouts_Get(NL("video"));
  UI_SKINCANVAS* skin = NULL;
  if(layout && layout->GetSkin() && layout->GetSkin()->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS)
    skin = (UI_SKINCANVAS*)layout->GetSkin();

  const double margin_r = 16.0;

  // Right-align status; leave 14px on the left for the canvas-drawn LED.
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

      const double led_reserve = 14.0;
      double badge_x = fw - margin_r - tw;
      if(badge_x < 16.0 + led_reserve) badge_x = 16.0 + led_reserve;

      badge->GetBoundaryLine()->x     = badge_x;
      badge->GetBoundaryLine()->width = tw + 2.0;
      badge->SetIntrinsicWidth(tw + 2.0);
      badge->SetXPosition(livepanel->GetXPosition() + badge_x);
      GEN_USERINTERFACE.Elements_SetToRedraw(badge);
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


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_UpdatePreviewOverlays()
* @brief      Updates live/play preview overlay labels to match the design mockup.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_UpdatePreviewOverlays()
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
      camlabel.Format(NL("CAM %s - %s"), camid.Get(), timestr.Get());
      reslabel.Format(NL("%u x %u"), camerawidth ? camerawidth : UI_VIDEO_CAM_DEFAULT_WIDTH, cameraheight ? cameraheight : UI_VIDEO_CAM_DEFAULT_HEIGHT);
    }
   else
    {
      camlabel = NL("CAM -- - --:--:--");
      reslabel = NL("-- x --");
    }
  UI_SetText(NL("live_ov_cam"), camlabel.Get());
  UI_SetText(NL("live_ov_res"), reslabel.Get());

  XSTRING whenlabel = NL("--/--/---- - --:--:--");
  if(videoselected < videofiles.GetSize() && videofiles.Get(videoselected))
    {
      XSTRING fecha;
      XSTRING hora;
      XSTRING size;
      ParseVideoFileMeta(videofiles.Get(videoselected)->Get(), fecha, hora, size);
      whenlabel.Format(NL("%s - %s"), fecha.Get(), hora.Get());
    }
  UI_SetText(NL("play_ov_when"), whenlabel.Get());
  UI_SetText(NL("play_ov_tag"), NL("GRABACION"));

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
* @fn         bool UI_VIDEO::UI_DrawPreviewOverlays()
* @brief      Paints preview overlay pills after the video blit (blit would cover UI-drawn labels).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_DrawPreviewOverlays()
{
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false;
  GRPVIEWPORT* viewport = screen->GetViewport(APPLICATION_GUI_VIDEO_VIEWPORT_ID);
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

  // Green/red LED to the left of "Camara Conectada" (form dots painted black inside panels).
  {
    UI_ELEMENT_TEXT* badge = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_badge"), UI_ELEMENT_TYPE_TEXT);
    if(badge)
      {
        bool camok = false;
        #ifdef DIO_CAMERA_ACTIVE
        camok = (camera && camera->IsActive());
        #endif
        GRP2DCOLOR_RGBA8 ledcol = camok ? GRP2DCOLOR_RGBA8(77, 206, 149, 255)
                                        : GRP2DCOLOR_RGBA8(196, 64, 64, 255);
        // Optical mid of Latin caption ≈ 0.28×sizefont above VectorFont baseline (LED centered on glyphs).
        const double led_r   = 4.0;
        const double sf      = (double)((badge->GetSizeFont() > 0) ? badge->GetSizeFont() : 11);
        const double optical = sf * 0.28;
        double cx = badge->GetXPosition() - 6.0 - led_r;
        double cy = badge->GetYPosition() - optical;
        canvas->SetFillColor(&ledcol);
        canvas->SetLineColor(&ledcol);
        canvas->Circle(cx, cy, led_r, true);
      }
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

  METAPILL pills[4] =
    {
      { NL("live_ov_cam") , live_x, live_y, live_w, live_h, show_live, false },
      { NL("live_ov_res") , live_x, live_y, live_w, live_h, show_live, true  },
      { NL("play_ov_when"), play_x, play_y, play_w, play_h, show_play, false },
      { NL("play_ov_tag") , play_x, play_y, play_w, play_h, show_play, true  },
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
* @fn         bool UI_VIDEO::UI_UpdateStatus()
* @brief      Refreshes header/footer/live meta labels.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_UpdateStatus()
{
  bool camok = false;
  #ifdef DIO_CAMERA_ACTIVE
  camok = (camera && camera->IsActive());
  #endif

  // Camera status in header (outside image): green LED+text connected / red disconnected.
  XCHAR*  camstatus = camok ? NL("Camara Conectada") : NL("Camara Desconectada");
  XCHAR*  camcolor  = camok ? NL("77,206,149,255")   : NL("196,64,64,255");

  UI_SetText(NL("live_badge"), camstatus);

  UI_ELEMENT_TEXT* badgetxt = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(NL("live_badge"), UI_ELEMENT_TYPE_TEXT);
  if(badgetxt && badgetxt->GetColor())
    {
      badgetxt->GetColor()->SetFromString(camcolor);
      badgetxt->SetColorSet(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(badgetxt);
    }

  XSTRING meta;
  XSTRING res;
  if(camok)
    {
      meta.Format(NL("%u FPS · HD"), (XDWORD)UI_VIDEO_CAM_DEFAULT_FPS);
      res.Format(NL("%u x %u"), camerawidth ? camerawidth : UI_VIDEO_CAM_DEFAULT_WIDTH, cameraheight ? cameraheight : UI_VIDEO_CAM_DEFAULT_HEIGHT);
    }
   else
    {
      meta = NL("-- FPS · --");
      res  = NL("-- x --");
    }
  UI_SetText(NL("live_meta"), meta.Get());
  UI_SetText(NL("live_res"), res.Get());

  XCHAR* playlabel = NL("STOP");
  if(preview_playback)
    {
      switch(preview_playback->GetState())
        {
          case UI_ELEMENT_VIDEO_STATE_PLAY  : playlabel = NL("PLAY");  break;
          case UI_ELEMENT_VIDEO_STATE_PAUSE : playlabel = NL("PAUSA"); break;
                                  default  : playlabel = NL("STOP");  break;
        }
    }
  UI_SetText(NL("play_status"), playlabel);

  UI_AlignHeaderStatuses();
  UI_UpdatePreviewOverlays();
  // Re-apply list row stack each frame before UI::Update lays out (XML ypos would otherwise win).
  UI_UpdateRecordingsRows();
  UI_UpdateTransportChrome();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_UpdateTransportChrome()
* @brief      Boceto transport/Ampliar/Grabar washes: blue preselect; record dark/intense red.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_UpdateTransportChrome()
{
  static XCHAR* transport[] = {
    NL("btn_prev"), NL("btn_rewind"), NL("btn_play"), NL("btn_stop"),
    NL("btn_forward"), NL("btn_next"), NL("btn_fullscreen"), NL("btn_enlarge")
  };

  for(XDWORD i=0; i<(XDWORD)(sizeof(transport)/sizeof(transport[0])); i++)
    {
      UI_ELEMENT* btn = GEN_USERINTERFACE.Element_Get(transport[i], UI_ELEMENT_TYPE_BUTTON);
      if(!btn || !btn->IsVisible() || !btn->GetBackgroundColor()) continue;

      bool hover = btn->IsPreSelect();
      btn->GetBackgroundColor()->SetFromString(hover ? UI_VIDEO_BTN_COLOR_HOVER : UI_VIDEO_BTN_COLOR_IDLE);
      btn->GetBackgroundColor()->SetAlpha(255);
      btn->SetBackgroundColorSet(true);
      btn->SetBorderWidth(1.0);
      // Idle: grey contour. Preselect: same as fill so the blue wash stays clean (boceto play).
      btn->SetBorderColorFromString(hover ? UI_VIDEO_BTN_COLOR_HOVER : UI_VIDEO_BTN_COLOR_BORDER);
      btn->SetMustReDraw(true);
      GEN_USERINTERFACE.Elements_SetToRedraw(btn, true);
    }

  UI_ELEMENT* btnrec = GEN_USERINTERFACE.Element_Get(NL("btn_record"), UI_ELEMENT_TYPE_BUTTON);
  if(btnrec)
    {
      if(btnrec->GetComposeElements())
        {
          for(XDWORD i=0; i<btnrec->GetComposeElements()->GetSize(); i++)
            {
              UI_ELEMENT* child = btnrec->GetComposeElements()->Get(i);
              if(!child || !child->GetName() || child->GetName()->Compare(NL("tx"), true)) continue;
              UI_ELEMENT_TEXT* rectx = (UI_ELEMENT_TEXT*)child;
              if(rectx->GetText())
                {
                  rectx->GetText()->Set(recording ? NL("Detener") : NL("Grabar"));
                  GEN_USERINTERFACE.Elements_SetToRedraw(rectx);
                }
            }
        }

      if(btnrec->GetBackgroundColor())
        {
          bool hover = btnrec->IsPreSelect();
          // Idle = dark red; preselect (and while recording/Detener) = intense red.
          btnrec->GetBackgroundColor()->SetFromString((hover || recording) ? UI_VIDEO_REC_BTN_COLOR_HOVER
                                                                          : UI_VIDEO_REC_BTN_COLOR_IDLE);
          btnrec->GetBackgroundColor()->SetAlpha(255);
          btnrec->SetBackgroundColorSet(true);
          btnrec->SetBorderWidth(1.0);
          btnrec->SetBorderColorFromString((hover || recording) ? UI_VIDEO_REC_BTN_COLOR_HOVER
                                                               : UI_VIDEO_BTN_COLOR_BORDER);
          btnrec->SetMustReDraw(true);
          GEN_USERINTERFACE.Elements_SetToRedraw(btnrec, true);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_UpdateTimeline()
* @brief      Updates playback progress bar and time labels.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_UpdateTimeline()
{
  XSTRING cur;
  XSTRING tot;

  XDWORD frame    = preview_playback ? preview_playback->GetFrame()    : 0;
  XDWORD nframes  = preview_playback ? preview_playback->GetNFrames()  : 0;
  XDWORD fps      = preview_playback ? preview_playback->GetFrameRate() : GRPVIDEOFILE_DEFAULTFRAMERATE;
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;

  FormatTimeMMSS(frame, fps, cur);
  FormatTimeMMSS(nframes ? (nframes - 1) : 0, fps, tot);

  UI_SetText(NL("play_time_cur"), cur.Get());
  UI_SetText(NL("play_time_tot"), tot.Get());

  if(play_progress)
    {
      float level = 0.0f;
      if(nframes > 1) level = (100.0f * (float)frame) / (float)(nframes - 1);
      play_progress->SetLevel(level);
      GEN_USERINTERFACE.Elements_SetToRedraw(play_progress);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_UpdateRecordingsRows()
* @brief      Fills the recordings table rows from videofiles.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_UpdateRecordingsRows()
{
  XSTRING count;
  count.Format(NL("%u videos"), videofiles.GetSize());
  UI_SetText(NL("recs_count"), count.Get());

  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  const double step   = (double)(UI_VIDEO_REC_ROW_HEIGHT + UI_VIDEO_REC_ROW_GAP);
  const double pad    = 4.0;
  double       list_h = 230.0;
  if(recslist && recslist->GetBoundaryLine() && recslist->GetBoundaryLine()->height > 1.0)
    list_h = recslist->GetBoundaryLine()->height;

  XDWORD nvideos = videofiles.GetSize();
  if(nvideos > (XDWORD)UI_VIDEO_REC_ROWS) nvideos = (XDWORD)UI_VIDEO_REC_ROWS;

  for(int c=0; c<UI_VIDEO_REC_ROWS; c++)
    {
      UI_ELEMENT* row = rec_rows[c];
      if(!row || !row->GetBoundaryLine()) continue;

      if((XDWORD)c >= nvideos || !videofiles.Get((XDWORD)c))
        {
          // Park unused XML slots inside the viewport. Their authored negative ypos would
          // otherwise inflate ResolveScrollPolicy's content height (32-slot list → huge empty scroll).
          row->GetBoundaryLine()->width  = 0.0;
          row->GetBoundaryLine()->height = 0.0;
          row->GetBoundaryLine()->y      = pad;
          row->SetSelected(false);
          row->SetVisible(false);
          GEN_USERINTERFACE.Elements_SetToRedraw(row);
          continue;
        }

      XSTRING* filename = videofiles.Get((XDWORD)c);
      XSTRING  fecha;
      XSTRING  hora;
      XSTRING  size;
      ParseVideoFileMeta(filename->Get(), fecha, hora, size);

      XSTRING nfecha;  nfecha.Format(NL("rec_%d_fecha"), c);
      XSTRING nhora;   nhora.Format(NL("rec_%d_hora"), c);
      XSTRING ndur;    ndur.Format(NL("rec_%d_dur"), c);
      XSTRING nsize;   nsize.Format(NL("rec_%d_size"), c);
      XSTRING nname;   nname.Format(NL("rec_%d_name"), c);
      XSTRING nestado; nestado.Format(NL("rec_%d_estado"), c);

      UI_SetText(nfecha.Get(), fecha.Get());
      UI_SetText(nhora.Get(), hora.Get());
      UI_SetText(ndur.Get(), NL("--:--"));
      UI_SetText(nsize.Get(), size.Get());
      UI_SetText(nname.Get(), filename->Get());

      bool selected = ((XDWORD)c == videoselected) && (videoselected < videofiles.GetSize());
      UI_SetText(nestado.Get(), selected ? NL("Seleccionado") : NL("Disponible"));

      // Authored width 1344; keep clear of list right edge / panel RoundRect AA.
      double row_w = 1344.0;
      if(recslist && recslist->GetBoundaryLine())
        {
          row_w = recslist->GetBoundaryLine()->width - 16.0;
          if(row_w < 1.0) row_w = 1.0;
        }
      const double row_h = (double)UI_VIDEO_REC_ROW_HEIGHT;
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
* @fn         bool UI_VIDEO::UI_ApplyRecordingsSelectionChrome()
* @brief      Latches UI_System-style selected/preselect state on recording rows + label colors.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_ApplyRecordingsSelectionChrome()
{
  XDWORD nvideos = videofiles.GetSize();
  if(nvideos > (XDWORD)UI_VIDEO_REC_ROWS) nvideos = (XDWORD)UI_VIDEO_REC_ROWS;

  for(int c=0; c<UI_VIDEO_REC_ROWS; c++)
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
      // fill/chrome off — DrawFramedPanelBackground RoundRect and ACTIVE/PRESELECT rings on the
      // button AABB eat panel_recs edges (picos) and bake damage into FormBackdrop on console expand.
      if(row->GetBackgroundColor())
        {
          row->GetBackgroundColor()->SetFromString(UI_VIDEO_REC_COLOR_IDLE);
          row->GetBackgroundColor()->SetAlpha(0);
          row->SetBackgroundColorSet(false);
        }
      row->SetRoundRect(0);
      UI_ELEMENT_OPTION* opt = dynamic_cast<UI_ELEMENT_OPTION*>(row);
      if(opt) opt->SetVisibleLimitType(UI_ELEMENT_OPTION_VISIBLE_LIMIT_NONE);

      // Text cells: ink only (no opaque text backdrop) — wash shows through like UI_System nav-label.
      static XCHAR* cols[] = { NL("fecha"), NL("hora"), NL("dur"), NL("size"), NL("name"), NL("estado") };
      for(XDWORD i=0; i<(XDWORD)(sizeof(cols)/sizeof(cols[0])); i++)
        {
          XSTRING ncell; ncell.Format(NL("rec_%d_%s"), c, cols[i]);
          UI_ELEMENT_TEXT* cell = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(ncell.Get(), UI_ELEMENT_TYPE_TEXT);
          if(!cell || !cell->GetColor()) continue;
          bool is_estado = (i == 5);
          if(selected)      cell->GetColor()->SetFromString(UI_VIDEO_REC_COLOR_LABEL_SEL);
          else if(is_estado) cell->GetColor()->SetFromString(UI_VIDEO_REC_COLOR_LABEL_IDLE);
          else               cell->GetColor()->SetFromString(NL("236,240,245"));
          cell->GetColor()->SetAlpha(255);
          cell->SetColorSet(true);
          cell->SetBackgroundColorSet(false);
          GEN_USERINTERFACE.Elements_SetToRedraw(cell);
        }

      // Do not force Option redraw — avoid GEN RoundRect plates; text cells carry the dirty flag.
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UI_PaintRecordingsRowBackgrounds(GRP2DCANVAS* canvas)
* @brief      Paints list row plates (select/idle) under text — backup when Option draw skips fill.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UI_PaintRecordingsRowBackgrounds(GRP2DCANVAS* canvas)
{
  if(!canvas) return false;

  UI_ELEMENT* recslist = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
  if(!recslist || !recslist->GetBoundaryLine()) return false;

  // Same list-relative geometry as UI_RecsHitTest (row boundary Y is double-offset / unusable).
  const double step   = (double)(UI_VIDEO_REC_ROW_HEIGHT + UI_VIDEO_REC_ROW_GAP);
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
  if(nvideos > (XDWORD)UI_VIDEO_REC_ROWS) nvideos = (XDWORD)UI_VIDEO_REC_ROWS;

  // Clip to list viewport (GEN/AGG: left, bottom, right, top). Inset 1px so AA cannot nick
  // panel_recs' right border / rounded corner tips.
  XRECT clip_saved;
  canvas->GetClipBox(clip_saved);
  canvas->SetClipBox(list_x + 1.0, list_y - 1.0, list_x + list_w - 1.0, list_top + 1.0);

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
      // Idle matches color_panel — skip fill (avoids RoundRect AA stacking on every row).
      if(!selected && !hovered) continue;

      double h = (double)UI_VIDEO_REC_ROW_HEIGHT;
      double x = 0.0;
      double y = 0.0;
      double w = 0.0;
      double top = 0.0;
      if(!UI_RecsRowPlateRect(row, c, list_x, list_top, list_h, list_w, scroll_x, scroll_y, pad, step, x, y, top, w, h))
        continue;
      if(!UI_RecsRowIntersectsList(top, y, list_top, list_y))
        continue;

      GRP2DCOLOR_RGBA8* fill = selected ? &fill_sel : &fill_hover;

      canvas->SetFillColor(fill);
      canvas->SetLineColor(&line_none);
      canvas->SetLineWidth(0.0f);
      // Sharp rect — RoundRect AA on the plate right edge was leaving picos on panel_recs.
      canvas->Rectangle(x, y, x + w, top, true);

      // 4px left accent bar like form.nav-row:selected .nav-accent-mark
      if(selected)
        {
          canvas->SetFillColor(&accent);
          canvas->Rectangle(x, y, x + UI_VIDEO_REC_ACCENT_WIDTH, top, true);
        }
    }

  canvas->SetClipBox(clip_saved);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::BlitScaled(GRP2DCANVAS* canvas, UI_ELEMENT* target, GRPBITMAP* source, GRPBITMAP*& scaledcache)
* @brief      Scales source into the preview form size and blits it.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::BlitScaled(GRP2DCANVAS* canvas, UI_ELEMENT* target, GRPBITMAP* source, GRPBITMAP*& scaledcache)
{
  if(!canvas || !target || !source) return false;

  int tw = UI_VIDEO_PREVIEW_WIDTH;
  int th = UI_VIDEO_PREVIEW_HEIGHT;

  UI_BOUNDARYLINE* box = target->GetBoundaryLine();
  if(box && box->width > 0.0 && box->height > 0.0)
    {
      tw = (int)box->width;
      th = (int)box->height;
    }
  if(tw < 1 || th < 1) return false;

  // Letterbox fit into 16:9 preview.
  float sx = (float)tw / (float)source->GetWidth();
  float sy = (float)th / (float)source->GetHeight();
  float s  = (sx < sy) ? sx : sy;
  int   dw = (int)((float)source->GetWidth()  * s);
  int   dh = (int)((float)source->GetHeight() * s);
  if(dw < 1) dw = 1;
  if(dh < 1) dh = 1;

  if(scaledcache) GRPFACTORY::GetInstance().DeleteBitmap(scaledcache);
  scaledcache = GRPFACTORY::GetInstance().CreateBitmap(source->GetWidth(), source->GetHeight(), source->GetMode());
  if(!scaledcache) return false;

  if(!scaledcache->CopyFrom(source)) return false;
  if(!scaledcache->Scale(dw, dh)) return false;

  // GEN UI: GetYPosition() is the BOTTOM edge; EdgeTop = y - height (Y grows downward from top of screen).
  // PutBitmap y = TOP of the letterboxed image.
  double x = target->GetXPosition() + (tw - dw) / 2.0;
  double y = (target->GetYPosition() - th) + (th - dh) / 2.0;
  canvas->PutBitmapNoAlpha(x, y, scaledcache);

  if(target == preview_camera)
    {
      cam_img_x = x; cam_img_y = y; cam_img_w = (double)dw; cam_img_h = (double)dh;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::DrawFrame()
* @brief      Draws the current frame (UI + camera/playback previews).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::DrawFrame()
{  
  GRPSCREEN* screen = GetMainScreen();
  if(!screen) return false; 

  GRPVIEWPORT* viewport = screen->GetViewport(APPLICATION_GUI_VIDEO_VIEWPORT_ID);
  if(!viewport) return false;

  GRP2DCANVAS* canvas = viewport->GetCanvas();
  if(!canvas) return false;

  #ifdef DEBUG_ACTIVE
  canvas->ReleaseDrawFramerate();
  #endif

  UI_UpdateStatus();
  UI_UpdateTimeline();

  // Same compose path as UI_System: restore rebuild areas, then paint dirty UI.
  // Buttons with roundrect/border now use DrawFramedPanelBackground via DrawBackgroundColor
  // (GEN) — no UI_Video overpaint needed for transport frames.
  canvas->RebuildAllAreas();
  GEN_USERINTERFACE.Elements_RebuildDrawAreas();
  GEN_USERINTERFACE.Update();

  // List selection overpaint runs after Update and would stamp ink ON TOP of an expanded
  // console (looked "transparent"). Skip while the console owns the foot of the screen.
  if(!console_expanded)
    {
      UI_PaintRecordingsRowBackgrounds(canvas);
      {
        UI_LAYOUT*     layout     = GEN_USERINTERFACE.Layouts_Get(NL("video"));
        UI_SKIN*       skin       = layout ? layout->GetSkin() : NULL;
        UI_SKINCANVAS* skincanvas = (skin && skin->GetDrawMode() == UI_SKIN_DRAWMODE_CANVAS) ? (UI_SKINCANVAS*)skin : NULL;
        UI_ELEMENT*    recslist   = GEN_USERINTERFACE.Element_Get(NL("recs_list"), UI_ELEMENT_TYPE_FORM);
        XDWORD nvideos = videofiles.GetSize();
        if(nvideos > (XDWORD)UI_VIDEO_REC_ROWS) nvideos = (XDWORD)UI_VIDEO_REC_ROWS;
        if(skin && recslist && recslist->GetBoundaryLine())
          {
            const double step     = (double)(UI_VIDEO_REC_ROW_HEIGHT + UI_VIDEO_REC_ROW_GAP);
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

            for(int c=0; c<UI_VIDEO_REC_ROWS; c++)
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
  Camera_UpdatePreview(canvas);
  Videos_UpdatePlayback(canvas);

  // Meta pills on the video image (titles/status stay in live_hdr/play_hdr).
  UI_DrawPreviewOverlays();

  // Camera blit is outside rebuild areas — re-dirty so neighbors restore correctly.
  if(preview_camera) GEN_USERINTERFACE.Elements_SetToRedraw(preview_camera, true);

  #ifdef DEBUG_ACTIVE
  // Bottom-right, same contract as XTraceMonitor (auto X + baseline near foot).
  canvas->DrawFramerate(screen, GRP2DCANVASTYPE_DRAWFRAMERATE_ADJUSTSCREEN, (double)(screen->GetHeight() - 7));
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Camera_Enum()
* @brief      Enumerates cameras and fills the selection combo.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_Enum()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(cameraenum)
    {
      GEN_DIOFACTORY.DeleteCameraEnumDevices(cameraenum);
      cameraenum = NULL;
    }

  cameraenum = GEN_DIOFACTORY.CreateCameraEnumDevices();
  if(!cameraenum) return false;

  cameraenum->Search();

  if(combo_cameras)
    {
      combo_cameras->ClearItems();

      XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum->GetDevices();
      XDWORD                     n       = devices ? devices->GetSize() : 0;

      for(XDWORD c=0; c<n; c++)
        {
          DIOCAMERADEVICE* device = devices->Get(c);
          if(!device) continue;

          XSTRING display;
          XSTRING value;

          display = (*device->GetName());
          if(display.IsEmpty()) display = (*device->GetID());
          value = (*device->GetID());

          combo_cameras->AddItem(display, value);
        }

      if(n > 0)
        {
          DIOCAMERADEVICE* first = devices->Get(0);
          if(first)
            {
              cameraselectedid = (*first->GetID());
              if(combo_cameras->GetText()) combo_cameras->GetText()->Set(first->GetName()->Get());
            }

          if(combo_cameras->GetLayout()) combo_cameras->EnsureMenu(combo_cameras->GetLayout());
        }
       else
        {
          if(combo_cameras->GetText()) combo_cameras->GetText()->Set(NL("(no cameras)"));
        }
    }

  return Camera_OpenSelected();

  #else

  if(combo_cameras && combo_cameras->GetText())
    {
      combo_cameras->GetText()->Set(NL("(camera feature off)"));
    }

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Camera_OpenSelected()
* @brief      Opens / activates the selected camera.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_OpenSelected()
{
  #ifdef DIO_CAMERA_ACTIVE

  Camera_Close();

  if(cameraselectedid.IsEmpty()) return false;

  DIOCAMERACONFIG config;
  config.SetType(DIOCAMERA_TYPE_USB_WEB);
  (*config.GetDeviceID()) = cameraselectedid;
  config.SetWidth(UI_VIDEO_CAM_DEFAULT_WIDTH);
  config.SetHeight(UI_VIDEO_CAM_DEFAULT_HEIGHT);
  config.SetFPS(UI_VIDEO_CAM_DEFAULT_FPS);
  config.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);

  camera = GEN_DIOFACTORY.CreateCamera(&config);
  if(!camera) return false;

  if(!camera->Ini())
    {
      GEN_DIOFACTORY.DeleteCamera(camera);
      camera = NULL;
      return false;
    }

  if(!camera->Activate())
    {
      camera->End();
      GEN_DIOFACTORY.DeleteCamera(camera);
      camera = NULL;
      return false;
    }

  camerawidth  = UI_VIDEO_CAM_DEFAULT_WIDTH;
  cameraheight = UI_VIDEO_CAM_DEFAULT_HEIGHT;
  cameralastseq = 0;

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Camera_Close()
* @brief      Closes the active camera.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_Close()
{
  #ifdef DIO_CAMERA_ACTIVE

  Camera_StopRecord();

  if(camera)
    {
      if(camera->IsActive()) camera->Deactivate();
      camera->End();
      GEN_DIOFACTORY.DeleteCamera(camera);
      camera = NULL;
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

  cameralastseq = 0;

  return true;

  #else

  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Camera_UpdatePreview(GRP2DCANVAS* canvas)
* @brief      Blits the latest camera frame into the camera preview area.
* @ingroup    EXAMPLES
*
* @param[in]  canvas : Destination canvas.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_UpdatePreview(GRP2DCANVAS* canvas)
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
      if(camerabmp && preview_camera)
        {
          BlitScaled(canvas, preview_camera, camerabmp, camerapreviewbmp);
        }
      return true;
    }

  cameralastseq = frame.GetSequence();
  camerawidth   = frame.GetWidth();
  cameraheight  = frame.GetHeight();

  XDWORD need = camerawidth * cameraheight * 3;

  if(!camerabmp || (XDWORD)camerabmp->GetWidth() != camerawidth || (XDWORD)camerabmp->GetHeight() != cameraheight)
    {
      if(camerabmp) GRPFACTORY::GetInstance().DeleteBitmap(camerabmp);
      camerabmp = GRPFACTORY::GetInstance().CreateBitmap((int)camerawidth, (int)cameraheight, GRPPROPERTYMODE_24_RGB_888);
      if(!camerabmp) return false;
    }

  if(frame.GetBuffer()->GetSize() < need) return false;
  if((XDWORD)camerabmp->GetBufferSize() < need) return false;

  memcpy(camerabmp->GetBuffer(), frame.GetBuffer()->Get(), need);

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
* @fn         bool UI_VIDEO::BuildRecordFileName(XPATH& outpath)
* @brief      Builds assets/videos/YYYYMMDD_HHMMSS.mp4 path.
* @ingroup    EXAMPLES
*
* @param[out] outpath : Full output path.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::BuildRecordFileName(XPATH& outpath)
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
* @fn         bool UI_VIDEO::Camera_StartRecord()
* @brief      Starts recording camera frames to assets/videos with date-time filename.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_StartRecord()
{
  #if defined(DIO_CAMERA_ACTIVE) && defined(GRP_VIDEO_FILE_MP4_ACTIVE)

  if(recording) return true;
  if(!camera || !camera->IsActive()) return false;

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

  camerawidth  = frame.GetWidth();
  cameraheight = frame.GetHeight();

  XPATH outpath;
  if(!BuildRecordFileName(outpath)) return false;

  GRPVIDEOFILE_PROPERTYS props;
  props.width     = camerawidth;
  props.height    = cameraheight;
  props.framerate = UI_VIDEO_CAM_DEFAULT_FPS;
  props.bitrate   = 1500000;
  props.quality   = 75;
  props.codecstr  = NL("H264");

  recordfile = GRPVIDEOFILE::CreateByExtension(outpath.Get());
  if(!recordfile) return false;

  if(!recordfile->Create(outpath.Get(), props))
    {
      GRPVIDEOFILE::DeleteInstance(recordfile);
      recordfile = NULL;
      return false;
    }

  recording = true;

  if(!camerabmp || (XDWORD)camerabmp->GetWidth() != camerawidth || (XDWORD)camerabmp->GetHeight() != cameraheight)
    {
      if(camerabmp) GRPFACTORY::GetInstance().DeleteBitmap(camerabmp);
      camerabmp = GRPFACTORY::GetInstance().CreateBitmap((int)camerawidth, (int)cameraheight, GRPPROPERTYMODE_24_RGB_888);
    }

  XDWORD need = camerawidth * cameraheight * 3;
  if(camerabmp && frame.GetBuffer()->GetSize() >= need && (XDWORD)camerabmp->GetBufferSize() >= need)
    {
      memcpy(camerabmp->GetBuffer(), frame.GetBuffer()->Get(), need);
      recordfile->AddBitmapFrame(camerabmp);
    }

  cameralastseq = frame.GetSequence();

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[UI_Video] Recording -> %s"), outpath.Get());
  {
    XSTRING msg;
    msg.Format(NL("Grabacion iniciada: %s"), outpath.Get());
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, msg.Get());
  }

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Camera_StopRecord()
* @brief      Stops recording and refreshes the video list.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_StopRecord()
{
  if(!recording && !recordfile) return true;

  if(recordfile)
    {
      recordfile->Close();
      GRPVIDEOFILE::DeleteInstance(recordfile);
      recordfile = NULL;
    }

  recording = false;

  UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_GREEN, NL("Grabacion finalizada."));
  Videos_RefreshList();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Camera_UpdateRecord()
* @brief      Appends new camera frames while recording.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Camera_UpdateRecord()
{
  #ifdef DIO_CAMERA_ACTIVE

  if(!recording || !recordfile || !camera) return false;

  DIOCAMERAFRAME frame;
  if(!camera->GetLastFrame(frame)) return false;
  if(!frame.GetBuffer() || !frame.GetBuffer()->GetSize()) return false;
  if(frame.GetPixelFormat() != DIOCAMERA_PIXELFORMAT_RGB24) return false;
  if(frame.GetSequence() == cameralastseq) return true;
  if(frame.GetWidth() != camerawidth || frame.GetHeight() != cameraheight) return false;

  cameralastseq = frame.GetSequence();

  XDWORD need = camerawidth * cameraheight * 3;
  if(!camerabmp) return false;
  if(frame.GetBuffer()->GetSize() < need) return false;
  if((XDWORD)camerabmp->GetBufferSize() < need) return false;

  memcpy(camerabmp->GetBuffer(), frame.GetBuffer()->Get(), need);
  recordfile->AddBitmapFrame(camerabmp);

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_RefreshList()
* @brief      Scans assets/videos for AVI/MP4 and fills the combo.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_RefreshList()
{
  Videos_Close();

  videofiles.DeleteContents();
  videofiles.DeleteAll();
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

  if(combo_videos && videofiles.GetSize() > 0 && combo_videos->GetText())
    {
      combo_videos->GetText()->Set(videofiles.Get(0)->Get());
    }

  UI_UpdateRecordingsRows();

  // Selected row must show its first frame in REPRODUCCION while idle (not only after a click).
  if(videofiles.GetSize() > 0)
    {
      Videos_OpenIndex(0);
    }
   else if(preview_playback)
    {
      GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_OpenSelected()
* @brief      Opens the video selected in the combo for playback.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_OpenSelected()
{
  return Videos_OpenIndex(videoselected);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_OpenIndex(XDWORD index)
* @brief      Opens a recordings-list entry by index.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_OpenIndex(XDWORD index)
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
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, NL("play_preview no disponible"));
      UI_UpdateRecordingsRows();
      return false;
    }

  if(!preview_playback->Open(xpath.Get()))
    {
      XSTRING msg;
      msg.Format(NL("Error al abrir: %s"), xpath.Get());
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, msg.Get());
      UI_UpdateRecordingsRows();
      return false;
    }

  XDWORD nframes = preview_playback->GetNFrames();
  XDWORD fps     = preview_playback->GetFrameRate();
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;

  UI_UpdateRecordingsRows();
  UI_UpdateTimeline();
  UI_UpdatePreviewOverlays();

  // Refresh duration column for selected row when known.
  if(index < UI_VIDEO_REC_ROWS)
    {
      XSTRING ndur;
      XSTRING dur;
      ndur.Format(NL("rec_%d_dur"), (int)index);
      FormatTimeMMSS(nframes ? (nframes - 1) : 0, fps, dur);
      UI_SetText(ndur.Get(), dur.Get());
    }

  if(!nframes)
    {
      XSTRING msg;
      msg.Format(NL("Video sin fotogramas: %s"), name->Get());
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, msg.Get());
      return false;
    }

  if(!preview_playback->GetFrameBitmap())
    {
      XSTRING msg;
      msg.Format(NL("No se pudo leer el primer fotograma: %s"), name->Get());
      UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_RED, msg.Get());
    }

  {
    XSTRING msg;
    msg.Format(NL("Seleccionado: %s"), name->Get());
    UI_ConsoleLog(UI_ELEMENT_CONSOLE_COLOR_BLUE, msg.Get());
  }

  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_Close()
* @brief      Closes the playback video.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_Close()
{
  if(preview_playback) preview_playback->Close();

  play_img_x = play_img_y = play_img_w = play_img_h = 0.0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_UpdatePlayback(GRP2DCANVAS* canvas)
* @brief      Syncs playback overlay rect / timeline after UI_ELEMENT_VIDEO drew.
* @ingroup    EXAMPLES
*
* @param[in]  canvas : Destination canvas (unused; draw is owned by the element).
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_UpdatePlayback(GRP2DCANVAS* canvas)
{
  (void)canvas;

  if(!preview_playback) return false;

  // Sync app overlay rect + timeline after the skin drew / advanced the element.
  preview_playback->GetBlitRect(play_img_x, play_img_y, play_img_w, play_img_h);
  UI_UpdateTimeline();

  // Keep the open clip dirty every tick (PLAY or STOP): UI_DrawPreviewOverlays paints alpha
  // pills on top of the letterboxed frame. Without a per-frame element redraw the rebuild area
  // would not restore the clean frame and those pills would stack — same reason the old path
  // re-dirtied play_preview after BlitScaled.
  if(preview_playback->IsOpen())
    {
      GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
    }

  return preview_playback->IsOpen();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_SelectRelative(int delta)
* @brief      Moves selection in the recordings list and opens it.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_SelectRelative(int delta)
{
  if(!videofiles.GetSize()) return false;

  int next = (int)videoselected + delta;
  if(next < 0) next = 0;
  if(next >= (int)videofiles.GetSize()) next = (int)videofiles.GetSize() - 1;

  return Videos_OpenIndex((XDWORD)next);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_Play()
* @brief      Starts or resumes playback.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_Play()
{
  if(!preview_playback || !preview_playback->IsOpen())
    {
      if(!Videos_OpenSelected()) return false;
    }

  if(!preview_playback) return false;

  bool ok = preview_playback->Play();
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_Pause()
* @brief      Pauses playback.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_Pause()
{
  if(!preview_playback) return false;

  bool ok = preview_playback->Pause();
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_Stop()
* @brief      Stops playback and rewinds to the first frame.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_Stop()
{
  if(!preview_playback) return false;

  bool ok = preview_playback->Stop();
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  UI_UpdateTimeline();
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::Videos_SeekRelative(int seconds)
* @brief      Seeks playback relative to the current frame.
* @ingroup    EXAMPLES
*
* @param[in]  seconds : Signed seconds to seek.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::Videos_SeekRelative(int seconds)
{
  if(!preview_playback || !preview_playback->IsOpen() || !preview_playback->GetNFrames()) return false;

  XDWORD fps = preview_playback->GetFrameRate();
  if(!fps) fps = GRPVIDEOFILE_DEFAULTFRAMERATE;

  int delta = seconds * (int)fps;
  int next  = (int)preview_playback->GetFrame() + delta;
  int nframes = (int)preview_playback->GetNFrames();

  if(next < 0) next = 0;
  if(next >= nframes) next = nframes - 1;

  bool ok = preview_playback->SetFrame((XDWORD)next);
  if(preview_playback->GetXTimerPlay()) preview_playback->GetXTimerPlay()->Reset();
  GEN_USERINTERFACE.Elements_SetToRedraw(preview_playback, true);
  UI_UpdateTimeline();
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_VIDEO::UserInterface_CFGChromes(GRPSCREEN* screen)
* @brief      Configures GEN standard Windows Custom Chrome (defaultwindowschromes.zip).
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen that receives the chromes configuration.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UserInterface_CFGChromes(GRPSCREEN* screen)
{
  if(!screen) return false;

  // Same pattern as UI_System: defaultwindowschromes.zip under UI_LAYOUTS (layout name "chrome").
  GRPSCREENCFGCHROMES cfgchromes;

  #ifdef GRP_SCREEN_CUSTOMCHROMES_ACTIVE

  // Custom chrome from assets/ui_layouts/defaultwindowschromes.zip (UI_System bundle).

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
* @fn         bool UI_VIDEO::UserInterface_ElementSelected(UI_ELEMENT* element)
* @brief      Processes the selected user interface element (chrome roles + app buttons).
* @ingroup    EXAMPLES
*
* @param[in]  element : User interface element to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_VIDEO::UserInterface_ElementSelected(UI_ELEMENT* element)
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

  if(!element->GetName()) return true;

  XSTRING* ename = element->GetName();

  if(!ename->Compare(NL("btn_record"), true))
    {
      if(recording) Camera_StopRecord();
       else         Camera_StartRecord();
    }
  else if(!ename->Compare(NL("btn_stoprec"), true))
    {
      Camera_StopRecord();
    }
  else if(!ename->Compare(NL("btn_rewind"), true))
    {
      Videos_SeekRelative(-UI_VIDEO_SEEK_SECONDS);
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
      Videos_SeekRelative(UI_VIDEO_SEEK_SECONDS);
    }
  else if(!ename->Compare(NL("btn_prev"), true))
    {
      Videos_SelectRelative(-1);
    }
  else if(!ename->Compare(NL("btn_next"), true))
    {
      Videos_SelectRelative(1);
    }
  else if(!ename->Compare(NL("btn_enlarge"), true) || !ename->Compare(NL("btn_fullscreen"), true))
    {
      if(GetMainScreen()) GetMainScreen()->Maximize(true);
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
              for(int i = 0; i < UI_VIDEO_REC_ROWS; i++)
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
          owner->ApplyMenuOption(element);
          if(owner == combo_cameras)
            {
              #ifdef DIO_CAMERA_ACTIVE
              if(cameraenum)
                {
                  XVECTOR<DIOCAMERADEVICE*>* devices = cameraenum->GetDevices();
                  XDWORD n = devices ? devices->GetSize() : 0;
                  for(XDWORD c=0; c<n; c++)
                    {
                      DIOCAMERADEVICE* device = devices->Get(c);
                      if(!device) continue;
                      if(!device->GetName()->Compare(owner->GetText()->Get(), true) ||
                         !device->GetID()->Compare(owner->GetText()->Get(), true))
                        {
                          cameraselectedid = (*device->GetID());
                          break;
                        }
                    }
                }
              Camera_OpenSelected();
              #endif
            }
           else if(owner == combo_videos && owner->GetText())
            {
              // Combo pick → same as list select: open + park on first frame while stopped.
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
* @fn         void UI_VIDEO::HandleEvent_UserInterface(UI_XEVENT* event)
* @brief      Handles user interface events.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_VIDEO::HandleEvent_UserInterface(UI_XEVENT* event)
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
* @fn         void UI_VIDEO::HandleEvent_Graphics(GRPXEVENT* event)
* @brief      Handles graphics events.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_VIDEO::HandleEvent_Graphics(GRPXEVENT* event)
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
* @fn         void UI_VIDEO::HandleEvent(XEVENT* xevent)
* @brief      Handles an event.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_VIDEO::HandleEvent(XEVENT* xevent)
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
* @fn         void UI_VIDEO::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_VIDEO::Clean()
{
  xtimer            = NULL;

  for(int c=0; c<UI_VIDEO_BUTTON_MAX; c++)
    {
      button[c] = NULL;
    }

  cursor            = NULL;
  exitapp           = false;

  combo_cameras     = NULL;
  combo_videos      = NULL;
  preview_camera    = NULL;
  preview_playback  = NULL;
  play_progress         = NULL;
  log_console           = NULL;
  console_expanded             = false;
  console_foot_y               = 0.0;
  console_gap_cleanup_frames   = 0;

  for(int c=0; c<UI_VIDEO_REC_ROWS; c++)
    {
      rec_rows[c] = NULL;
    }
  recs_preselect    = -1;

  cameraenum        = NULL;
  camera            = NULL;
  camerabmp         = NULL;
  camerapreviewbmp  = NULL;
  cameralastseq     = 0;
  camerawidth       = 0;
  cameraheight      = 0;
  cam_img_x = cam_img_y = cam_img_w = cam_img_h = 0.0;

  recordfile        = NULL;
  recording         = false;

  videoselected     = 0;
  play_img_x = play_img_y = play_img_w = play_img_h = 0.0;
}




