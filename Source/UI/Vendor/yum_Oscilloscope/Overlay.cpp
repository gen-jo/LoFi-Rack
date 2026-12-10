#include "Overlay.h"

namespace YumAudio::Oscilloscope
{

    // ========================================================================
    // ========================================================================
    Overlay::Overlay (ChannelInfo& channel): processor (channel.getProcessor ()), channelInfo (channel) {}

    void Overlay::prepareToPlay (double sr)
    {
        sampleRate = sr;
        amplitude.reset (sr, amplitudeRampLengthInSeconds.get ());
    }

    void Overlay::setBufferSize (int size)
    {
        buffer.resize (size);
        buffer.fill ({});
    }

    void Overlay::setAmplitudeRampLengthInSeconds (float length)
    {
        amplitudeRampLengthInSeconds.set (length);
    
        if (sampleRate > 0.0)
            prepareToPlay (sampleRate);
    }

    float Overlay::getAmplitudeRampLengthInSeconds() const
    {
        return amplitudeRampLengthInSeconds.get ();
    }

    void Overlay::clear ()
    {
        // JUCE_ASSERT_MESSAGE_THREAD this assertion doesn't make sense anymore, since on a webui we render through a background thread
        
        input = { getValueOnNoInput(), getValueOnNoInput () };
        fillNoInputValue(0.0f, 1.0f);
    }

    void Overlay::clear (Graphics& g)
    {
        input = { getValueOnNoInput(), getValueOnNoInput () };
        fillNoInputValue(g, 0.0f, 1.0f);
    }

    void Overlay::paint (Graphics& g, int numSamplesWanted, juce::AbstractFifo::ScopedRead& readInfo, Phasor<float>& phasor)
    {
        auto colour = getColour ();
        
        if (colour.getAlpha () <= 0.0f)
            return;
        
        g.setColour (getColour ());

        float position = phasor.getLastValue ();
        lastPosition = position;
        
        Path p;

        const auto data = buffer.getRawDataPointer();

        for (int i = 0; i < readInfo.blockSize1; i++)
        {
            auto& src = *(data + readInfo.startIndex1 + i);
            
            if (! isnan(src))
                apply (src, phasor, position, p, g);
            // else { jassertfalse; }
            
            --numSamplesWanted;
        }
        
        for (int i = 0; i < readInfo.blockSize2; i++)
        {
            auto& src = *(data + readInfo.startIndex2 + i);
            
            if (! isnan (src))
                apply (src, phasor, position, p, g);
            // else { jassertfalse; }
            
            --numSamplesWanted;
        }
        
        for (int i = numSamplesWanted; --i >= 0;)
            apply (getValueOnNoInput(), phasor, position, p, g);
            
        if (position > phasor.getValue ())
        {
            /// @TODO DAVID
//            DBG ("Problems with phasor.inc: " << position << ", " << phasor.getValue ());
        }
    }

    void Overlay::reset()
    {
        lastPosition = 0.0;
    }

    void YumAudio::Oscilloscope::Overlay::setArea (const Rectangle<int>& bounds, const Rectangle<int>& originalBounds)
    {
        area = bounds;
        
        if (originalBounds.isEmpty ())
            originalArea = area;
        else
            originalArea = originalBounds;
    }
    
    void Overlay::write (const float *d, int numSamples, AbstractFifo::ScopedWrite& info)
    {
        FloatVectorOperations::copy(buffer.getRawDataPointer() + info.startIndex1, d, info.blockSize1);
        FloatVectorOperations::copy(buffer.getRawDataPointer() + info.startIndex2, d + info.blockSize1, info.blockSize2);
    }



