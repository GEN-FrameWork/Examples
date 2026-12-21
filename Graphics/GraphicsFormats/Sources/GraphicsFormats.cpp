/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GraphicsFormats.cpp
* 
* @class      GRAPHICSFORMATS
* @brief      Graphics Formats Example class (SVG, DXF, PNG sequence, JPG, MP4)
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

#include "GraphicsFormats.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "VersionFrameWork.h"

#include "XPath.h"
#include "XDateTime.h"
#include "XTimer.h"
#include "XFactory.h"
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
#include "XThreadCollected.h"
#include "XThread.h"
#include "XTrace.h"

#include "HashMD5.h"

#include "DIOFactory.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamIPLocalEnumDevices.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIP.h"

#include "DIOWebClient_XEvent.h"
#include "DIOWebClient.h"

#include "DIOCheckTCPIPConnections.h"
#include "DIOCheckInternetConnection.h"

#include "DIOScraperWeb.h"
#include "DIOScraperWebPublicIP.h"
#include "DIOScraperWebGeolocationIP.h"
#include "DIOScraperWebUserAgentID.h"

#include "GRP2DCanvas.h"
#include "GRP2DPath.h"
#include "GRPScreenCFGChromes.h"
#include "GRPScreen.h"
#include "GRPViewPort.h"
#include "GRPBitmap.h"
#include "GRPBitmapSequence.h"
#include "GRPBitmapFile.h"
#include "GRPBitmapFileJPG.h"
#include "GRPVideoFile.h"
#include "GRPVideoFileAVI.h"
#include "GRPVectorFile.h"
#include "GRPXEvent.h"

#ifdef GRP_VECTOR_FILE_DXF_ACTIVE
#include "GRPVectorFileDXF.h"
#include "GRPVectorFileDXFTextSection.h"
#include "GRPVectorFileDXFTextSectionHeader.h"
#include "GRPVectorFileDXFTextSectionEntities.h"
#endif

#ifdef SND_ACTIVE
#include "SNDFactory.h"
#include "SNDItem.h"
#endif

#include "INPManager.h"

#include "UI_XEvent.h"
#include "UI_Manager.h"
#include "UI_Element.h"
#include "UI_Element_Text.h"
#include "UI_Element_Video.h"
#include "UI_Element_Animation.h"
#include "UI_Element_Option.h"
#include "UI_Element_Menu.h"
#include "UI_Element_ListBox.h"
#include "UI_Element_Button.h"
#include "UI_Element_ProgressBar.h"
#include "UI_Element_ProgressRadial.h"
#include "UI_Element_ProgressImage.h"
#include "UI_SkinCanvas.h"

#include "APPFlowLog.h"
#include "APPFlowExtended.h"

