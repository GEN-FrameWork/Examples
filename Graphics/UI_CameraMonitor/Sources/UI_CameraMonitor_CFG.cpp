/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UI_CameraMonitor_CFG.cpp
*
* @class      UI_CAMERAMONITOR_CFG
* @brief      GEN UI Camera Monitor Config Example class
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
*---------------------------------------------------------------------------------------------------------------------*/

/*---- PRECOMPILATION CONTROL ----------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "UI_CameraMonitor_CFG.h"

#include "XLog.h"

#include "UI_CameraMonitor.h"


#include "XMemory_Control.h"

/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

UI_CAMERAMONITOR_CFG* UI_CAMERAMONITOR_CFG::instance = NULL;

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::GetIsInstanced()
* @brief      Checks if the singleton instance is created.
* @ingroup    EXAMPLES
*
* @return     bool : true if the condition is met; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::GetIsInstanced()
{
  return instance!=NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR_CFG& UI_CAMERAMONITOR_CFG::GetInstance(bool ini)
* @brief      Gets the singleton instance.
* @ingroup    EXAMPLES
*
* @param[in]  ini : true to initialize configuration from file; false to use the current values.
*
* @return     UI_CAMERAMONITOR_CFG& : Reference to the requested object.
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR_CFG& UI_CAMERAMONITOR_CFG::GetInstance(bool ini)
{
  if(!instance) instance = GEN_NEW UI_CAMERAMONITOR_CFG(ini?APPLICATION_NAMEFILE:NULL);

  return (*instance);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::DelInstance()
* @brief      Deletes the singleton instance.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::DelInstance()
{
  if(instance)
    {
      delete instance;
      instance = NULL;

      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::DoVariableMapping()
* @brief      Maps configuration variables.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::DoVariableMapping()
{
  if(!APPFLOWCFG::DoVariableMapping())
    {
      return false;
    }

  AddRemark(UI_CAMERAMONITORCFG_SECTION_CAPTURE, NL("--------------------------------------------------------------------------------------------------------------------------------------------"), 0, 1);
  AddRemark(UI_CAMERAMONITORCFG_SECTION_CAPTURE, NL(" Capture section: shared FPS, resolution and orientation for all cameras"), 0, 2);

  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_FPS                , &capture_fps                , NL("Capture / record FPS (10..30 step 5)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_ORIENT_CCW         , &capture_orient_ccw         , NL("Capture orientation CCW degrees (0/90/180/270; 0 = landscape)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_WIDTH              , &capture_width              , NL("Preferred capture width (native mode when available)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_HEIGHT             , &capture_height             , NL("Preferred capture height (native mode when available)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_BOOLEAN, UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_ALLRESOLUTIONS     , &capture_allresolutions     , NL("yes = show common capture sizes plus native; no = native modes only (ini-only)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_BOOLEAN, UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_CLIP_ENABLE        , &capture_clip_enable        , NL("yes = enable capture clipping (ROI); camera output is only that ROI"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_CLIP_X             , &capture_clip_x             , NL("ROI X (raw camera pixels, before UI rotation)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_CLIP_Y             , &capture_clip_y             , NL("ROI Y (raw camera pixels, before UI rotation)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_CLIP_WIDTH         , &capture_clip_width         , NL("ROI width (output when enabled)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_CAPTURE, UI_CAMERAMONITORCFG_CAPTURE_CLIP_HEIGHT        , &capture_clip_height        , NL("ROI height (output when enabled)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  AddRemark(UI_CAMERAMONITORCFG_SECTION_MOTION, NL("--------------------------------------------------------------------------------------------------------------------------------------------"), 0, 1);
  AddRemark(UI_CAMERAMONITORCFG_SECTION_MOTION, NL(" Motion section: surveillance detect -> timed record (paused while recording)"), 0, 2);

  AddValue(XFILECFG_VALUETYPE_BOOLEAN, UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_ENABLE              , &motion_enable              , NL("yes = arm motion surveillance when camera is live"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_INTERVAL_MS         , &motion_interval_ms         , NL("Analysis interval in ms (0 = every UI frame)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_DOWNSCALE_WIDTH     , &motion_downscale_width     , NL("Max analyzer width (16..640)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_SENSITIVITY         , &motion_sensitivity         , NL("Motion sensitivity 0..100 (higher = more sensitive)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_FLOAT  , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_MIN_CHANGED         , &motion_min_changed         , NL("Min changed-pixel ratio 0..1 to trigger"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_COOLDOWN_MS         , &motion_cooldown_ms         , NL("Anti-retrigger cooldown after a motion fire (ms)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_STARTUP_IGNORE_MS   , &motion_startup_ignore_ms   , NL("Ignore motion for N ms after arming (camera AF settle)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_BOOLEAN, UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_RECORD_ON_DETECT    , &motion_record_on_detect    , NL("yes = start recording when motion is detected"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  AddValue(XFILECFG_VALUETYPE_INT    , UI_CAMERAMONITORCFG_SECTION_MOTION , UI_CAMERAMONITORCFG_MOTION_RECORD_DURATION_SEC , &motion_record_duration_sec , NL("Auto-stop record after N seconds (0 = unlimited)"), APPFLOW_CFG_DEFAULT_REMARK_COLUMN);
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::DoDefault()
* @brief      Loads default configuration values.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::DoDefault()
{
  if(!APPFLOWCFG::DoDefault())
    {
      return false;
    }

  //------------------------------------------------------------------------------

  GEN_XTRACE_NET_CFG_DEFAULT_01

  //------------------------------------------------------------------------------

  log_isactive                            = true;
  log_backupisactive                      = true;
  log_backupmaxfiles                      = 10;
  log_backupiscompress                    = true;

  log_activesectionsID.Empty();

  log_activesectionsID                  += APPFLOW_CFG_LOG_SECTIONID_INITIATION;
  log_activesectionsID                  += NL(",");
  log_activesectionsID                  += APPFLOW_CFG_LOG_SECTIONID_GENERIC;
  log_activesectionsID                  += NL(",");
  log_activesectionsID                  += APPFLOW_CFG_LOG_SECTIONID_STATUSAPP;
  log_activesectionsID                  += NL(",");
  log_activesectionsID                  += APPFLOW_CFG_LOG_SECTIONID_ENDING;

  log_levelmask                         = XLOGLEVEL_ALL;
  log_maxsize                           = 3000;
  log_reductionpercent                  = 10;

  capture_fps                           = UI_CAMERAMONITORCFG_CAPTURE_FPS_DEFAULT;
  capture_orient_ccw                    = UI_CAMERAMONITORCFG_CAPTURE_ORIENT_DEFAULT;
  capture_width                         = UI_CAMERAMONITORCFG_CAPTURE_WIDTH_DEFAULT;
  capture_height                        = UI_CAMERAMONITORCFG_CAPTURE_HEIGHT_DEFAULT;
  capture_allresolutions                = UI_CAMERAMONITORCFG_CAPTURE_ALLRESOLUTIONS_DEFAULT;

  capture_clip_enable                   = UI_CAMERAMONITORCFG_CAPTURE_CLIP_ENABLE_DEFAULT;
  capture_clip_x                        = UI_CAMERAMONITORCFG_CAPTURE_CLIP_X_DEFAULT;
  capture_clip_y                        = UI_CAMERAMONITORCFG_CAPTURE_CLIP_Y_DEFAULT;
  capture_clip_width                    = UI_CAMERAMONITORCFG_CAPTURE_CLIP_WIDTH_DEFAULT;
  capture_clip_height                   = UI_CAMERAMONITORCFG_CAPTURE_CLIP_HEIGHT_DEFAULT;

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  motion_enable                         = UI_CAMERAMONITORCFG_MOTION_ENABLE_DEFAULT;
  motion_interval_ms                    = UI_CAMERAMONITORCFG_MOTION_INTERVAL_MS_DEFAULT;
  motion_downscale_width                = UI_CAMERAMONITORCFG_MOTION_DOWNSCALE_WIDTH_DEFAULT;
  motion_sensitivity                    = UI_CAMERAMONITORCFG_MOTION_SENSITIVITY_DEFAULT;
  motion_min_changed                    = UI_CAMERAMONITORCFG_MOTION_MIN_CHANGED_DEFAULT;
  motion_cooldown_ms                    = UI_CAMERAMONITORCFG_MOTION_COOLDOWN_MS_DEFAULT;
  motion_startup_ignore_ms              = UI_CAMERAMONITORCFG_MOTION_STARTUP_IGNORE_MS_DEFAULT;
  motion_record_on_detect               = UI_CAMERAMONITORCFG_MOTION_RECORD_ON_DETECT_DEFAULT;
  motion_record_duration_sec            = UI_CAMERAMONITORCFG_MOTION_RECORD_DURATION_SEC_DEFAULT;
  #endif

  //------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureFPS()
* @brief      Capture / record frames per second.
* @ingroup    EXAMPLES
*
* @return     int : FPS value.
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureFPS()
{
  return capture_fps;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureFPS(int fps)
* @brief      Store capture FPS (persisted on Save).
* @ingroup    EXAMPLES
*
* @param[in]  fps : Fps value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureFPS(int fps)
{
  capture_fps = fps;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureOrientCCW()
* @brief      Shared capture orientation in degrees CCW (0 = landscape / window apaisada).
* @ingroup    EXAMPLES
*
* @return     int : Degrees.
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureOrientCCW()
{
  return capture_orient_ccw;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureOrientCCW(int degrees_ccw)
* @brief      Store capture orientation (persisted on Save).
* @ingroup    EXAMPLES
*
* @param[in]  degrees_ccw : Degrees ccw value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureOrientCCW(int degrees_ccw)
{
  capture_orient_ccw = degrees_ccw;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureWidth()
* @brief      Preferred capture width.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureWidth()
{
  return capture_width;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureWidth(int width)
* @brief      Store preferred capture width (persisted on Save).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureWidth(int width)
{
  capture_width = width;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureHeight()
* @brief      Preferred capture height.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureHeight()
{
  return capture_height;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureHeight(int height)
* @brief      Store preferred capture height (persisted on Save).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureHeight(int height)
{
  capture_height = height;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::GetCaptureAllResolutions()
* @brief      When true, resolution combo includes common presets plus native modes.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::GetCaptureAllResolutions()
{
  return capture_allresolutions;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureAllResolutions(bool enable)
* @brief      Store allresolutions flag (ini-only; no UI control).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureAllResolutions(bool enable)
{
  capture_allresolutions = enable;
}

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::GetCaptureClipEnable()
* @brief      Enables/disables capture clipping (ROI). When enabled, capture output is clipped.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::GetCaptureClipEnable()
{
  return capture_clip_enable;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureClipEnable(bool enable)
* @brief      Stores capture clipping enable flag.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureClipEnable(bool enable)
{
  capture_clip_enable = enable;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureClipX()
* @brief      ROI X (raw camera pixels, before UI rotation)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureClipX()
{
  return capture_clip_x;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureClipX(int x)
* @brief      Stores ROI X (raw camera pixels).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureClipX(int x)
{
  capture_clip_x = x;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureClipY()
* @brief      ROI Y (raw camera pixels, before UI rotation)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureClipY()
{
  return capture_clip_y;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureClipY(int y)
* @brief      Stores ROI Y (raw camera pixels).
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureClipY(int y)
{
  capture_clip_y = y;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureClipWidth()
* @brief      ROI width (output when enabled)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureClipWidth()
{
  return capture_clip_width;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureClipWidth(int width)
* @brief      Stores ROI width.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureClipWidth(int width)
{
  capture_clip_width = width;
  NormalizeCaptureValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetCaptureClipHeight()
* @brief      ROI height (output when enabled)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetCaptureClipHeight()
{
  return capture_clip_height;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetCaptureClipHeight(int height)
* @brief      Stores ROI height.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetCaptureClipHeight(int height)
{
  capture_clip_height = height;
  NormalizeCaptureValues();
}


#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::GetMotionEnable()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::GetMotionEnable()
{
  return motion_enable;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionEnable(bool enable)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionEnable(bool enable)
{
  motion_enable = enable;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetMotionIntervalMs()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetMotionIntervalMs()
{
  return motion_interval_ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionIntervalMs(int ms)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionIntervalMs(int ms)
{
  motion_interval_ms = ms;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetMotionDownscaleWidth()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetMotionDownscaleWidth()
{
  return motion_downscale_width;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionDownscaleWidth(int width)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionDownscaleWidth(int width)
{
  motion_downscale_width = width;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetMotionSensitivity()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetMotionSensitivity()
{
  return motion_sensitivity;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionSensitivity(int sensitivity)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionSensitivity(int sensitivity)
{
  motion_sensitivity = sensitivity;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         float UI_CAMERAMONITOR_CFG::GetMotionMinChanged()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
float UI_CAMERAMONITOR_CFG::GetMotionMinChanged()
{
  return motion_min_changed;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionMinChanged(float ratio)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionMinChanged(float ratio)
{
  motion_min_changed = ratio;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetMotionCooldownMs()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetMotionCooldownMs()
{
  return motion_cooldown_ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionCooldownMs(int ms)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionCooldownMs(int ms)
{
  motion_cooldown_ms = ms;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetMotionStartupIgnoreMs()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetMotionStartupIgnoreMs()
{
  return motion_startup_ignore_ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionStartupIgnoreMs(int ms)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionStartupIgnoreMs(int ms)
{
  motion_startup_ignore_ms = ms;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::GetMotionRecordOnDetect()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::GetMotionRecordOnDetect()
{
  return motion_record_on_detect;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionRecordOnDetect(bool enable)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionRecordOnDetect(bool enable)
{
  motion_record_on_detect = enable;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int UI_CAMERAMONITOR_CFG::GetMotionRecordDurationSec()
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
int UI_CAMERAMONITOR_CFG::GetMotionRecordDurationSec()
{
  return motion_record_duration_sec;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::SetMotionRecordDurationSec(int seconds)
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::SetMotionRecordDurationSec(int seconds)
{
  motion_record_duration_sec = seconds;
  NormalizeMotionValues();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::NormalizeMotionValues()
* @brief      Clamps motion surveillance settings to safe ranges.
* @ingroup    EXAMPLES
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::NormalizeMotionValues()
{
  bool changed = false;

  int interval = motion_interval_ms;
  if(interval < 0) interval = 0;
  if(interval > 10000) interval = 10000;
  if(interval != motion_interval_ms) { motion_interval_ms = interval; changed = true; }

  int dw = motion_downscale_width;
  if(dw < 16) dw = 16;
  if(dw > 640) dw = 640;
  if(dw != motion_downscale_width) { motion_downscale_width = dw; changed = true; }

  int sens = motion_sensitivity;
  if(sens < 0) sens = 0;
  if(sens > 100) sens = 100;
  if(sens != motion_sensitivity) { motion_sensitivity = sens; changed = true; }

  float ratio = motion_min_changed;
  if(ratio < 0.0f) ratio = 0.0f;
  if(ratio > 1.0f) ratio = 1.0f;
  if(ratio != motion_min_changed) { motion_min_changed = ratio; changed = true; }

  int cool = motion_cooldown_ms;
  if(cool < 0) cool = 0;
  if(cool > 600000) cool = 600000;
  if(cool != motion_cooldown_ms) { motion_cooldown_ms = cool; changed = true; }

  int startup = motion_startup_ignore_ms;
  if(startup < 0) startup = 0;
  if(startup > 600000) startup = 600000;
  if(startup != motion_startup_ignore_ms) { motion_startup_ignore_ms = startup; changed = true; }

  int dur = motion_record_duration_sec;
  if(dur < 0) dur = 0;
  if(dur > 86400) dur = 86400;
  if(dur != motion_record_duration_sec) { motion_record_duration_sec = dur; changed = true; }

  return changed;
}

#endif // DIO_CAMERA_MOTIONDETECT_ACTIVE


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_CAMERAMONITOR_CFG::NormalizeCaptureValues()
* @brief      Clamps FPS to {10,15,20,25,30}, orientation to {0,90,180,270}, and resolution minima.
* @ingroup    EXAMPLES
*
* @return     bool : true if a value was corrected.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_CAMERAMONITOR_CFG::NormalizeCaptureValues()
{
  bool changed = false;

  int fps = capture_fps;
  if(fps < 10) fps = 10;
  if(fps > 30) fps = 30;
  fps = ((fps + 2) / 5) * 5;   // nearest step of 5
  if(fps < 10) fps = 10;
  if(fps > 30) fps = 30;
  if(fps != capture_fps) { capture_fps = fps; changed = true; }

  int orient = capture_orient_ccw % 360;
  if(orient < 0) orient += 360;
  orient = ((orient + 45) / 90) * 90;
  if(orient >= 360) orient = 0;
  if(orient != capture_orient_ccw) { capture_orient_ccw = orient; changed = true; }

  int w = capture_width;
  int h = capture_height;
  if(w < 160) w = UI_CAMERAMONITORCFG_CAPTURE_WIDTH_DEFAULT;
  if(h < 120) h = UI_CAMERAMONITORCFG_CAPTURE_HEIGHT_DEFAULT;
  if(w > 7680) w = 7680;
  if(h > 4320) h = 4320;
  if(w != capture_width)  { capture_width  = w; changed = true; }
  if(h != capture_height) { capture_height = h; changed = true; }

  // Optional capture clipping: when enabled, camera output size (and therefore UI resolution defaults)
  // becomes the ROI size.
  if(capture_clip_enable)
    {
      int cw = capture_clip_width;
      int ch = capture_clip_height;
      if(cw <= 0) cw = capture_width;
      if(ch <= 0) ch = capture_height;

      if(cw < 160) cw = UI_CAMERAMONITORCFG_CAPTURE_WIDTH_DEFAULT;
      if(ch < 120) ch = UI_CAMERAMONITORCFG_CAPTURE_HEIGHT_DEFAULT;
      if(cw > 7680) cw = 7680;
      if(ch > 4320) ch = 4320;

      if(cw != capture_clip_width) { capture_clip_width = cw; changed = true; }
      if(ch != capture_clip_height) { capture_clip_height = ch; changed = true; }

      // Clamp ROI size inside the requested (source) capture resolution.
      if(cw > capture_width) { capture_clip_width = capture_width; cw = capture_clip_width; changed = true; }
      if(ch > capture_height) { capture_clip_height = capture_height; ch = capture_clip_height; changed = true; }

      int cx = capture_clip_x;
      int cy = capture_clip_y;
      if(cx < 0) cx = 0;
      if(cy < 0) cy = 0;
      if(cx > 7680) cx = 7680;
      if(cy > 4320) cy = 4320;

      // Keep clip_x / clip_y as raw camera origin. Preferred width/height is the
      // source request, but a ROI as large as that request must still be allowed
      // to start at (clip_x, clip_y); Camera_OpenSelected opens a source that
      // contains origin+size. Collapsing origin here made clip_x=300 / clip_y=200
      // a no-op whenever clip_width/height matched the preferred capture size.

      if(cx != capture_clip_x) { capture_clip_x = cx; changed = true; }
      if(cy != capture_clip_y) { capture_clip_y = cy; changed = true; }
    }

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  if(NormalizeMotionValues()) changed = true;
  #endif

  return changed;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR_CFG::UI_CAMERAMONITOR_CFG(XCHAR* namefile)
* @brief      Constructor.
* @ingroup    EXAMPLES
*
* @param[in]  namefile : Configuration file name.
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR_CFG::UI_CAMERAMONITOR_CFG(XCHAR* namefile) : APPFLOWCFG(namefile)
{
  Clean();

  if(namefile)
    {
      Ini<UI_CAMERAMONITOR_CFG>();
      NormalizeCaptureValues();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         UI_CAMERAMONITOR_CFG::~UI_CAMERAMONITOR_CFG()
* @brief      Destructor.
* @note       VIRTUAL
* @ingroup    EXAMPLES
*
* @return     Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
UI_CAMERAMONITOR_CFG::~UI_CAMERAMONITOR_CFG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_CAMERAMONITOR_CFG::Clean()
* @brief      Cleans the object internal state.
* @note       INTERNAL
* @ingroup    EXAMPLES
*
* @return     void : Does not return a value.
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_CAMERAMONITOR_CFG::Clean()
{
  capture_fps                 = UI_CAMERAMONITORCFG_CAPTURE_FPS_DEFAULT;
  capture_orient_ccw          = UI_CAMERAMONITORCFG_CAPTURE_ORIENT_DEFAULT;
  capture_width               = UI_CAMERAMONITORCFG_CAPTURE_WIDTH_DEFAULT;
  capture_height              = UI_CAMERAMONITORCFG_CAPTURE_HEIGHT_DEFAULT;
  capture_allresolutions      = UI_CAMERAMONITORCFG_CAPTURE_ALLRESOLUTIONS_DEFAULT;

  capture_clip_enable         = UI_CAMERAMONITORCFG_CAPTURE_CLIP_ENABLE_DEFAULT;
  capture_clip_x              = UI_CAMERAMONITORCFG_CAPTURE_CLIP_X_DEFAULT;
  capture_clip_y              = UI_CAMERAMONITORCFG_CAPTURE_CLIP_Y_DEFAULT;
  capture_clip_width          = UI_CAMERAMONITORCFG_CAPTURE_CLIP_WIDTH_DEFAULT;
  capture_clip_height         = UI_CAMERAMONITORCFG_CAPTURE_CLIP_HEIGHT_DEFAULT;

  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  motion_enable               = UI_CAMERAMONITORCFG_MOTION_ENABLE_DEFAULT;
  motion_interval_ms          = UI_CAMERAMONITORCFG_MOTION_INTERVAL_MS_DEFAULT;
  motion_downscale_width      = UI_CAMERAMONITORCFG_MOTION_DOWNSCALE_WIDTH_DEFAULT;
  motion_sensitivity          = UI_CAMERAMONITORCFG_MOTION_SENSITIVITY_DEFAULT;
  motion_min_changed          = UI_CAMERAMONITORCFG_MOTION_MIN_CHANGED_DEFAULT;
  motion_cooldown_ms          = UI_CAMERAMONITORCFG_MOTION_COOLDOWN_MS_DEFAULT;
  motion_startup_ignore_ms    = UI_CAMERAMONITORCFG_MOTION_STARTUP_IGNORE_MS_DEFAULT;
  motion_record_on_detect     = UI_CAMERAMONITORCFG_MOTION_RECORD_ON_DETECT_DEFAULT;
  motion_record_duration_sec  = UI_CAMERAMONITORCFG_MOTION_RECORD_DURATION_SEC_DEFAULT;
  #endif
}
