/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_CameraMonitor.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XDateTime.h"
#include "XFSMachine.h"
#include "XString.h"
#include "XVector.h"
#include "XPath.h"
#include "XBuffer.h"

#include "APPFlowGraphics.h"

#include "UI_Element_Video.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum UI_CAMERAMONITORXFSMEVENTS
{
  UI_CAMERAMONITOR_XFSMEVENT_NONE                 = 0 ,
  UI_CAMERAMONITOR_XFSMEVENT_INI                      ,
  UI_CAMERAMONITOR_XFSMEVENT_END                      ,

  UI_CAMERAMONITOR_LASTEVENT
};


enum UI_CAMERAMONITORXFSMSTATES
{
  UI_CAMERAMONITOR_XFSMSTATE_NONE                 = 0 ,
  UI_CAMERAMONITOR_XFSMSTATE_INI                      ,
  UI_CAMERAMONITOR_XFSMSTATE_END                      ,

  UI_CAMERAMONITOR_LASTSTATE
};


enum UI_CAMERAMONITORBUTTONS
{
  UI_CAMERAMONITOR_BUTTON_ESC                     = 0 ,
  UI_CAMERAMONITOR_BUTTON_MOUSE                       ,
  UI_CAMERAMONITOR_BUTTON_TOUCHSCREEN                 ,

  UI_CAMERAMONITOR_BUTTON_MAX
};


#define APPLICATION_VERSION                             0
#define APPLICATION_SUBVERSION                          1
#define APPLICATION_SUBVERSIONERR                       0

#define APPLICATION_NAMEAPP                             _L("Camara Monitor")
#define APPLICATION_NAMEFILE                            NL("ui_cameramonitor")

#define APPLICATION_OWNER                               NL("EndoraSoft")

#define APPLICATION_YEAROFCREATION                      2026

#define APPLICATION_GUI_CAMERAMONITOR_VIEWPORT_ID       NL("video_viewport")

#define UI_CAMERAMONITOR_CAM_DEFAULT_WIDTH              640
#define UI_CAMERAMONITOR_CAM_DEFAULT_HEIGHT             480
#define UI_CAMERAMONITOR_CAM_DEFAULT_FPS                15   // fallback; runtime uses APPFLOW_CFG [capture] fps
#define UI_CAMERAMONITOR_CAM_FPS_MIN                    10
#define UI_CAMERAMONITOR_CAM_FPS_MAX                    30
#define UI_CAMERAMONITOR_CAM_FPS_STEP                   5
#define UI_CAMERAMONITOR_SEEK_SECONDS                   2
#define UI_CAMERAMONITOR_REC_ROWS                       32
#define UI_CAMERAMONITOR_REC_ROW_HEIGHT                 30
#define UI_CAMERAMONITOR_REC_ROW_GAP                    2
// UI_System nav-style washes (opaque; list-relative paint — row AABB Y is unreliable).
#define UI_CAMERAMONITOR_REC_COLOR_IDLE                 NL("32,38,48")
#define UI_CAMERAMONITOR_REC_COLOR_HOVER                NL("40,52,72")
#define UI_CAMERAMONITOR_REC_COLOR_SELECTED             NL("33,58,105")
#define UI_CAMERAMONITOR_REC_COLOR_ACCENT               NL("56,139,253")
#define UI_CAMERAMONITOR_REC_COLOR_LABEL_SEL            NL("88,166,255")
#define UI_CAMERAMONITOR_REC_COLOR_LABEL_IDLE           NL("150,162,178")
#define UI_CAMERAMONITOR_REC_ACCENT_WIDTH               4.0
// Transport / Ampliar (sampled from boceto play preselect).
#define UI_CAMERAMONITOR_BTN_COLOR_IDLE                 NL("32,38,48")
#define UI_CAMERAMONITOR_BTN_COLOR_HOVER                NL("84,137,192")
#define UI_CAMERAMONITOR_BTN_COLOR_BORDER               NL("52,62,76")
// Grabar = intense red; Detener (while recording) = pale red.
#define UI_CAMERAMONITOR_REC_BTN_COLOR_RECORD           NL("239,68,68")
#define UI_CAMERAMONITOR_REC_BTN_COLOR_STOP             NL("127,29,29")
#define UI_CAMERAMONITOR_PREVIEW_WIDTH                  656
#define UI_CAMERAMONITOR_PREVIEW_HEIGHT                 348
// Hot-plug poll + stream stall (Windows Camera–style reconnect / disconnect).
#define UI_CAMERAMONITOR_CAMERA_HOTPLUG_MS              1000
#define UI_CAMERAMONITOR_CAMERA_STALL_MS                2500