#include "GraphicsFormats_CFG.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

 APPLICATIONCREATEINSTANCE(GRAPHICSFORMATS, graphicsformats)



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         GRAPHICSFORMATS::GRAPHICSFORMATS()
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
GRAPHICSFORMATS::GRAPHICSFORMATS() :  XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         GRAPHICSFORMATS::~GRAPHICSFORMATS()
* @brief      Destructor.
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
GRAPHICSFORMATS::~GRAPHICSFORMATS()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::InitFSMachine()
* @brief      Initializes the finite state machine.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::InitFSMachine()
{
  if(!AddState( GRAPHICSFORMATS_XFSMSTATE_NONE           ,
                GRAPHICSFORMATS_XFSMEVENT_INI            , GRAPHICSFORMATS_XFSMSTATE_INI          ,
                GRAPHICSFORMATS_XFSMEVENT_END            , GRAPHICSFORMATS_XFSMSTATE_END          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( GRAPHICSFORMATS_XFSMSTATE_INI            ,
                GRAPHICSFORMATS_XFSMEVENT_NONE           , GRAPHICSFORMATS_XFSMSTATE_NONE         ,
                GRAPHICSFORMATS_XFSMEVENT_END            , GRAPHICSFORMATS_XFSMSTATE_END          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( GRAPHICSFORMATS_XFSMSTATE_END            ,
                GRAPHICSFORMATS_XFSMEVENT_NONE           , GRAPHICSFORMATS_XFSMSTATE_NONE         ,
                GRAPHICSFORMATS_XFSMEVENT_INI            , GRAPHICSFORMATS_XFSMSTATE_INI          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::AppProc_Ini()
{
  XSTRING string;
  XSTRING stringresult;
  bool    status = false;

  //-------------------------------------------------------------------------------------------------

  GEN_SET_VERSION(APPLICATION_NAMEAPP, APPLICATION_NAMEFILE, APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, APPLICATION_OWNER, APPLICATION_YEAROFCREATION)

  Application_GetName()->Set(APPLICATION_NAMEAPP);

  SetInitOptions(APPFLOWGRAPHICS_INIOPTION_CREATEMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_SHOWMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_INPUT);

  //--------------------------------------------------------------------------------------------------

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);

  //--------------------------------------------------------------------------------------------------

  GEN_XPATHSMANAGER.AdjustRootPathDefault(APPFLOW_DEFAULT_DIRECTORY_ROOT);

  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS  , APPFLOW_DEFAULT_DIRECTORY_GRAPHICS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_FONTS     , APPFLOW_DEFAULT_DIRECTORY_FONTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, APPFLOW_DEFAULT_DIRECTORY_UI_LAYOUTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_VIDEOS    , APPFLOW_DEFAULT_DIRECTORY_VIDEOS);

  GEN_XPATHSMANAGER.CreateAllPathSectionOnDisk();

  //--------------------------------------------------------------------------------------------------

  InitFSMachine();

  //--------------------------------------------------------------------------------------

  xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer) return false;

  animtimer = GEN_XFACTORY.CreateTimer();
  if(!animtimer) return false;

  //--------------------------------------------------------------------------------------

  xrand = GEN_XFACTORY.CreateRand();
  if(!xrand) return false;

  xrand->Ini();  

  //--------------------------------------------------------------------------------------
  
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

  //--------------------------------------------------------------------------------------

  APPFLOW_CFG_SETAUTOMATICTRACETARGETS

  //--------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPStart(&APPFLOW_CFG);

  //--------------------------------------------------------------------------------------

  SetEvent(GRAPHICSFORMATS_XFSMEVENT_INI);

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::AppProc_FirstUpdate()
{
  //--------------------------------------------------------------------------------------

  INPDEVICE* inpdevice;

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
  if(inpdevice)
    {
      button[GRAPHICSFORMATS_BUTTON_UP]      = inpdevice->GetButton(INPBUTTON_ID_UP);
      button[GRAPHICSFORMATS_BUTTON_DOWN]    = inpdevice->GetButton(INPBUTTON_ID_DOWN);
      button[GRAPHICSFORMATS_BUTTON_LEFT]    = inpdevice->GetButton(INPBUTTON_ID_LEFT);
      button[GRAPHICSFORMATS_BUTTON_RIGHT]   = inpdevice->GetButton(INPBUTTON_ID_RIGHT);
      button[GRAPHICSFORMATS_BUTTON_SPACE]   = inpdevice->GetButton(INPBUTTON_ID_SPACE);
      button[GRAPHICSFORMATS_BUTTON_ESC]     = inpdevice->GetButton(INPBUTTON_ID_ESCAPE);
      button[GRAPHICSFORMATS_BUTTON_F1]      = inpdevice->GetButton(INPBUTTON_ID_F1);
      button[GRAPHICSFORMATS_BUTTON_F2]      = inpdevice->GetButton(INPBUTTON_ID_F2);
      button[GRAPHICSFORMATS_BUTTON_F5]      = inpdevice->GetButton(INPBUTTON_ID_F5);
      button[GRAPHICSFORMATS_BUTTON_F9]      = inpdevice->GetButton(INPBUTTON_ID_F9);
      button[GRAPHICSFORMATS_BUTTON_MINUS]   = inpdevice->GetButton(INPBUTTON_ID_WIIMOTE_MINUS);
      button[GRAPHICSFORMATS_BUTTON_PLUS]    = inpdevice->GetButton(INPBUTTON_ID_WIIMOTE_PLUS);

      button[GRAPHICSFORMATS_BUTTON_MOUSE]   = inpdevice->GetButton(INPBUTTON_ID_MOUSE_RIGHT);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
  if(inpdevice)
    {
      button[GRAPHICSFORMATS_BUTTON_MOUSE] = inpdevice->GetButton(INPBUTTON_ID_MOUSE_LEFT);
      cursor = inpdevice->GetCursor(0);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_TOUCHSCREEN);
  if(inpdevice)
    {     
      button[GRAPHICSFORMATS_BUTTON_TOUCHSCREEN] = inpdevice->GetButton(INPBUTTON_ID_TOUCHSCREEN);     
      cursor = inpdevice->GetCursor(0);
    }

  //--------------------------------------------------------------------------------------

  if(!Ini_UserInterface(true)) return false;

  if(animtimer) animtimer->Reset();

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::AppProc_Update()
{
  if(GetEvent()==GRAPHICSFORMATS_XFSMEVENT_NONE) // Not GEN_NEW event
    {
      switch(GetCurrentState())
        {
          case GRAPHICSFORMATS_XFSMSTATE_NONE     : break;

          case GRAPHICSFORMATS_XFSMSTATE_INI      : UpdateInput();
                                                    DrawFrame();
                                                    GetMainScreen()->UpdateViewports();
                                                    break;

          case GRAPHICSFORMATS_XFSMSTATE_END      : break;

        }
    }
   else //  New event
    {
      if(GetEvent()<GRAPHICSFORMATS_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case GRAPHICSFORMATS_XFSMSTATE_NONE : break;

              case GRAPHICSFORMATS_XFSMSTATE_INI  : break;

              case GRAPHICSFORMATS_XFSMSTATE_END  : break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::AppProc_End()
* @brief      Ends the application process.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::AppProc_End()
{
  XSTRING string;
  XSTRING stringresult;

  //--------------------------------------------------------------------------------------

  SetCurrentState(GRAPHICSFORMATS_XFSMSTATE_END);

  //--------------------------------------------------------------------------------------
  
  Ini_UserInterface(false);

  //--------------------------------------------------------------------------------------
  
  if(vectorfile)
    {
      GEN_DELETE vectorfile;
      vectorfile = NULL;
    }

  if(dxffile)
    {
      GEN_DELETE dxffile;
      dxffile = NULL;
    }

  //--------------------------------------------------------------------------------------

  if(jpgbitmap)
    {
      delete jpgbitmap;
      jpgbitmap = NULL;
    }

  if(svg_bg_bitmap)
    {
      delete svg_bg_bitmap;
      svg_bg_bitmap = NULL;
    }

  //--------------------------------------------------------------------------------------

  for(int c=0; c<2; c++)
    {
      if(pngsequence[c])
        {
          pngsequence[c]->DelAllSequence(true);
          delete pngsequence[c];
          pngsequence[c] = NULL;
        }
    }

  //--------------------------------------------------------------------------------------

  if(xrand)
    {
      GEN_XFACTORY.DeleteRand(xrand);
      xrand = NULL;  
    }

  //--------------------------------------------------------------------------------------

  if(animtimer)
    {
      GEN_XFACTORY.DeleteTimer(animtimer);
      animtimer = NULL;
    }

  if(xtimer)
    {
      GEN_XFACTORY.DeleteTimer(xtimer);
      xtimer = NULL;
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
* @fn         bool GRAPHICSFORMATS::UpdateInput()
* @brief      Updates the application input state.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::UpdateInput()
{
  int width  = GetMainScreen()->GetWidth();
  int height = GetMainScreen()->GetHeight();
  (void)width;

  static int cursor_x = 0;
  static int cursor_y = 0;

  int  now_cursor_x = 0;
  int  now_cursor_y = 0;
  bool edit_owned   = false;

  if(cursor)
    {
      now_cursor_x = (int)cursor->GetX();
      now_cursor_y = (int)height - (int)cursor->GetY();

      if(cursor->GetMotion()->IsReadyToTest(50))
        {
          cursor->GetMotion()->InvertYAxis(height);

          GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOTION, cursor->GetMotion());

          cursor->GetMotion()->Reset();
        }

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

      bool mouseheld = (button[GRAPHICSFORMATS_BUTTON_MOUSE] && button[GRAPHICSFORMATS_BUTTON_MOUSE]->IsPressed());
      if(mouseheld)
        {
          edit_owned = GEN_USERINTERFACE.EditText_OnPointer(now_cursor_x, now_cursor_y, true);
          if(edit_owned) cursor->GetMotion()->Reset();
        }
       else
        {
          edit_owned = GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, false);
        }

      if(button[GRAPHICSFORMATS_BUTTON_TOUCHSCREEN])
        {
          if(button[GRAPHICSFORMATS_BUTTON_TOUCHSCREEN]->IsPressed())
            {
              GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_CURSOR_MOVE, cursor_x, cursor_y);
              if(GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, true))
                {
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
              GEN_USERINTERFACE.EditText_OnPointer(cursor_x, cursor_y, false);
            }
        }

      if(button[GRAPHICSFORMATS_BUTTON_MOUSE] && button[GRAPHICSFORMATS_BUTTON_MOUSE]->IsPressedWithRelease())
        {
          if(!edit_owned)
            {
              edit_owned = GEN_USERINTERFACE.EditText_OnPointer(now_cursor_x, now_cursor_y, false);
            }

          if(!edit_owned)
            {
              GEN_USERINTERFACE.SendEvent(UI_XEVENT_TYPE_INPUT_SELECCTION, now_cursor_x, now_cursor_y);
            }

          cursor->GetMotion()->Reset();
        }
    }


  for(int c=0; c<GRAPHICSFORMATS_BUTTON_MOUSE; c++)
    {
      if(button[c])
        {
          if(button[c]->IsPressedWithRelease())
            {
              switch(c)
                {
                  case GRAPHICSFORMATS_BUTTON_F1      : break;

                  case GRAPHICSFORMATS_BUTTON_F2      : break;
                            
                  case GRAPHICSFORMATS_BUTTON_F5      : Ini_UserInterface(false);
                                                        Ini_UserInterface(true);                      
                                                        break;

                  case GRAPHICSFORMATS_BUTTON_F9      : break;

                  case GRAPHICSFORMATS_BUTTON_SPACE   : if(video_mp4)
                                                          {
                                                            video_mp4->Pause();
                                                            #ifdef SND_ACTIVE
                                                            if(mp4_audio)
                                                              {
                                                                if(video_mp4->GetState() == UI_ELEMENT_VIDEO_STATE_PAUSE)
                                                                  {
                                                                    GEN_SNDFACTORY.Sound_Pause(mp4_audio);
                                                                  }
                                                                 else if(video_mp4->GetState() == UI_ELEMENT_VIDEO_STATE_PLAY)
                                                                  {
                                                                    GEN_SNDFACTORY.Sound_Play(mp4_audio, NULL, SNDFACTORY_INLOOP);
                                                                  }
                                                              }
                                                            #endif
                                                          }
                                                        break;

                  case GRAPHICSFORMATS_BUTTON_ESC     : SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                        break;
                }
            }

          if(button[c]->IsPressed())
            {
              switch(c)
                {
                  case GRAPHICSFORMATS_BUTTON_UP      : 
                  case GRAPHICSFORMATS_BUTTON_DOWN    : break;    

                  case GRAPHICSFORMATS_BUTTON_LEFT    : break;
                  case GRAPHICSFORMATS_BUTTON_RIGHT   : break;
                }
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::Ini_Graphics(GRPSCREEN* screen)
* @brief      Initializes the graphics subsystem and loads SVG, DXF, JPG and PNG sequence assets.
* @ingroup    EXAMPLES
*
* @param[in]  screen : Screen where the graphics or user interface resources are created.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::Ini_Graphics(GRPSCREEN* screen)
{
  screen->SetWidth(GRAPHICSFORMATS_SCREEN_WIDTH);
  screen->SetHeight(GRAPHICSFORMATS_SCREEN_HEIGHT);

  UserInterface_CFGChromes(screen);

  //screen->Styles_Set(GRPSCREENSTYLE_TRANSPARENT);
  //screen->Styles_Set(GRPSCREENSTYLE_FULLSCREEN);
  
  screen->GetTitle()->Set(NL("Graphics Formats"));  
  screen->SetDesktopScreenSelected(GRPSCREENTYPE_DESKTOP_MAIN);

  GetMainScreen()->CreateViewport(GRPVIEWPORT_ID_MAIN, 0.0f, 0.0f, (float)screen->GetWidth(), (float)screen->GetHeight(), 0, 0, screen->GetWidth(), screen->GetHeight());

  //--------------------------------------------------------------------------------------
  // 1. SVG Vector (tiger.svg)

  XPATH pathvf;
 
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, pathvf);
  pathvf.Slash_Add();
  pathvf.Add(NL("tiger.svg"));
  
  vectorfile = GRPVECTORFILE::CreateInstance(pathvf);
  if(vectorfile)
    {
      vectorfile->Load();      
    }

  //--------------------------------------------------------------------------------------
  // 2. DXF (broadway-baker-plans.dxf) — black drawing on the white stage

  pathvf.Empty();
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, pathvf);
  pathvf.Slash_Add();
  pathvf.Add(NL("broadway-baker-plans.dxf"));

  dxf_render.SetBackgroundIsDark(false);
  dxf_render.SetForceColor(true, GRP2DCOLOR_RGBA8(0, 0, 0, 255));
  dxf_render.SetLineWidth(1.0);
  dxf_render.SetDrawText(true);

  dxffile = GRPVECTORFILE::CreateInstance(pathvf);
  if(dxffile)
    {
      dxffile->Load();
    }

  //--------------------------------------------------------------------------------------
  // 3. JPG Raster (parrot.jpg) & 4. PNG Sequence (gigolord_walk)

  GRPBITMAPFILE* bitmapfile = GEN_NEW GRPBITMAPFILE();
  if(bitmapfile)
    {
      XPATH xpath;

      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpath);
      xpath.Slash_Add();
      xpath.Add(NL("parrot.jpg"));

      jpgbitmap = bitmapfile->Load(xpath, screen->GetMode());

      // SVG stage background texture (centered 1:1 crop fitting inside stage_svg border)
      xpath.Empty();
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpath);
      xpath.Slash_Add();
      xpath.Add(NL("svg_bg_texture.jpg"));

      GRPBITMAP* raw_svg_bg = bitmapfile->Load(xpath, screen->GetMode());
      if(raw_svg_bg)
        {
          int target_w = (int)GRAPHICSFORMATS_SVG_STAGE_W;
          int target_h = (int)GRAPHICSFORMATS_SVG_STAGE_H;
          int src_w    = (int)raw_svg_bg->GetWidth();
          int src_h    = (int)raw_svg_bg->GetHeight();

          if((src_w >= target_w) && (src_h >= target_h))
            {
              GRPRECTINT crop;
              crop.x1 = (src_w - target_w) / 2;
              crop.y1 = (src_h - target_h) / 2;
              crop.x2 = crop.x1 + target_w;
              crop.y2 = crop.y1 + target_h;

              svg_bg_bitmap = raw_svg_bg->GetSubBitmap(crop);
              delete raw_svg_bg;
            }
           else
            {
              raw_svg_bg->Scale(target_w, target_h);
              svg_bg_bitmap = raw_svg_bg;
            }
        }

      xpath.Empty();
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpath);
      xpath.Slash_Add();
      xpath.Add(NL("gigolord_walk"));

      bitmapfile->SetPath(xpath);

      pngsequence[0] = bitmapfile->LoadSequence(NL("LF-WxWalk_01%02d.png"), 0);
      if(pngsequence[0])
        {
          pngsequence[1] = pngsequence[0]->Copy();
          if(pngsequence[1])
            {
              pngsequence[1]->Flip(true);
            }

          pngsequence[0]->AjustTime(12);
          pngsequence[0]->Play();

          if(pngsequence[1])
            {
              pngsequence[1]->AjustTime(12);
              pngsequence[1]->Play();
            }
        }

      delete bitmapfile;
    }
                                          
  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::Ini_UserInterface(bool on)
* @brief      Initializes or ends the user interface.
* @ingroup    EXAMPLES
*
* @param[in]  on : true to enable the operation; false to disable it.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::Ini_UserInterface(bool on)
{  
  if(!on)
    { 
      MP4Audio_Close();

      if(video_mp4)
        {
          video_mp4->Close();
          video_mp4 = NULL;
        }

      GEN_USERINTERFACE.SubscribeOutputEvents(false, this, &GEN_USERINTERFACE.GetInstance());
      GEN_USERINTERFACE.SubscribeInputEvents(false);
      GEN_USERINTERFACE.DelInstance();
   
      return true;
    }

  GRPSCREEN*    screen    = NULL;
  GRPVIEWPORT*  viewport  = NULL;
  GRP2DCANVAS*  canvas    = NULL;
  XPATH         xpath;
  
  screen = GetMainScreen();
  if(!screen)   
    {
      return false;
    } 

  viewport = screen->GetViewport(0);
  if(!viewport) 
    {
      return false;
    }

  canvas = viewport->GetCanvas();
  if(!canvas)   
    {
      return false;
    }
 
  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, xpath);
  xpath.Slash_Add();
  xpath.Add(NL("example/example.xml"));
    
  if(!GEN_USERINTERFACE.Load(xpath, screen, 0)) 
    {
      return false;
    }

  GEN_USERINTERFACE.SubscribeInputEvents(true);
  GEN_USERINTERFACE.SubscribeOutputEvents(true, this, &GEN_USERINTERFACE.GetInstance());   

  GEN_USERINTERFACE.Layout_PutBackground();

  // 4. MP4 Video (Big Buck Bunny.mp4) at native resolution
  video_mp4 = (UI_ELEMENT_VIDEO*)GEN_USERINTERFACE.Element_Get(NL("video_mp4"), UI_ELEMENT_TYPE_VIDEO);
  if(video_mp4)
    {
      XPATH mp4path;
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_VIDEOS, mp4path);
      mp4path.Slash_Add();
      mp4path.Add(NL("big_buck_bunny.mp4"));

      video_mp4->SetFitMode(UI_ELEMENT_VIDEO_FIT_CONTAIN);
      video_mp4->SetLoop(true);
      if(video_mp4->Open(mp4path.Get()))
        {
          MP4Audio_Open(mp4path.Get());

          video_mp4->Play();

          #ifdef SND_ACTIVE
          if(mp4_audio)
            {
              GEN_SNDFACTORY.Sound_SetVolume(mp4_audio, 100);
              if(GEN_SNDFACTORY.Sound_Play(mp4_audio, NULL, SNDFACTORY_INLOOP))
                {
                  // Drive video frames from the real OpenAL audio clock (AL_SEC_OFFSET) for exact lip-sync.
                  video_mp4->SetExternalClock(true);
                }
            }
          #endif
        }
    }

  UI_UpdateLegends();

  GEN_USERINTERFACE.Elements_SetToRedraw();

  // Paint cards/stages once so rebuild areas snapshot the dark stage background.
  GEN_USERINTERFACE.Update();

  canvas->DeleteAllRebuildAreas();
  if(!svg_bg_bitmap)
    {
      canvas->CreateRebuildArea(GRAPHICSFORMATS_SVG_REBUILD_X, GRAPHICSFORMATS_SVG_REBUILD_Y, GRAPHICSFORMATS_SVG_REBUILD_W, GRAPHICSFORMATS_SVG_REBUILD_H);
    }
  canvas->CreateRebuildArea(GRAPHICSFORMATS_DXF_REBUILD_X, GRAPHICSFORMATS_DXF_REBUILD_Y, GRAPHICSFORMATS_DXF_REBUILD_W, GRAPHICSFORMATS_DXF_REBUILD_H);
  canvas->CreateRebuildArea(GRAPHICSFORMATS_PNG_REBUILD_X, GRAPHICSFORMATS_PNG_REBUILD_Y, GRAPHICSFORMATS_PNG_REBUILD_W, GRAPHICSFORMATS_PNG_REBUILD_H);
        
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::UI_SetText(XCHAR* name, XCHAR* value)
* @brief      Sets the text of a named UI_ELEMENT_TEXT and schedules redraw.
* @ingroup    EXAMPLES
*
* @param[in]  name  : Element name in the loaded layout.
* @param[in]  value : Text string to assign.
*
* @return     bool : true if the element was found and updated.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::UI_SetText(XCHAR* name, XCHAR* value)
{
  if(!name || !value) return false;

  UI_ELEMENT_TEXT* el = (UI_ELEMENT_TEXT*)GEN_USERINTERFACE.Element_Get(name, UI_ELEMENT_TYPE_TEXT);
  if(!el || !el->GetText()) return false;

  el->GetText()->Set(value);
  el->SetMustReDraw(true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::UI_UpdateLegends()
* @brief      Updates each card legend with the detected format and native/rendered resolution.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::UI_UpdateLegends()
{
  XSTRING legend;

  // SVG legend (scaled vector inside card)
  legend.Format(NL("Format: SVG (Vector AGG)  |  ViewBox: 900x900  |  Render: %.0f..%.0f px"),
                GRAPHICSFORMATS_SVG_MIN_SIZE, GRAPHICSFORMATS_SVG_MAX_SIZE);
  UI_SetText(NL("legend_svg"), legend.Get());

  // DXF legend (interpreted header + entity count, drawn black on white)
  #ifdef GRP_VECTOR_FILE_DXF_ACTIVE
  if(dxffile && (dxffile->GetType() == GRPVECTORFILETYPE_DXF))
    {
      GRPVECTORFILEDXF* dxf = (GRPVECTORFILEDXF*)dxffile;
      XSTRING           version;
      int               nentities = 0;

      version = NL("DXF");

      GRPVECTORFILEDXFTEXTSECTIONHEADER* header = (GRPVECTORFILEDXFTEXTSECTIONHEADER*)dxf->GetSection(GRPVECTORFILEDXFTEXTSECTION_TYPESECTION_HEADER);
      if(header)
        {
          XVARIANT* var = header->GetVariable(NL("$ACADVER"));
          if(var)
            {
              XSTRING value;
              if(var->ToString(value) && !value.IsEmpty()) version = value;
            }
        }

      GRPVECTORFILEDXFTEXTSECTIONENTITIES* entities = (GRPVECTORFILEDXFTEXTSECTIONENTITIES*)dxf->GetSection(GRPVECTORFILEDXFTEXTSECTION_TYPESECTION_ENTITIES);
      if(entities && entities->GetEntities())
        {
          nentities = (int)entities->GetEntities()->GetSize();
          nentities -= entities->GetNEntitys(NL("VERTEX"));
          nentities -= entities->GetNEntitys(NL("SEQEND"));
          if(nentities < 0) nentities = (int)entities->GetEntities()->GetSize();
        }

      legend.Format(NL("Format: DXF (AutoCAD %s)  |  Entities: %d  |  Black on white"), version.Get(), nentities);
      UI_SetText(NL("legend_dxf"), legend.Get());
    }
  #endif

  // JPG legend (native 1:1)
  if(jpgbitmap)
    {
      legend.Format(NL("Format: JPG (Raster)  |  Resolution: %ux%u px (Native 1:1)"),
                    jpgbitmap->GetWidth(), jpgbitmap->GetHeight());
      UI_SetText(NL("legend_jpg"), legend.Get());
    }

  // PNG sequence legend (native 1:1)
  if(pngsequence[0] && pngsequence[0]->GetNFrames() > 0)
    {
      GRPBITMAPFRAME* frame0 = pngsequence[0]->GetFrame(0);
      XDWORD pw = (frame0 && frame0->GetBitmap()) ? frame0->GetBitmap()->GetWidth()  : 0;
      XDWORD ph = (frame0 && frame0->GetBitmap()) ? frame0->GetBitmap()->GetHeight() : 0;

      legend.Format(NL("Format: PNG (Animated Sequence, %d frames)  |  Resolution: %ux%u px (Native 1:1)"),
                    pngsequence[0]->GetNFrames(), pw, ph);
      UI_SetText(NL("legend_png"), legend.Get());
    }

  // MP4 legend (native 1:1; H.264 B-frame reorder may produce first frame bitmap after playback starts)
  if(video_mp4 && video_mp4->IsOpen())
    {
      GRPBITMAP* vbmp = video_mp4->GetFrameBitmap();
      XDWORD vw = (vbmp && vbmp->GetWidth()  > 0) ? vbmp->GetWidth()  : 0;
      XDWORD vh = (vbmp && vbmp->GetHeight() > 0) ? vbmp->GetHeight() : 0;

      if(vw > 0 && vh > 0)
        {
          if(mp4_audio && mp4_audio_rate && mp4_audio_channels)
            {
              legend.Format(NL("Format: MP4 (H.264 / AAC)  |  %ux%u @ %u fps  |  Audio: %u Hz %uch (1:1)"),
                            vw, vh, video_mp4->GetFrameRate(),
                            mp4_audio_rate, mp4_audio_channels);
            }
           else
            {
              legend.Format(NL("Format: MP4 (H.264 / FFmpeg)  |  Resolution: %ux%u px @ %u fps (Native 1:1)"),
                            vw, vh, video_mp4->GetFrameRate());
            }
          UI_SetText(NL("legend_mp4"), legend.Get());
          mp4_legend_updated = true;
        }
       else
        {
          // Avoid overlapping placeholder text later: keep legend empty until first decoded frame reports real WxH.
          UI_SetText(NL("legend_mp4"), NL(""));
          mp4_legend_updated = false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::MP4Audio_Open(XCHAR* mp4path)
* @brief      Decodes the AAC audio track from the MP4 file into an in-memory GEN OpenAL sound item.
* @ingroup    EXAMPLES
*
* @param[in]  mp4path : Path to the MP4 file.
*
* @return     bool : true if the audio track was decoded and loaded; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::MP4Audio_Open(XCHAR* mp4path)
{
  MP4Audio_Close();

  #if defined(SND_ACTIVE) && defined(GRP_VIDEO_FILE_ACTIVE)
  if(!mp4path || !GEN_SNDFACTORY.IsSoundActive()) return false;

  GRPVIDEOFILE* vf = GRPVIDEOFILE::CreateByExtension(mp4path);
  if(!vf) return false;

  XBUFFER pcm;
  XDWORD  rate     = 0;
  XDWORD  channels = 0;
  bool    ok       = false;

  if(vf->Open(mp4path))
    {
      ok = vf->DecodeAudioPCM(pcm, rate, channels);
      vf->Close();
    }

  GRPVIDEOFILE::DeleteInstance(vf);

  if(!ok || !pcm.GetSize() || !rate || !channels) return false;

  mp4_audio = GEN_SNDFACTORY.CreateItemFromPCM(NL("graphicsformats_mp4"), pcm.Get(), pcm.GetSize(), rate, (XWORD)channels);
  if(!mp4_audio) return false;

  mp4_audio_rate     = rate;
  mp4_audio_channels = channels;

  return true;
  #else
  (void)mp4path;
  return false;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::MP4Audio_Close()
* @brief      Stops and releases the MP4 audio sound item cleanly.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::MP4Audio_Close()
{
  #ifdef SND_ACTIVE
  if(mp4_audio)
    {
      GEN_SNDFACTORY.Sound_Stop(mp4_audio);

      SNDITEM_STATUS st = mp4_audio->GetStatus();
      if(st == SNDITEM_STATUS_PLAY || st == SNDITEM_STATUS_PAUSE || st == SNDITEM_STATUS_STOP)
        {
          GEN_SNDFACTORY.Sound_WaitToEnd(mp4_audio, 500);
        }

      XVECTOR<SNDITEM*>* items = GEN_SNDFACTORY.GetItems();
      if(items) items->Delete(mp4_audio);

      GEN_DELETE mp4_audio;
      mp4_audio = NULL;
    }
  #else
  mp4_audio = NULL;
  #endif

  mp4_audio_rate     = 0;
  mp4_audio_channels = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::DrawFrame()
* @brief      Draws the current frame (SVG, DXF, JPG, PNG animation, MP4 video).
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::DrawFrame()
{
  GRPSCREEN*     screen    = NULL;
  GRPVIEWPORT*   viewport  = NULL;
  GRP2DCANVAS*   canvas    = NULL;

  screen = GetMainScreen();
  if(!screen) 
    {
      return false;  
    }

  viewport = screen->GetViewport(0);
  if(!viewport) 
    {
      return false;
    }

  canvas = viewport->GetCanvas();
  if(!canvas) 
    {
      return false;
    }

  //--------------------------------------------------------------------------------------

  double dt_sec = 0.016;
  if(animtimer)
    {
      XQWORD ms = animtimer->GetMeasureMilliSeconds();
      if(ms > 0)
        {
          dt_sec = (double)ms / 1000.0;
          if(dt_sec > 0.1) dt_sec = 0.1;
          animtimer->Reset();
        }
       else
        {
          dt_sec = 0.0;
        }
    }

  //--------------------------------------------------------------------------------------

  #ifdef DEBUG_ACTIVE
  canvas->ReleaseDrawFramerate();
  #endif

  canvas->RebuildAllAreas();

  //--------------------------------------------------------------------------------------
  // 1. SVG Vector (tiger.svg) — smooth vector zoom inside bottom-left card stage

  const double svg_range = GRAPHICSFORMATS_SVG_MAX_SIZE - GRAPHICSFORMATS_SVG_MIN_SIZE;
  const double svg_step  = 36.0 * dt_sec;

  if(!svg_zoom_invert) svg_zoom += svg_step; else svg_zoom -= svg_step;

  if(svg_zoom >= svg_range) { svg_zoom = svg_range; svg_zoom_invert = true;  }
  if(svg_zoom <= 0.0)       { svg_zoom = 0.0;       svg_zoom_invert = false; }

  if(svg_bg_bitmap)
    {
      canvas->PutBitmapNoAlpha(GRAPHICSFORMATS_SVG_STAGE_X, GRAPHICSFORMATS_SVG_STAGE_Y, svg_bg_bitmap);
    }

  if(vectorfile)
    {        
      double size = GRAPHICSFORMATS_SVG_MIN_SIZE + svg_zoom;
      double rx   = GRAPHICSFORMATS_SVG_STAGE_X + ((GRAPHICSFORMATS_SVG_STAGE_W - size) * 0.5);
      double ry   = GRAPHICSFORMATS_SVG_STAGE_Y + ((GRAPHICSFORMATS_SVG_STAGE_H - size) * 0.5);

      vectorfile_render.Render(vectorfile, canvas, rx, ry, size, size);
    }

  //--------------------------------------------------------------------------------------
  // 2. DXF (broadway-baker-plans.dxf) — black vectors cached over the white stage

  if(dxffile)
    {
      dxf_render.RenderCached(dxffile, canvas,
                              GRAPHICSFORMATS_DXF_STAGE_X, GRAPHICSFORMATS_DXF_STAGE_Y,
                              GRAPHICSFORMATS_DXF_STAGE_W, GRAPHICSFORMATS_DXF_STAGE_H);
    }

  //--------------------------------------------------------------------------------------
  // 3. JPG Raster (parrot.jpg) — native 540x360 (1:1) centered inside top-left card stage

  if(jpgbitmap)
    {
      double jx = GRAPHICSFORMATS_JPG_STAGE_X + ((GRAPHICSFORMATS_JPG_STAGE_W - (double)jpgbitmap->GetWidth())  * 0.5);
      double jy = GRAPHICSFORMATS_JPG_STAGE_Y + ((GRAPHICSFORMATS_JPG_STAGE_H - (double)jpgbitmap->GetHeight()) * 0.5);

      canvas->PutBitmapNoAlpha(jx, jy, jpgbitmap);
    }

  //--------------------------------------------------------------------------------------
  // 4. PNG Animation (gigolord_walk) — native 150x150 (1:1) walking a short track inside the bottom-right stage
  //    Original frames (pngsequence[0]) face LEFT; flipped copy (pngsequence[1]) faces RIGHT.

  if(pngsequence[0])
    {
      GRPBITMAPSEQUENCE* seq = (png_dir == 0 && pngsequence[1]) ? pngsequence[1] : pngsequence[0];
      seq->Update();

      GRPBITMAPFRAME* frame = seq->GetActualFrame();
      if(frame && frame->GetBitmap())
        {
          double fw    = (double)frame->GetBitmap()->GetWidth();
          double fh    = (double)frame->GetBitmap()->GetHeight();
          double max_x = GRAPHICSFORMATS_PNG_TRACK_MAX_X - fw;

          if(png_dir == 0)
            {
              png_pos_x += GRAPHICSFORMATS_PNG_SPEED_PX_SEC * dt_sec;
              if(png_pos_x >= max_x)
                {
                  png_pos_x = max_x;
                  png_dir   = 1;
                }
            }
           else
            {
              png_pos_x -= GRAPHICSFORMATS_PNG_SPEED_PX_SEC * dt_sec;
              if(png_pos_x <= GRAPHICSFORMATS_PNG_TRACK_MIN_X)
                {
                  png_pos_x = GRAPHICSFORMATS_PNG_TRACK_MIN_X;
                  png_dir   = 0;
                }
            }

          double py = GRAPHICSFORMATS_PNG_STAGE_Y + ((GRAPHICSFORMATS_PNG_STAGE_H - fh) * 0.5);

          canvas->PutBitmapFrame(png_pos_x, py, frame);
        }
    }

  //--------------------------------------------------------------------------------------

  //--------------------------------------------------------------------------------------
  // 4. UI + MP4 Video (Big Buck Bunny.mp4 via UI_ELEMENT_VIDEO at native 640x360 @ 24 fps)

  #ifdef SND_ACTIVE
  if(video_mp4 && mp4_audio && (video_mp4->GetState() == UI_ELEMENT_VIDEO_STATE_PLAY))
    {
      float audio_sec = GEN_SNDFACTORY.Sound_GetSecondsOffset(mp4_audio);
      if(audio_sec >= 0.0f)
        {
          XDWORD fps     = video_mp4->GetFrameRate();
          XDWORD nframes = video_mp4->GetNFrames();
          if(fps > 0 && nframes > 0)
            {
              XDWORD target = (XDWORD)((double)audio_sec * (double)fps);
              if(target >= nframes) target = target % nframes;

              if(target != video_mp4->GetFrame())
                {
                  video_mp4->SetFrame(target);
                }
            }
        }
    }
  #endif

  GEN_USERINTERFACE.Elements_RebuildDrawAreas();
  
  GEN_USERINTERFACE.Update();

  #ifdef DEBUG_ACTIVE
  canvas->DrawFramerate(screen, (double)screen->GetWidth() - 168.0, 29);
  #endif

  if(!mp4_legend_updated && video_mp4 && video_mp4->IsOpen())
    {
      GRPBITMAP* vbmp = video_mp4->GetFrameBitmap();
      if(vbmp && vbmp->GetWidth() > 0 && vbmp->GetHeight() > 0)
        {
          XSTRING legend;
          if(mp4_audio && mp4_audio_rate && mp4_audio_channels)
            {
              legend.Format(NL("Format: MP4 (H.264 / AAC)  |  %ux%u @ %u fps  |  Audio: %u Hz %uch (1:1)"),
                            vbmp->GetWidth(), vbmp->GetHeight(), video_mp4->GetFrameRate(),
                            mp4_audio_rate, mp4_audio_channels);
            }
           else
            {
              legend.Format(NL("Format: MP4 (H.264 / FFmpeg)  |  Resolution: %ux%u px @ %u fps (Native 1:1)"),
                            vbmp->GetWidth(), vbmp->GetHeight(), video_mp4->GetFrameRate());
            }
          UI_SetText(NL("legend_mp4"), legend.Get());
          mp4_legend_updated = true;
        }
    }

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::UserInterface_ElementSelected(UI_ELEMENT* element)
* @brief      Processes the selected user interface element.
* @ingroup    EXAMPLES
*
* @param[in]  element : User interface element to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::UserInterface_ElementSelected(UI_ELEMENT* element)
{
  if(!element) return false;

  switch(element->GetChromeRole())
    {
      case UI_ELEMENT_CHROMEROLE_ICON     : break;

      case UI_ELEMENT_CHROMEROLE_MINIMIZE : if(GetMainScreen()) GetMainScreen()->Minimize(true);
                                            break;

      case UI_ELEMENT_CHROMEROLE_LANGUAGE :
      case UI_ELEMENT_CHROMEROLE_MAXIMIZE : // Disabled: hidden in custom chrome XML (fixed-size showcase).
                                            break;

      case UI_ELEMENT_CHROMEROLE_CLOSE    : SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                            break;

      default                             : break;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRAPHICSFORMATS::UserInterface_ChangeLiteralText(UI_ELEMENT_TEXT* element_text, XSTRING* maskvalue, XSTRING* maskresolved)
* @brief      Resolves a user interface literal text.
* @ingroup    EXAMPLES
*
* @param[in]  element_text : Text element that contains the literal to resolve.
* @param[in]  maskvalue : Mask value to resolve.
* @param[in]  maskresolved : Resolved mask output value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::UserInterface_ChangeLiteralText(UI_ELEMENT_TEXT* element_text, XSTRING* maskvalue, XSTRING* maskresolved)
{
  if(!element_text)   return false;
  if(!maskvalue)      return false;
  if(!maskresolved)   return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRAPHICSFORMATS::UserInterface_CFGChromes(GRPSCREEN* screen)
* @brief      Configures GEN Windows Custom / Native Chromes for GraphicsFormats.
* @ingroup    EXAMPLES
* 
* @param[in]  screen : Main application screen.
* 
* @return     bool : true if successful.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRAPHICSFORMATS::UserInterface_CFGChromes(GRPSCREEN* screen)
{
  GRPSCREENCFGCHROMES cfgchromes;

  #ifdef GRP_SCREEN_CUSTOMCHROMES_ACTIVE

  cfgchromes.SetCustomAutoHide(0);

  // 1px client focus frame while the window has mouse/keyboard focus.
  cfgchromes.SetFocusFrameActive(true);
  cfgchromes.SetFocusFrameColor(204, 0, 0, 255);

  #else

  cfgchromes.SetNativeCaptionActive(true);
  cfgchromes.SetNativeIconActive(false);
  cfgchromes.SetNativeTitleActive(false);
 
  cfgchromes.SetNativeMinimizeActive(true);
  cfgchromes.SetNativeMaximizeActive(false);
  cfgchromes.SetNativeCloseActive(true);  

  #endif

  cfgchromes.SetResizeActive(false);

  screen->SetCFGChromes(cfgchromes);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void GRAPHICSFORMATS::HandleEvent_UserInterface(UI_XEVENT* event)
* @brief      Handles user interface events.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRAPHICSFORMATS::HandleEvent_UserInterface(UI_XEVENT* event)
{
  switch(event->GetEventType())
    {
      case  UI_XEVENT_TYPE_OUTPUT_SELECTED        : { UI_ELEMENT* element = event->GetElement();
                                                      if(element) UserInterface_ElementSelected(element);                                                      
                                                    }
                                                    break;

      case UI_XEVENT_TYPE_OUTPUT_TEXTTOCHANGE     : { UI_ELEMENT_TEXT* element_text = (UI_ELEMENT_TEXT*)event->GetElement();
                                                      XSTRING          maskvalue;
                                                    
                                                      if(UserInterface_ChangeLiteralText(element_text, event->GetMaskTextValue(), event->GetMaskTextResolved()))
                                                        {
                                                        
                                                        }
                                                    } 
                                                    break;

      case UI_XEVENT_TYPE_OUTPUT_CHANGECONTENTS   : { 
                                                    }
                                                    break;
      
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void GRAPHICSFORMATS::HandleEvent_Graphics(GRPXEVENT* event)
* @brief      Handles graphics events.
* @ingroup    EXAMPLES
*
* @param[in]  event : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRAPHICSFORMATS::HandleEvent_Graphics(GRPXEVENT* event)
{
  switch(event->GetEventType())
    {
      case GRPXEVENT_TYPE_SCREEN_CREATING   : { GRPSCREEN* screen  = event->GetScreen();
                                                if(!screen) break;
                                                                                              
                                                Ini_Graphics(screen);                                         
                                              }
                                              break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void GRAPHICSFORMATS::HandleEvent(XEVENT* xevent)
* @brief      Handles an event.
* @ingroup    EXAMPLES
*
* @param[in]  xevent : Event information to process.
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRAPHICSFORMATS::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_GRAPHICS       : { GRPXEVENT* event = (GRPXEVENT*)xevent;
                                          if(!event) return;

                                          HandleEvent_Graphics(event);
                                        }
                                        break;

      case XEVENT_TYPE_USERINTERFACE  : { UI_XEVENT* event = (UI_XEVENT*)xevent;
                                          if(!event) return;

                                          HandleEvent_UserInterface(event);
                                        }
                                        break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void GRAPHICSFORMATS::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRAPHICSFORMATS::Clean()
{
  xtimer           = NULL;
  animtimer        = NULL;
  xrand            = NULL;

  for(int c=0; c<GRAPHICSFORMATS_BUTTON_MAX; c++)
    {
      button[c] = NULL;
    }
  
  vectorfile       = NULL;
  dxffile          = NULL;
  svg_bg_bitmap    = NULL;
  svg_zoom         = 0.0;
  svg_zoom_invert  = false;

  jpgbitmap        = NULL;

  pngsequence[0]   = NULL;
  pngsequence[1]   = NULL;
  png_dir          = 0;
  png_pos_x        = GRAPHICSFORMATS_PNG_TRACK_MIN_X;

  video_mp4          = NULL;
  mp4_legend_updated = false;
  mp4_audio          = NULL;
  mp4_audio_rate     = 0;
  mp4_audio_channels = 0;
}
