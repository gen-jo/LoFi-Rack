#pragma once

#include "DisplayMode.h"
#include "Phasor.h"
#include "Overlay.h"

namespace YumAudio
{
namespace Oscilloscope
{
    class Processor;
    class Display;

    struct Clock
    {
        double lastTime{ 0.0 };
        double deltaTime{ 0.0 };
        double now{ 0.0 };
        double totalTime{ 0.0 };
        
        bool tick ()
        {
            now = Time::getMillisecondCounterHiRes ();
            
            if (lastTime != 0.0f)
                deltaTime = now - lastTime;
            
            totalTime += deltaTime;
            
            lastTime = now;
            
            return deltaTime > 0.0;
        };
        
        void reset ()
        {
            lastTime = 0.0;
            deltaTime = 0.0;
            now = 0.0;
            totalTime = 0.0;
        }
        
        double getTimeSinceLastTick ()
        {
            return Time::getMillisecondCounterHiRes () - lastTime;
        }
    };

    class ChannelInfo: public ComponentListener, public Thread
    {
    public:
        
        struct ReadMode
        {
            ReadMode() {}
            ReadMode (const ReadMode& other) { mode = other.mode; }
            ReadMode (const Mode& m) { mode = m; }

            Mode mode{ FreeMode };

            bool operator== (const ReadMode& other) { return mode == other.mode; }
            ReadMode& operator= (const Mode& m)
            {
                mode = m;
                return *this;
            }

            operator int() const { return mode; }
        };

        typedef Overlay::PaintStyle PaintStyle;

        ChannelInfo (Processor& o, int numChannels = 2, int numOverlays = 2);

        void setNumChannels (int numChans) noexcept;
        void setNumOverlaysPerChannel (int numOverlays) noexcept;

        void clear (int numChannels, int numOverlays) noexcept;
        void clear() noexcept;

        void pushBuffer (const float*const * d, int numChannels, int numSamples, AudioPlayHead* playHead = nullptr) noexcept;

        CriticalSection& getLock() { return processingLock; }

        /** This will cause the buffer being cleared at sampleIndex of the next incoming buffer. Called on the audio thread.
         */
        void resetAtSample (int sampleIndex);

        /**
         */
        void prepareToPlay (double sampleRate, int numSamplesPerBlock);

        /**
         */
        OwnedArray<Overlay>& getOverlays() { return overlays; }

        /**
         */
        void setColour (Colour c, int overlayIndex);

        /**
         */
        void setColours (const Array<Colour>& colours);

        /**
         */
        void setColoursForAll (const Colour& c);

        /**
         */
        void setAlpha (float alpha, int channelIndex);

        /**
         */
        void setAlphas (const Array<float>& alphas);

        /**
         */
        void setAlphaForAllChannels (float alpha);

        /**
         */
        void setLineStrength (float lineStrength, int channelIndex);
        /**
         */
        void setLineStrengths (const Array<float>& lineStrengths);

        /**
         */
        void setLineStrength (const float strength);

        /**
         */
        void setPaintZeroLine (const Array<bool>&);

        /**
         */
        void setPaintZeroLine (bool);

        /**
         */
        void setPaintZeroLine (bool, int channelIndex);
        

        /**
         */
        void setPaintZeroCrossings (const Array<bool>&);
        
        /**
         */
        void setPaintZeroCrossings (bool);
        
        /**
         */
        void setPaintZeroCrossings (bool, int channelIndex);

        /**
         */
        int getNumChannels() const { return numChannels; }

        /**
         */
        int getNumOverlaysPerChannel() const { return numOverlaysPerChannel; }

        /**
         */
        int getChannelForOverlay (int index) const { return index / numOverlaysPerChannel; }

        /**
         */
        void setArea (const Rectangle<int>& area, int overlayIndex);

        /**
         */
        void setStyles (const Array<Overlay::PaintStyle>& styles);

        /**
         */
        void setStyle (const Overlay::PaintStyle& style, int channelIndex);

        /**
         */
        void setStyleForAll (const PaintStyle& style);

        /**
         */
        void setValueOnNoInputForAll (const float value);

        /**
         */
        void setValueOnNoInput (const float value, int channelIndex);

        /**
         */
        void setValueOnNoInput (const Array<float> values);

        /**
        */
        void setAbsoluteWaveformMode (bool isAbsolute);
        
        /**
         */
        bool getAbsoluteWaveformMode () const;

        void setRangeForAbsoluteWaveformMode (const NormalisableRange<float>& range);
        NormalisableRange<float> getRangeForAbsoluteWaveformMode () const;

