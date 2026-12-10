#pragma once

namespace YumAudio::Oscilloscope
{
    class ChannelInfo;
    class Processor;

    class Overlay
    {
    public:
        enum PaintStyle
        {
            FillPath,
            DrawPath
        };

        Overlay (ChannelInfo& channel);

        // DSP methods
        void prepareToPlay (double samplerate);
        void write (const float *d, int numSamples, AbstractFifo::ScopedWrite& info);
        
        // UI methods
        void clear();
        void clear (Graphics& g);

        void paint (Graphics& g, int numSamplesWanted, juce::AbstractFifo::ScopedRead& readInfo, Phasor<float>& phasor);
        void reset ();
        
        float lastPosition{ 0.0 };
        
        void setColour (Colour newColour) { colour = newColour.getARGB(); }
        Colour getColour() const { return Colour { colour.get() }; }

        void setAlpha (float a) { setColour (getColour ().withAlpha (a)); }
        float getAlpha() const { return getColour ().getAlpha (); }

        void setLineStrength (float strength) { lineStrength = strength; }
        float getLineStrength() { return lineStrength.get(); }
        
        void setPaintZeroLine (bool paintZero) { paintZeroLine = paintZero; }
        bool getPaintZeroLine () const { return paintZeroLine.get(); }
        
        void setPaintZeroCrossings (bool shouldPaint) { paintZeroCrossings = shouldPaint; }
        bool getPaintZeroCrossings () const { return paintZeroCrossings.get(); }

        /** sets the area for this overlay. as bounds may be transformed you can set originalBounds to store the non transformed area
        */
        void setArea (const Rectangle<int>& bounds, const Rectangle<int>& originalBounds = {});
        Rectangle<int> getArea() const { return area; }
        Rectangle<int> getOriginalArea () const { return originalArea; }

        void setValueOnNoInput (float value) { valueOnNoInput.set (value); }
        float getValueOnNoInput() const { return valueOnNoInput.get(); }

        void setBufferSize (int size);
        int getBufferSize() const { return buffer.size(); }
                    
        void setAbsoluteWaveformMode (bool isAbsolute) { absoluteWaveformMode = isAbsolute; }
        bool getAbsoluteWaveformMode() const { return absoluteWaveformMode.get(); }
        
        void setRangeForAbsoluteWaveformMode (const NormalisableRange<float>& range) { absoluteWaveformModeRange = range; }
        NormalisableRange<float> getRangeForAbsoluteWaveformMode() const { return absoluteWaveformModeRange; }
        
        void setAmplitudeRampLengthInSeconds (float rampLength);
        float getAmplitudeRampLengthInSeconds () const;
        
    private:
        
        // References
        Processor& processor;
        ChannelInfo& channelInfo;
        
        // DSP variables
        SmoothedValue<float> amplitude;
        Atomic<float> amplitudeRampLengthInSeconds{ 0.005f };
        double sampleRate{ 0.0 };

        Array<float> buffer;
        
        // UI variables
        Path path;
        Rectangle<int> area;
        Rectangle<int> originalArea;

        Range<float> input{ 0.f, 0.f };
        float start = 0.0f;
        Range<float> amps{ 0.f, 0.f };
        
        int lastEndXPos{ 0 };

        Atomic<uint32> colour;
        
        NormalisableRange<float> absoluteWaveformModeRange{ -100.0f, 12.0f, 1.0f, 1.0f };
        
        Atomic<float> alpha{ 1.0f };
        Atomic<float> lineStrength{ 1.0f };
        Atomic<float> valueOnNoInput{ 0.0f };
        Atomic<bool> paintZeroLine{ true };
        Atomic<bool> paintZeroCrossings{ true };
        
        Atomic<bool> absoluteWaveformMode{ false };
        
        // UI methods
        void apply (float sampleValue, Phasor<float>& phasor, float& position, Path& p, Graphics& g);
        
        void fillNoInputValue (float from, float to);
        void fillNoInputValue (Graphics&g, float from, float to);
    }; // End class Overlay
}