// App-message console expand/collapse (single click; expanded = app-modal, chrome still live).
#define UI_CAMERAMONITOR_CONSOLE_LINES_COLLAPSED        4
#define UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED         20
#define UI_CAMERAMONITOR_CONSOLE_MAXARGS                4
#define UI_CAMERAMONITOR_CONSOLE_PAD_Y                  6.0
// Exact Draw_Console fit: N*(sizefont+linespacing) + 2*pad_y + 2*border → equal top/bottom pad.
#define UI_CAMERAMONITOR_CONSOLE_COLLAPSED_HEIGHT       66.0
#define UI_CAMERAMONITOR_LAYOUT_MARGIN                  8
#define UI_CAMERAMONITOR_LAYOUT_WIDTH                   1400
// Base 882 + (66-62) so the 8px bottom margin stays after the taller console.
#define UI_CAMERAMONITOR_LAYOUT_HEIGHT                  886
// Custom chrome caption occupies design y 0..46; content EdgeTop starts at 54 (8px gap).
#define UI_CAMERAMONITOR_CHROME_HEIGHT                  46
#define UI_CAMERAMONITOR_CONTENT_TOP                    54


enum UI_CAMERAMONITOR_ENLARGEMODE
{
  UI_CAMERAMONITOR_ENLARGE_NONE                   = 0 ,
  UI_CAMERAMONITOR_ENLARGE_CAPTURE                    ,
  UI_CAMERAMONITOR_ENLARGE_PLAYBACK
};


// App-console line: translate ID + Format args (rebuilt on language change, like XTraceMonitor OpStatus).
struct UI_CAMERAMONITOR_CONSOLE_ENTRY
{
  XDWORD                        id;
  XBYTE                         colorindex;
  XDWORD                        nargs;
  XSTRING                       arg[UI_CAMERAMONITOR_CONSOLE_MAXARGS];

                                UI_CAMERAMONITOR_CONSOLE_ENTRY      ()
                                  {
                                    id         = 0;
                                    colorindex = 0;
                                    nargs      = 0;
                                  }
};


// Playback audio source — software switch (not INI). Applied when opening a take.
enum UI_CAMERAMONITOR_PLAYAUDIO_MODE
{
  UI_CAMERAMONITOR_PLAYAUDIO_MODE_WAV             = 0 , // companion .wav next to the MP4 (default)
  UI_CAMERAMONITOR_PLAYAUDIO_MODE_MP4                 , // decode AAC from the MP4 (clocked to video start/seek)
};


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTIMER;
class INPBUTTON;
class INPCURSOR;
class UI_XEVENT;
class UI_ELEMENT;
class UI_ELEMENT_TEXT;
class UI_ELEMENT_COMBO;
class UI_ELEMENT_PROGRESSBAR;
class UI_ELEMENT_CONSOLE;
class GRPXEVENT;
class GRPBITMAP;
class GRP2DCANVAS;
class GRPVIDEOFILE;
class DIOCAMERA;
class DIOCAMERACONFIG;
class DIOCAMERAFRAME;
class DIOCAMERARESOLUTION;
class DIOCAMERAENUMDEVICES;
class DIOCAMERADEVICE;
#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
class DIOCAMERAMOTIONDETECT;
#endif
class DIOMIC;
class DIOMICCONFIG;


// Cached per-file list/overlay labels (filled on Videos_RefreshList; dia/when refresh on language change).
class UI_CAMERAMONITOR_RECMETA
{
  public:
                                UI_CAMERAMONITOR_RECMETA        () { Clear(); }

    void                        Clear                           ()
                                  {
                                    fecha = NL("--/--/----");
                                    dia   = NL("--");
                                    hora  = NL("--:--:--");
                                    size  = NL("--");
                                    dur   = NL("--:--");
                                    when  = NL("-- - --/--/---- - --:--:--");
                                  }