        void setDisplayMode (Mode mode);
        Mode getDisplayMode () const;
        
        /** update the smoothed value object of all overlays */
        void setAmplitudeRampLengthInSecondsForAll (float lengthInSeconds);

        /** returns the smoothed value ramp length in seconds of the first overlay */
        float getAmplitudeRampLengthInSeconds () const;

        /**
         */
        Overlay* getOverlay (int index) const;

        /**
         */
        Overlay* getLastOverlay() { return getOverlay (overlays.size() - 1); }

        /**
         */
        Display* getDisplay() const { return display; }
        Rectangle<int> getTotalWaveArea () const;

        Processor& getProcessor () { return processor; }
        
        CriticalSection& getUiLock (){ return lock; }
        
        Image& getWaveformImage (){ return waveformImage; }
        
        const float& getWaveformImageOffset () { return imageOffset; }
        
        void setImageOversampling (int oversampling) { imageOversampling.set (oversampling); updateOverlayAreas(); prepareWaveformImage(); }
        int getImageOversampling () const { return jmax (1, imageOversampling.get()); }
        
        AffineTransform getProcessingTransform () const { return AffineTransform::scale (getImageOversampling ()); }
        
        /** this will set the display lenght in seconds for the timing settings 1/1. use this, if you e.g. have no audio playhead.
            If you want to use your audio playhead again, call clearDisplayTimeInSeconds or set this to < 0.
         
            @see clearDisplayTimeInSeconds
         */
        void setDisplayTimeInSeconds (double lengthInSeconds);
        double getDisplayTimeInSeconds () const;
        void clearDisplayTimeInSeconds ();
        
    private:
        friend class Processor;
        friend class Display;

        Optional<AudioPlayHead::PositionInfo> lastPosition;
        
        // References
        Processor& processor;
        Display* display{ nullptr };

        // DSP members
        Atomic<double> sampleRate{ 0 };
        Atomic<int> numSamplesPerBlockExpected{ 0 };
        
        Atomic<int> numSamplesBehind{ 1024 };
        std::unique_ptr<AbstractFifo> fifo;
        Atomic<bool> newAudioSinceLastPaint{ false };
        Atomic<bool> blockedPainting{ false };
        
        CriticalSection processingLock;
        
        int resetSampleIndex{ 0 };
        
        // UI related members
        Phasor<float> phasor;

        Image waveformImage;
        Image imageToDisplay;
        
        float imageOffset{ 0.0f };

        int lastStartX{ };
        int lastEndX{ };
        
        Atomic<int> imageOversampling{ 1 };
        
        Atomic<Mode> displayMode{ FreeMode };
        
        struct SampleInfo
        {
            SampleInfo () {}
            SampleInfo (const AudioPlayHead::PositionInfo& pos, bool reset) : positionInfo (pos), reset (reset) {}

            // Copy constructor
            SampleInfo (const SampleInfo& other) : positionInfo (other.positionInfo), reset (other.reset) {}
            
            Optional<AudioPlayHead::PositionInfo> positionInfo;
            bool reset{ false };
        };
        Array<SampleInfo> sampleInfos;
        OwnedArray<Overlay> overlays;
        
        int numChannels;
        int numOverlaysPerChannel;
        int totalNumLayers; // this is numChannels * numOverlaysPerChannel

        int displayWidth{ 0 };
        Atomic<bool> hasBeenResized{ false };
        int bufferSize{ 0 };
        int positionMask{ 0 };
        
        // if no audio playhead is given this one will be used
        Atomic<double> defaultBpm{ 120.0 };
        
        Atomic<double> displayLengthInSeconds{ 2.0f };

        // the locking between ui and our ui helper thread
        CriticalSection lock;
        
        // Methods
        bool isPrepard();

        void setDisplay (Display* display);
        void removeDisplay();

        void componentMovedOrResized (Component& component, bool wasMoved, bool wasResized) override;

        void updateOverlayBuffers();
        void prepareWaveformImage();
        
        void clearImage (const Rectangle<int> rect = {});
        void clearImage (Graphics& graphics, const Rectangle<int> rect = {});
        
        /** @returns the number of available samples of the first overlay
         */
        int getNumSamplesReady () const;
        
        // Thread
        void run () override;
        
        // Reading
        void read (Clock& clock);
        
        /** updates the position manually. us this, if there is no playhead
         */
        void updatePositionManually (AudioPlayHead::PositionInfo& position, bool running, double displayLengthInSeconds);
        

        /** used to update areas after transform has changed */
        void updateOverlayAreas ();

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChannelInfo)
    };

}; // namespace yum_Oscilloscope

}; // namespace YumAudio