    void Overlay::apply (float sample, Phasor<float>& phasor, float& position, Path& p, Graphics& g)
    {
        if (auto gain = abs (sample); gain > amplitude.getCurrentValue ())
        {
            if (gain < 999.f)
                amplitude.setCurrentAndTargetValue(gain);
            else
                amplitude.setCurrentAndTargetValue(0);
        }
        else
            amplitude.setTargetValue (gain);
        
        
        float xStart = lastPosition * area.getWidth () + area.getX ();
        float xEnd = position * area.getWidth () + area.getX ();
        
        int iStart = floor (xStart);
        int iEnd = floor (xEnd);

        const float currentAmp = amplitude.getNextValue ();

        input = input.getUnionWith (sample);
        amps = amps.getUnionWith (currentAmp);
        
        float yStart, yEnd;

        if ( iStart < iEnd || iStart - iEnd > 2 )
        {
            {
                /**
                 This one is really hacky as *sometimes* we miss a pixel here and iStart - lastEndX is 2. There might be a better fix for this, but so far it's enough.
                 Weired – this always happens for sample number 149 or 150 if you go on step back in the call stack from here check iterator variable int i.
                 */
                if (auto deltaX = iStart - lastEndXPos; deltaX > 0 && deltaX < 10)
                    iStart = lastEndXPos;
                
                lastEndXPos = iEnd;
            }

            float xStart, yStart;

            xStart = iStart;
            xEnd = iEnd;

            if (getAbsoluteWaveformMode())
            {
                auto fill = [&] (float x1, float y1, float x2, float y2){
                    if (getAbsoluteWaveformMode())
                    {
                        g.fillRect (x1, y1, x2 - x1, y2 - y1);
                    }
                };
                
                const auto db = jlimit (absoluteWaveformModeRange.start,
                                      absoluteWaveformModeRange.end,
                                      Decibels::gainToDecibels (amps.getEnd()));
                const auto normalized = absoluteWaveformModeRange.convertTo0to1 (db);
                
                yStart = (1.0f - normalized) * area.getHeight ();
                yEnd = area.getHeight (); // * (1.0f - yEnd);

                if (xStart < xEnd)
                {
                    fill (xStart, yStart, xEnd, yEnd);
                }
                else
                {
                    fill (xStart, yStart, area.getRight (), yEnd);
                    fill (area.getX (), yStart, xEnd, yEnd);
                }
            }
            else
            {
                auto draw = [&, currentAmp] (float x1, float y1, float x2, float y2){
                    float lineStrength{ getLineStrength() };

                    if (getPaintZeroLine () || currentAmp > 0.0f)
                        g.drawLine(x1, y1, x2, y2, lineStrength);
                };

                if (! getPaintZeroCrossings())
                    if (input.getStart () <= 0.0f && input.getEnd () >= 0.0f)
                        goto NEXT;
                
                if (input.getStart() <= -999)
                    goto NEXT;
                
                yStart = Helpers::sampleToY (input.getStart (), area);
                yEnd = Helpers::sampleToY (input.getEnd (), area);
            
                bool switchStartEnd{ start >= input.getEnd () };

                if (switchStartEnd)
                    std::swap(yEnd, yStart);

                if (xStart < xEnd)
                    draw (xStart, yStart, xEnd, yEnd);
                else
                {
                    auto height = yEnd - yStart;
                    auto n = (xStart - area.getX () / area.getWidth ());
                    auto ratio = 1.0f - n / area.getWidth ();
        
                    auto y1 = yStart + height * ratio;
                    
                    draw (xStart, yStart, area.getRight (), y1);
                    draw (0.0f, y1, xEnd, yEnd);
                }
                
            }
            
            NEXT:

            input = { sample, sample };
            amps = { currentAmp, currentAmp };
            
            start = sample;
            
            lastPosition = position;
        }

        
        position = phasor.incValue (position, 1);
        
    }
    
    void Overlay::fillNoInputValue(float from, float to)
    {
        if (getAbsoluteWaveformMode())
            return;
        
        if (! getPaintZeroLine ())
            return;

        auto& img = channelInfo.getWaveformImage ();
        
        if (! img.isValid())
            return;
        
        Graphics g{ img };

        g.setColour (getColour ());
        
        auto value = getValueOnNoInput ();
        g.drawLine (from * area.getWidth () + area.getX (), Helpers::sampleToY (value, area), to * area.getWidth () + area.getX (), Helpers::sampleToY (value, area), getLineStrength ());
    }

    void Overlay::fillNoInputValue(Graphics& g, float from, float to)
    {
        if (getAbsoluteWaveformMode())
            return;
        
        if (! getPaintZeroLine ())
            return;
        
        g.setColour (getColour ());
        
        auto value = getValueOnNoInput ();
        g.drawLine (from * area.getWidth () + area.getX (), Helpers::sampleToY (value, area), to * area.getWidth () + area.getX (), Helpers::sampleToY (value, area), getLineStrength ());
    }
}