    XSTRING                     fecha;
    XSTRING                     dia;     // localized day of week (XDATETIME::GetDayOfWeekString / GEN_TL)
    XSTRING                     hora;
    XSTRING                     size;
    XSTRING                     dur;
    XSTRING                     when;    // "Lunes 05/12/2026 - 14:30:00" for play overlay
};
class SNDITEM;
class XFILE;
class UI_CAMERAMONITOR_CFG;

class UI_CAMERAMONITOR : public APPFLOWGRAPHICS, public XFSMACHINE
{
  public:
                                    UI_CAMERAMONITOR                        ();
    virtual                        ~UI_CAMERAMONITOR                        ();

    bool                            InitFSMachine                           ();

    bool                            AppProc_Ini                             ();
    bool                            AppProc_FirstUpdate                     ();
    bool                            AppProc_Update                          ();
    bool                            AppProc_End                             ();
   
  private:
    
    bool                            UpdateInput                             ();

    bool                            Ini_Graphics                            (GRPSCREEN* screen);
    bool                            Ini_Canvas                              (GRPSCREEN* screen);
    bool                            Ini_UserInterface                       (bool on);

    bool                            UserInterface_CFGChromes                (GRPSCREEN* screen);
    bool                            UserInterface_ElementSelected           (UI_ELEMENT* element);

    bool                            DrawFrame                               ();
    bool                            UI_BindElements                         ();
    bool                            UI_CacheTransportIcons                  ();
    bool                            UI_SetFooterBrandVersion                ();
    bool                            UI_InitAppConsole                       ();
    bool                            UI_ConsoleLog                           (XBYTE colorindex, XDWORD translate_id);
    bool                            UI_ConsoleLog                           (XBYTE colorindex, XDWORD translate_id, XCHAR* arg0);
    bool                            UI_ConsoleLog                           (XBYTE colorindex, XDWORD translate_id, XCHAR* arg0, XCHAR* arg1);
    bool                            UI_ConsoleLog                           (XBYTE colorindex, XDWORD translate_id, XCHAR* arg0, XCHAR* arg1, XCHAR* arg2);
    bool                            UI_ConsoleLog                           (XBYTE colorindex, XDWORD translate_id, XCHAR* arg0, XCHAR* arg1, XCHAR* arg2, XCHAR* arg3);
    bool                            UI_ConsoleFormatLine                    (const UI_CAMERAMONITOR_CONSOLE_ENTRY& entry, XSTRING& out);
    bool                            UI_ConsoleRefresh                       ();
    bool                            UI_AfterLanguageChange                  ();
    double                          UI_ConsoleHeightForLines                (XDWORD lines);
    bool                            UI_ConsoleApplyGeometry                 ();
    bool                            UI_ConsoleSetExpanded                   (bool expanded);
    bool                            UI_ConsoleToggleExpanded                ();
    bool                            UI_ConsoleHitTest                       (int screen_x, int screen_y);
    bool                            UI_ConsoleOnClick                       ();
    bool                            UI_IsChromeHit                          (int screen_x, int screen_y);
    bool                            UI_SetElementAABB                       (UI_ELEMENT* el, double abs_x, double abs_y, double width, double height);
    bool                            UI_SetEnlargeMode                       (UI_CAMERAMONITOR_ENLARGEMODE mode);
    bool                            UI_ApplyEnlargeLayout                   ();
    bool                            UI_RestoreNormalLayout                  ();
    bool                            UI_EnlargeExitHitTest                   (int screen_x, int screen_y);
    bool                            UI_ConsolePinToTail                     ();
    bool                            UI_ConsoleWipeRect                      (double left, double top, double right, double bottom, double pad = 8.0);
    int                             UI_RecsHitTest                          (int screen_x, int screen_y);
    bool                            UI_AlignHeaderStatuses                  ();
    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    bool                            UI_UpdateSurveillanceChrome             ();
    #endif
    bool                            UI_UpdatePreviewOverlays                ();
    bool                            UI_DrawPreviewOverlays                  ();
    bool                            UI_UpdateStatus                         ();
    bool                            UI_UpdateTransportChrome                ();
    bool                            UI_UpdateTimeline                       ();
    bool                            UI_UpdateRecordingsRows                 ();
    bool                            UI_PaintRecordingsRowBackgrounds        (GRP2DCANVAS* canvas);
    bool                            UI_ApplyRecordingsSelectionChrome       ();
    bool                            UI_SetText                              (XCHAR* name, XCHAR* value);
    bool                            BlitScaled                              (GRP2DCANVAS* canvas, UI_ELEMENT* target, GRPBITMAP* source, GRPBITMAP*& scaledcache);
    bool                            Preview_CaptureSlots                    ();
    bool                            Preview_FitElementToSource              (UI_ELEMENT* el, double slot_x, double slot_y, double slot_w, double slot_h, int src_w, int src_h);
    bool                            Preview_RestoreSlot                     (UI_ELEMENT* el, double slot_x, double slot_y, double slot_w, double slot_h);

