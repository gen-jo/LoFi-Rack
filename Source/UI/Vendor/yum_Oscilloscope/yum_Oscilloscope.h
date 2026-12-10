/***********************************************************************************
 BEGIN_JUCE_MODULE_DECLARATION

  ID:               yum_Oscilloscope
  vendor:          Yum Audio
  version:          1.0.0
  name:             Yum Audio Oscilloscope
  description:
  website:
  license:

  dependencies:     juce_core juce_audio_basics juce_events juce_data_structures juce_graphics juce_gui_basics juce_gui_extra juce_audio_processors yum_ThreadSafeSlider yum_Helpers
  OSXFrameworks:
  iOSFrameworks:
  linuxLibs:
  mingwLibs:

 END_JUCE_MODULE_DECLARATION
***********************************************************************************/
#pragma once


#define SimulateSignal 0

//these are currently only used by implementations
#define MaxNumOscilloscopeChannels 2
#define MaxNumOscilloscopeLayers 3
#define DontPaintAudioFlagValue -500.0f

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_data_structures/juce_data_structures.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_gui_extra/juce_gui_extra.h>

#include <yum_ThreadSafeSlider/yum_ThreadSafeSlider.h>
#include <yum_Helpers/yum_Helpers.h>

/** Config: OSCILLOSCOPE_DISPLAY_LIMIT
 *  If enabled, the maximum number of displays can be set. If the limit is reached, no more displays will be created.
 */
#ifndef OSCILLOSCOPE_DISPLAY_LIMIT
#define OSCILLOSCOPE_DISPLAY_LIMIT 0
#endif

using namespace juce;

#ifndef OSCILLOSCOPE_DEBUG
#define OSCILLOSCOPE_DEBUG 0
#endif

#ifndef OSCILLOSCOPE_TESTS
#define OSCILLOSCOPE_TESTS 0
#endif

#if OSCILLOSCOPE_TESTS

class OscilloscopeTestRunner : public UnitTestRunner
{
public:
    const static inline String category{ "oscilloscope" };
    
    OscilloscopeTestRunner () { runTestsInCategory (category); }
};

class OscilloscopeUnitTest : public UnitTest
{
public:
    OscilloscopeUnitTest (const String& name) : UnitTest (name, OscilloscopeTestRunner::category) {}
};

#endif

#include "Constants.h"
#include "Helpers.h"
#include "ChannelInfo.h"
#include "Processor.h"
#include "Display.h"

namespace YumAudio { namespace Oscilloscope { using PaintStyle = Overlay::PaintStyle; } }
