#pragma once
#include <yum_Helpers/yum_Helpers.h>
#include "RangeValuesOverlay.h"

#include <yum_Helpers/yum_Helpers.h>

#if UseWebUI
    #include <yum_WebSocket/yum_WebSocket.h>
#endif

#define TEST_TIMER_FALLBACK 0

#if OSCILLOSCOPE_DISPLAY_LIMIT
    #include "DisplayManagement.h"
#endif

namespace YumAudio
{
namespace Oscilloscope
{
    // ====================================================================
    // ====================================================================
    class Display   : public Component
                    , public Timer
#if OSCILLOSCOPE_DISPLAY_LIMIT
                    , public DisplayManagement::Listener
#endif
    {
    public:
        /** Creates a visualiser with the given number of channels. */
        Display (Processor& waveFormDisplayProcessor);
        ~Display() override;

#if OSCILLOSCOPE_DISPLAY_LIMIT
        SharedResourcePointer<DisplayManagement> displayManagement;
        void numDisplaysChanged(int numDisplays, int indexOfThisInstance);
        Atomic<int> displayIndex{ -1 };
#endif

        void init (std::unique_ptr<Drawable> bg, std::unique_ptr<Drawable> shine);
        void init (const char* bgImg_, const int bgImgSize_, const char* shineImg_, const int shineImgSize_);
        void init (const Image& bg_, const Image& shine);

        void setBgImage (const Image& img);
        void setFallbackSvgBackground (std::unique_ptr<Drawable>);
        
        void setShineImage (const Image& img);
        void setMask (std::unique_ptr<Drawable> mask, bool nonZeroWinding = false);
        
        void setShowRangeValues (bool showRangeValues, 
                                  const Font& font = Font().withPointHeight (8.f), 
                                  const Colour& colour = Colours::white.withAlpha (0.75f), 
                                  const Justification& just = Justification::centredLeft,
                                  const float indentX = 8.f, 
                                  const Array<float>& numbers = RangeValuesOverlay::defaultNumbers,
                                  const Array<float>& numbersAbs = RangeValuesOverlay::defaultNumbersAbs);
            
        RangeValuesOverlay* getRangeValuesOverlay () { return rangeValuesOverlay.get(); }

#ifdef WAVE_FORM_DISPLAY_DEMO
        void setBpm (float bpm) { currentBpm = bpm; }
#endif

        double lastDisplayUpdateTime{ 0.0 };
        double deltaDisplayUpdateTime{ 0.0 };
        double timePassedInMs{ 0.0 };

        double readPosition{ 0.0 };
        double idealReadPosition{ 0.0 };
        double readOffset{ 0.0 };

        const static inline double samplesToValuesPerPixel (int samplesPerPixel, double resolution) noexcept
        {
            return samplesPerPixel / resolution;
        }
        const static inline double millisecondsToValues (double ms, double resolution) noexcept
        {
            return millisecondsToSamples (ms, resolution) / resolution;
        }
        const static inline double millisecondsToSamples (double ms, double samplerate) noexcept
        {
            return ms / 1000.0 * samplerate;
        }
        const static inline double samplesToMilliseconds (double samples, double samplerate) noexcept
        {
            return samples / samplerate * 1000.0;
        }

        void updatePaths();
        void paintPaths (Graphics& g);

        void paint (Graphics&) override;
        void draw (Graphics& g, Rectangle<float> area);

        [[deprecated ("There are no more paint styles as everything is painted using lines. Should look good in any cases though")]]
        void setStyles (const Array<ChannelInfo::PaintStyle>& styles) { jassertfalse;  }
        [[deprecated ("There are no more paint styles as everything is painted using lines. Should look good in any cases though")]]
        void setStyle (const ChannelInfo::PaintStyle& style, int channelIndex) { jassertfalse; }
        [[deprecated ("There are no more paint styles as everything is painted using lines. Should look good in any cases though")]]
        void setStyleForAllChannels (const ChannelInfo::PaintStyle& style) { jassertfalse; }

        void setChannelColours (const Array<Colour>& colours) { getChannelInfo().setColours (colours); }
        void setChannelColour (const Colour& c, int channelIndex) { getChannelInfo().setColour (c, channelIndex); }
        void setColoursForAllChannels (const Colour& c) { getChannelInfo().setColoursForAll (c); }

        void setLineStrengthForAllChannels (const float strength);
        void setLineStrengths (const Array<float>& strengths) { getChannelInfo().setLineStrengths (strengths); }
        void setLineStrength (float lineStrength, int channelIndex)
        {
            getChannelInfo().setLineStrength (lineStrength, channelIndex);
        }

        [[deprecated("This does not affect anything anymore and is not required with the new way of painting.")]]
        void setMinimumLineStrength (const Array<float>& widths) { jassertfalse; }
        [[deprecated("This does not affect anything anymore and is not required with the new way of painting.")]]
        void setMinimumLineStrength (float width) { jassertfalse; }
        [[deprecated("This does not affect anything anymore and is not required with the new way of painting.")]]
        void setMinimumLineStrength (float width, int channelIndex) { jassertfalse; }

        void setAlphasForAllChannels (const float alpha) { getChannelInfo().setAlphaForAllChannels (alpha); }
        void setAlphas (const Array<float>& alphas) { getChannelInfo().setAlphas (alphas); }
        void setAlpha (float alpha, int channelIndex) { getChannelInfo().setAlpha (alpha, channelIndex); }

        void setIndents (float x, float y);
        void setIndents (BorderSize<float>);

        void setXTranslation (float xTrans);
        void setYTranslation (float yTrans);
        
        void setSplitLineStereoMode (bool split);
        void setChannelAlpha (int ch, float alpha); //

        void setPaintZeroLineForAllChannels (bool showZeroLine) { getChannelInfo().setPaintZeroLine (showZeroLine);}
        void setPaintZeroLine (const Array<bool>& showZeroLine) { getChannelInfo().setPaintZeroLine (showZeroLine); }
        void setPaintZeroLine (bool showZeroLine, int channelIndex) { getChannelInfo().setPaintZeroLine (showZeroLine, channelIndex); }

        void setPaintZeroCrossingsForAllChannels (bool showZeroCrossings) { getChannelInfo().setPaintZeroCrossings (showZeroCrossings); }
        void setPaintZeroCrossings (const Array<bool>& showZeroCrossings) { getChannelInfo().setPaintZeroCrossings (showZeroCrossings); }
        void setPaintZeroCrossings (bool showZeroCrossings, int channelIndex) { getChannelInfo().setPaintZeroCrossings (showZeroCrossings, channelIndex); }
        
        void setAbsoluteWaveformMode (bool enableAbsoluteWaveform);
        bool getAbsoluteWaveformMode();
        
        void setImageOversampling (int oversampling) { getChannelInfo ().setImageOversampling (oversampling); }
        int getImageOversampling () const { return getChannelInfo ().getImageOversampling (); }
        
        void setRangeForAbsoluteWaveformMode (NormalisableRange<float> range);
        NormalisableRange<float> getRangeForAbsoluteWaveformMode();
        
        void setAmplitudeRampLengthInSeconds (float lengthInSeconds) { getChannelInfo ().setAmplitudeRampLengthInSecondsForAll (lengthInSeconds); }
        float getAmplitudeRampLengthInSeconds () const { return getChannelInfo ().getAmplitudeRampLengthInSeconds (); }

        void resized() override;
        void setArea (const Rectangle<int>& area, int overlayIndex);

        float getAspectRatio() { return constrainer.getFixedAspectRatio(); }

        /** this will set the display lenght in seconds for the timing settings 1/1. use this, if you e.g. have no audio playhead.
            If you want to use your audio playhead again, call clearDisplayLengthInSeconds or set this to < 0.
         
            @see clearDisplayLengthInSeconds
         */
        void setDisplayTimeInSeconds (double seconds);
        double getDisplayTimeInSeconds();
        void clearDisplayTimeInSeconds();

        /** Resets / clears all (-1) or a specific channel
         */
        void reset();

        void setDisplayMode (Mode mode);
        Mode getDisplayMode();

        void setDisplayMode (int mode);

        /**
         @arg resolution – a value between 0 and 1
         */
        void setResolution (float resolution);

        ComboBox timeSignatureBox;
        TextButton resetButton{ "Reset" };
        ComboBox modeBox;
        ComboBox channelCountBox;
        ComboBox overlayCountBox;
        
        YumAudio::ThreadSafeButton absWaveformButton   { "ABS WAVEFORM" };

        ChannelInfo& getChannelInfo() const;
        int getTotalNumLayers();
        int getNumOverlaysPerChannel() { return getChannelInfo().getNumOverlaysPerChannel(); }

        void setModeNames (const StringArray& modeNames);
        StringArray getCurrentModeNames() const;

        TimeSignature getCurrentTimeSignature() const { return timeSignatures[timeSignatureIndex.get()]; }
        double getCurrentBpm () const { return processor.currentBpm.get(); }
        
        Rectangle<int> getTotalWaveArea () const { return waveArea; }

        std::function<void(bool isShitty)> onIsShittyHostChanged;

        // This is only useful, if you're trying to render an image without displaying it (ie for the WebUI). 
        // In JUCE you should just add this component as a child and ignore this function.
        Image externalRenderingImg;
        bool renderToImage (Image& img); //returns true if a frame was generated
        
        #if UseWebUI
            WebSocketServer::ServerFunctionProvider getDisplayFunctions ();
        #endif 

         
        FpsLimiter fpsLimiter;
    private:

#if JUCE_DEBUG && TEST_TIMER_FALLBACK
        int numFramesToFallback{ 250 };
#endif
        BorderSize<float> borders;


        Clock clock;
        void vBlankCallback ();
        // LoFi Rack: lambda instead of std::bind, which is ambiguous with JUCE 8's VBlankAttachment.
        VBlankAttachment vBlankAttachment{ this, [this] { vBlankCallback(); } };

        // timer runs on 24 fps and continues reading and painting when vBlankCallbacks stops
        void timerCallback () override;
        Atomic<double> lastVBlankUpdate{ 0. };

        Processor& processor;
        ChannelInfo& channelInfo;

#if JUCE_DEBUG && OSCILLOSCOPE_DEBUG
        Label framerateLabel;
        Label debugLabel;
        float lastOffset;
#endif
        
        StringArray ModeNames{ "Free", "Trigger", "Static" };
        
        void checkBpm();
        void bpmChanged() { updateTimeData(); }

        Atomic<float> splitLineStereo{ false };

        Atomic<double> displayTimeInSeconds{ 1.0f };
        Atomic<int> timeSignatureIndex{ 0 };
        Atomic<bool> absoluteWaveformMode{ false };

        Atomic<float> outputResolution{ 0.1f };

        // Private Members
        std::unique_ptr<Drawable> bg;
        std::unique_ptr<Drawable> shine;
        std::unique_ptr<Drawable> mask;
        Path maskPath;
        bool nonZeroWinding{ false };
        
        const char* bgImg;
        int bgImgSize = -1;
        const char* shineImg;
        int shineImgSize = -1;

        Image bgImage;
        std::unique_ptr<Drawable> fallbackSvgBackground;
        
        Image shineImage;

        Image oscilloscopeImage;

        float xIndent{ 0 };
        float yIndent{ 0 };
        float xTrans{ 0.0f };
        float yTrans{ 0.0f };
        
        Rectangle<int> bgArea;

        Atomic<float> channelAlpha[2]{ 1.0f, 1.0f };

        bool firstResizeDone{ false };

        ComponentBoundsConstrainer constrainer;

        // Private Methods
        void setAspectRatio();

        /** transforms a point with a range x (0 - size) and y ( 0 - 1) to fit in area. this seems to be much more efficient than
         * using affine transforms on paths.
         */
        Point<float> transformPoint (Point<float>, const Rectangle<float>& area, float widthOverSize);

        const Image getBackground();
        const Image getShine();
        Rectangle<int> waveArea;

        Image parentImage;

        void updateTimeData();
        float lastBpm = 0;

        CallCounter counter;
       
        Atomic<bool> checkedForShittyHost{ false };
        Atomic<bool> isShittyHost{ false };
        std::unique_ptr<Drawable> shittyHostWarningIcon;
        Rectangle<float> shittyHostWarningIconArea;
        Rectangle<float> shittyHostWarningTextArea;
        static inline const String shittyHostWarning { "OpenGL disabled" };
        const Colour shittyHostWarningColour { Colour (0xFFe0d83f) };

        const static inline int maxFpsForShittyHosts{ 24 };

        std::unique_ptr<RangeValuesOverlay> rangeValuesOverlay;

#ifdef WAVE_FORM_DISPLAY_DEMO
        float currentBpm{ 120 };
#endif
        JUCE_DECLARE_WEAK_REFERENCEABLE (Display)
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Display)

    }; // end class Displays

    static const unsigned char shittyHostWarningIconData[] = "<svg viewBox=\"0 0 24 24\" xmlns=\"http://www.w3.org/2000/svg\" fill=\"#e0d83f\" stroke=\"#e0d83f\"><g id=\"SVGRepo_bgCarrier\" stroke-width=\"0\"></g><g id=\"SVGRepo_tracerCarrier\" stroke-linecap=\"round\" stroke-linejoin=\"round\"></g><g id=\"SVGRepo_iconCarrier\"> <path fill=\"none\" stroke=\"#e0d83f\" stroke-linejoin=\"round\" stroke-width=\"2\" d=\"M12,3 L22,21 L2,21 L12,3 Z M12,9 L12,15 M12,16 L12,18\"></path> </g></svg>";
} // end namespace Oscilloscope
} // end namespace YumAudio