    bool                            Camera_Enum                             ();
    bool                            Camera_SyncDeviceList                   (bool* listchanged = NULL);
    bool                            Camera_ResolveSelectedFromList          ();
    bool                            Camera_SelectedStillPresent             ();
    bool                            Camera_PickFallbackDevice               ();
    bool                            Camera_HotplugUpdate                    ();
    bool                            Camera_OpenSelected                     ();
    bool                            Camera_TryPickOpenMenuOption            (int design_x, int design_y);
    bool                            Camera_ApplyPickedComboItem             ();
    bool                            Camera_Close                            ();
    bool                            Camera_UpdatePreview                    (GRP2DCANVAS* canvas);
    bool                            Camera_LoadFrameBitmap                  (DIOCAMERAFRAME& frame);
    XDWORD                          Camera_GetCaptureFPS                    ();
    XDWORD                          Camera_GetCaptureWidth                  ();
    XDWORD                          Camera_GetCaptureHeight                 ();
    XDWORD                          Camera_GetCaptureSourceWidth            ();
    XDWORD                          Camera_GetCaptureSourceHeight           ();
    bool                            Camera_ApplyCaptureClipping             ();
    int                             Camera_GetCaptureOrientCCW              ();
    XCHAR*                          Camera_ResolutionClassLabel             (XDWORD width, XDWORD height);
    bool                            Camera_FormatResolutionLabel            (XDWORD width, XDWORD height, XSTRING& out);
    bool                            Camera_CollectResolutions               (XVECTOR<DIOCAMERARESOLUTION*>& resolutions);
    bool                            Camera_RefreshResolutionCombo           ();
    bool                            Camera_ApplyPickedResolution            ();
    bool                            Camera_CycleFPS                         ();
    bool                            Camera_CycleOrientation                 ();
    bool                            Camera_PersistCaptureCFG                ();
    bool                            Camera_UpdateCaptureChrome              ();
    bool                            Camera_StartRecord                      ();
    bool                            Camera_StopRecord                       ();
    bool                            Camera_UpdateRecord                     ();
    bool                            Camera_MarkFrameAlive                   ();
    bool                            Camera_IsStreamStalled                  ();

    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    bool                            Camera_MotionCreate                     ();
    bool                            Camera_MotionDestroy                    ();
    bool                            Camera_MotionApplyCFG                   ();
    bool                            Camera_MotionArmSurveillance            ();
    bool                            Camera_MotionUpdate                     ();
    #endif

    bool                            Mic_StartForRecord                      ();
    bool                            Mic_StopForRecord                       ();
    bool                            Mic_UpdateRecord                        ();
    bool                            MicWav_Open                             (XCHAR* mp4path, XDWORD samplerate, XDWORD channels);
    bool                            MicWav_WritePCM                         (XBYTE* pcm, XDWORD nbytes);
    bool                            MicWav_Close                            ();

    void                            SetPlaybackAudioMode                    (UI_CAMERAMONITOR_PLAYAUDIO_MODE mode);
    UI_CAMERAMONITOR_PLAYAUDIO_MODE GetPlaybackAudioMode                    ();

    bool                            PlaybackAudio_Open                      (XCHAR* mp4path);
    bool                            PlaybackAudio_Close                     ();
    bool                            PlaybackAudio_Play                      ();
    bool                            PlaybackAudio_Pause                     ();
    bool                            PlaybackAudio_Stop                      ();
    bool                            PlaybackAudio_WriteTempWav              (XBYTE* pcm, XDWORD nbytes, XDWORD samplerate, XDWORD channels, XDWORD startsample);
    bool                            PlaybackAudio_PrepareFromPCM            (XDWORD startsample);

    bool                            Videos_RefreshList                      ();
    bool                            Videos_OpenSelected                     ();
    bool                            Videos_OpenIndex                        (XDWORD index);
    bool                            Videos_Close                            ();
    bool                            Videos_UpdatePlayback                   (GRP2DCANVAS* canvas);
    bool                            Videos_Play                             ();
    bool                            Videos_Pause                            ();
    bool                            Videos_Stop                             ();
    bool                            Videos_SeekRelative                     (int seconds);
    bool                            Videos_SelectRelative                   (int delta);

    bool                            BuildRecordFileName                     (XPATH& outpath);
    bool                            FormatTimeMMSS                          (XDWORD frames, XDWORD fps, XSTRING& out);
    bool                            FormatFileSize                          (XQWORD bytes, XSTRING& out);
    bool                            ParseVideoFileMeta                      (XCHAR* filename, XSTRING& fecha, XSTRING& dia, XSTRING& hora, XSTRING& size);
    bool                            Videos_CacheFileMeta                    (XDWORD index, XCHAR* filename);
    bool                            Videos_RefreshLocalizedMeta             ();
    bool                            Videos_ProbeDurationLabel               (XCHAR* filename, XSTRING& out);
    bool                            Videos_SetCachedDuration                (XDWORD index, XDWORD nframes, XDWORD fps);
    UI_CAMERAMONITOR_RECMETA*       Videos_GetMeta                          (XDWORD index);

    void                            HandleEvent_UserInterface               (UI_XEVENT* event);
    void                            HandleEvent_Graphics                    (GRPXEVENT* event);
    void                            HandleEvent                             (XEVENT* xevent);
    
    void                            Clean                                   ();

    XTIMER*                         xtimer;
    XTIMER*                         camera_hotplug_timer;
    XTIMER*                         camera_frame_timer;
    XTIMER*                         record_timer;           // wall clock while recording (pace MP4 frames)

    INPBUTTON*                      button[UI_CAMERAMONITOR_BUTTON_MAX];
    INPCURSOR*                      cursor;

    bool                            exitapp;

    UI_ELEMENT_COMBO*               combo_cameras;
    UI_ELEMENT_COMBO*               combo_cam_res;
    UI_ELEMENT_COMBO*               combo_videos;
    UI_ELEMENT*                     preview_camera;
    UI_ELEMENT_VIDEO*               preview_playback;
    UI_ELEMENT_PROGRESSBAR*         play_progress;
    UI_ELEMENT_CONSOLE*             log_console;
    bool                            console_expanded;
    double                          console_foot_y;
    int                             console_gap_cleanup_frames;
    UI_CAMERAMONITOR_CONSOLE_ENTRY  console_msgs[UI_CAMERAMONITOR_CONSOLE_LINES_EXPANDED];
    XDWORD                          console_msg_count;
    UI_ELEMENT*                     btn_view_exit;
    UI_CAMERAMONITOR_ENLARGEMODE    enlarge_mode;
    // Authored panel AABBs (EdgeBottom y) restored when leaving enlarge mode.
    double                          panel_live_x;
    double                          panel_live_y;
    double                          panel_live_w;
    double                          panel_live_h;
    double                          panel_play_x;
    double                          panel_play_y;
    double                          panel_play_w;
    double                          panel_play_h;
    double                          panel_live_border;
    double                          panel_play_border;
    XDWORD                          panel_live_round;
    XDWORD                          panel_play_round;
    // Authored preview slots (copied after Preview_CaptureSlots).
    double                          cam_slot_normal_x;
    double                          cam_slot_normal_y;
    double                          cam_slot_normal_w;
    double                          cam_slot_normal_h;
    double                          play_slot_normal_x;
    double                          play_slot_normal_y;
    double                          play_slot_normal_w;
    double                          play_slot_normal_h;
    UI_ELEMENT*                     rec_rows[UI_CAMERAMONITOR_REC_ROWS];
    int                             recs_preselect;   // hover index (-1 = none); UI_System-style preselect

    DIOCAMERAENUMDEVICES*           cameraenum;
    DIOCAMERA*                      camera;
    DIOCAMERACONFIG*                cameraconfig;           // owned; CreateCamera keeps a non-owning pointer
    XSTRING                         cameraselectedid;
    XSTRING                         cameraselectedname;
    XSTRING                         camera_list_fingerprint;
    bool                            camera_combo_refresh_pending; // enum changed while dropdown open — apply after close
    bool                            camera_stream_stalled;
    bool                            camera_user_selected;   // true after combo pick; still allow failover if gone
    bool                            cameras_menu_was_open;  // edge-detect menu close → force preview wipe
    int                             camera_menu_cleanup_frames;
    GRPBITMAP*                      camerabmp;
    GRPBITMAP*                      camerapreviewbmp;
    XQWORD                          cameralastseq;
    // BlitScaled cache key (H3): skip CopyFrom+Scale when seq/slot/cover unchanged.
    XQWORD                          cam_blit_cache_seq;
    int                             cam_blit_cache_box_w;
    int                             cam_blit_cache_box_h;
    int                             cam_blit_cache_src_w;
    int                             cam_blit_cache_src_h;
    bool                            cam_blit_cache_cover;
    XDWORD                          camerawidth;
    XDWORD                          cameraheight;
    int                             camera_orient_ccw;   // extra 0/90/180/270 after MF (USB portrait → 90)
    // Last blit rect (screen top-left + size) for overlays on the image.
    double                          cam_img_x;
    double                          cam_img_y;
    double                          cam_img_w;
    double                          cam_img_h;
    // Authored max slots (EdgeBottom y); preview elements shrink to fitted video inside these.
    double                          cam_slot_x;
    double                          cam_slot_y;
    double                          cam_slot_w;
    double                          cam_slot_h;

    GRPVIDEOFILE*                   recordfile;
    bool                            recording;
    XQWORD                          record_next_ms;         // next media time slot to stamp (1/fps pacing)
    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    XDWORD                          record_duration_sec;    // 0 = unlimited; else auto-stop after N seconds
    bool                            record_from_motion;     // this take was started by motion detect
    DIOCAMERAMOTIONDETECT*          motiondetect;           // owned; optional surveillance analyzer
    #endif

    DIOMIC*                         mic;
    DIOMICCONFIG*                   micconfig;
    XQWORD                          miclastseq;
    bool                            micrecording;           // true when mic was opened for this take

    XFILE*                          micwavfile;             // PCM sidecar (.wav) written alongside the MP4
    XDWORD                          micwavdatasize;
    XDWORD                          micwavsamplerate;
    XDWORD                          micwavchannels;
    XPATH                           micwavpath;

    UI_CAMERAMONITOR_PLAYAUDIO_MODE playaudio_mode;         // WAV companion vs MP4 AAC (set in software)
    SNDITEM*                        playaudio;              // OpenAL item when loaded from a WAV path
    XPATH                           playwavpath;            // path fed to WinMM / OpenAL
    XPATH                           playwav_temp;           // extracted .play.wav for MP4 mode (deleted on close)
    bool                            playwav_winmm;          // true while WinMM is playing
    bool                            playwav_istemp;         // playwavpath is playwav_temp
    UI_ELEMENT_VIDEO_STATE          playaudio_lastvstate;   // edge-detect video STOP → stop audio
    XBUFFER                         playpcm;                // decoded S16LE from MP4 (MP4 mode)
    XDWORD                          playpcm_rate;
    XDWORD                          playpcm_channels;

    XVECTOR<XSTRING*>               videofiles;
    XVECTOR<UI_CAMERAMONITOR_RECMETA*> videometa;           // parallel cache: fecha/dia/hora/size/dur/when
    XDWORD                          videoselected;
    double                          play_img_x;
    double                          play_img_y;
    double                          play_img_w;
    double                          play_img_h;
    double                          play_slot_x;
    double                          play_slot_y;
    double                          play_slot_w;
    double                          play_slot_h;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




