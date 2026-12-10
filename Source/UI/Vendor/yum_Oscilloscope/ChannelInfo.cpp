#include "ChannelInfo.h"
#include "ChannelInfo.h"
#include "yum_Oscilloscope.h"

namespace YumAudio
{
namespace Oscilloscope
{

    // ========================================================================
    // ========================================================================
    ChannelInfo::ChannelInfo (Processor& o, int numChannels, int numOverlays): Thread ("YummyOscilloscope"), processor (o)
    {
        clear (numChannels, numOverlays);
    }

    void ChannelInfo::setNumChannels (int numChans) noexcept { clear (numChans, getNumOverlaysPerChannel()); }

    void ChannelInfo::setNumOverlaysPerChannel (int numOverlays) noexcept { clear (getNumChannels(), numOverlays); }

    void ChannelInfo::clear (int numChannels, int numOverlays) noexcept
    {

        ScopedLock sl{ processingLock };

        this->numChannels = numChannels;
        this->numOverlaysPerChannel = numOverlays;
        this->totalNumLayers = numChannels * numOverlays;

        overlays.removeRange (totalNumLayers, overlays.size() - totalNumLayers);

        for (auto& o: overlays)
            o->clear();

        for (int i = overlays.size(); i < totalNumLayers; i++)
        {
            auto o = overlays.add (new Overlay (*this));
            o->clear();
        }
    }

    void ChannelInfo::clear() noexcept
    {
        clearImage ();
        
        for (auto& o: overlays)
            o->clear();
    }

    void ChannelInfo::pushBuffer (const float*const * d, int numChannels, int numSamples, AudioPlayHead* playHead) noexcept
    {
        ScopedTryLock sl{ getLock() }; // fails on opening ui, resizing ui, changing mode or displayed time

        if (!sl.isLocked() || !display || displayWidth <= 0)
        {
            resetAtSample (-1);
            return;
        }
        
        jassert (totalNumLayers == numChannels);
         jassert (resetSampleIndex < numSamples);

        // call prepare to play first
        jassert (fifo);
        if (fifo)
        {
            AbstractFifo::ScopedWrite info;
            fifo->prepareToWrite (numSamples, info.startIndex1, info.blockSize1, info.startIndex2, info.blockSize2);
            
            auto position = playHead ? playHead->getPosition () : Optional<AudioPlayHead::PositionInfo> ();
            const int numWritten = info.blockSize1 + info.blockSize2;
            
            if (numWritten < numSamples)
            {
                DBG ("Buffer overflow");
                numSamples = numWritten;
            } else if (numWritten > numSamples)
            {
                DBG ("Written to many samples");
            }
            
            for (int chan = jmin (overlays.size(), numChannels); --chan >= 0;)
                overlays.getUnchecked (chan)->write (d[chan], numSamples, info);
        
            // this can be done more efficiently by filling with false and then setting the one index to true
            for (int i = 0; i < info.blockSize1; i++)
            {
                const int srcIndex = i;
                auto& ref = sampleInfos.getReference (i + info.startIndex1);
                ref.reset = srcIndex == resetSampleIndex;
//                if (ref.reset)
//                {
//                    DBG ("OSCIL | RESET SPIKE PROCESSESED");
//                }
                ref.positionInfo = position;
            }
            
            for (int i = 0; i < info.blockSize2; i++)
            {
                const int srcIndex = i + info.blockSize1;
                auto& ref = sampleInfos.getReference (i + info.startIndex2);
                ref.reset = srcIndex == resetSampleIndex;
                ref.positionInfo = position;
            }
            
            fifo->finishedWrite (info.blockSize1 + info.blockSize2);
            
            newAudioSinceLastPaint.set (true);
        }

        resetAtSample(-1);
    }

    void ChannelInfo::resetAtSample(int sampleIndex)
    {
        jassert (sampleIndex < numSamplesPerBlockExpected.get());
        resetSampleIndex = sampleIndex;
    }

    void ChannelInfo::prepareToPlay(double sampleRate, int numSamplesPerBlock)
    {
        this->sampleRate = sampleRate;
        this->numSamplesPerBlockExpected = numSamplesPerBlock;
        this->numSamplesBehind = jmax (1024, numSamplesPerBlock * 4);
        
        phasor.prepareToPlay (sampleRate, numSamplesPerBlock);
        
        for (auto& o: overlays)
            o->prepareToPlay (sampleRate);
        
        updateOverlayBuffers ();
    }

    void ChannelInfo::setStyles (const Array<Overlay::PaintStyle>& styles)
    {
        // not available anymore. all data is painted using lines
        jassertfalse;
//        for (int i = 0; i < styles.size(); i++)
//        {
//            if (auto overlay = getOverlay (i))
//                overlay->setPaintStyle (styles[i]);
//        }
    }

    void ChannelInfo::setStyle (const Overlay::PaintStyle& style, int channelIndex)
    {
        // not available anymore. all data is painted using lines
        jassertfalse;
//        if (auto o = getOverlay (channelIndex))
//            o->setPaintStyle (style);
    }

    void ChannelInfo::setStyleForAll (const PaintStyle& style)
    {
        // not available anymore. all data is painted using lines
        jassertfalse;
//        for (auto& o: overlays)
//            o->setPaintStyle (style);
    }

    Overlay* ChannelInfo::getOverlay (int index) const { return overlays[index]; }

    void ChannelInfo::setArea (const Rectangle<int>& area, int overlayIndex)
    {
        if (auto overlay = getOverlay (overlayIndex))
            overlay->setArea (area.transformedBy (getProcessingTransform()), area);
        else
            jassertfalse; // overlay not found
    }

    Rectangle<int> ChannelInfo::getTotalWaveArea () const
    {
        ScopedLock sl{ lock };
        
        if (auto display = getDisplay ())
            return display->getTotalWaveArea ();
        
        return {};
    }

    void ChannelInfo::setDisplayTimeInSeconds(double lengthInSeconds)
    {
        displayLengthInSeconds = lengthInSeconds;
    }

    double ChannelInfo::getDisplayTimeInSeconds() const
    {
        return displayLengthInSeconds.get();
    }

    void ChannelInfo::clearDisplayTimeInSeconds()
    {
        displayLengthInSeconds = -1.0;
    }

    void ChannelInfo::setColour (Colour c, int overlayIndex)
    {
        if (auto overlay = getOverlay (overlayIndex))
        {
            overlay->setColour (c);
        }
    }

    void ChannelInfo::setColoursForAll (const Colour& c)
    {
        for (auto& o: overlays)
        {
            o->setColour (c);
        }
    }

    void ChannelInfo::setColours (const Array<Colour>& colours)
    {
        for (int i = colours.size(); --i >= 0;)
        {
            setColour (colours.getReference (i), i);
        }
    }

    void ChannelInfo::setAlphaForAllChannels (float alpha)
    {
        for (auto& o: overlays)
        {
            o->setAlpha (alpha);
        }
    }

    void ChannelInfo::setAlpha (float alpha, int channelIndex)
    {
//        jassert (isPositiveAndBelow (channelIndex, overlays.size()));
        if (auto o = overlays[channelIndex])
            o->setAlpha (alpha);
    }

    void ChannelInfo::setAlphas (const Array<float>& alphas)
    {
        for (int i = alphas.size(); --i >= 0;)
            setAlpha (alphas.getReference (i), i);
    }

    void ChannelInfo::setLineStrength (float lineStrength, int channelIndex)
    {
        jassert (isPositiveAndBelow (channelIndex, overlays.size()));
        
        if (auto o = overlays[channelIndex])
            o->setLineStrength (lineStrength);
    }

    void ChannelInfo::setLineStrengths (const Array<float>& lineStrengths)
    {
        for (int i = lineStrengths.size(); --i >= 0;)
            setLineStrength (lineStrengths.getReference (i), i);
    }

    void ChannelInfo::setLineStrength (const float strength)
    {
        for (auto& o: overlays)
            o->setLineStrength (strength);
    }

    void ChannelInfo::setPaintZeroLine (const Array<bool>& paintZeros)
    {
        for (int i = paintZeros.size(); --i >= 0;)
            setPaintZeroLine (paintZeros[i], i);
    }

    void ChannelInfo::setPaintZeroLine (bool paintZero)
    {
        for (auto& o: overlays)
            o->setPaintZeroLine (paintZero);
    }

    void ChannelInfo::setPaintZeroLine (bool paintZero, int channelIndex)
    {
        if (auto o = overlays[channelIndex])
            o->setPaintZeroLine (paintZero);
    }

    void ChannelInfo::setPaintZeroCrossings(const Array<bool> & paintZeroCrossings)
    {
        for (int i = jmin (paintZeroCrossings.size(), overlays.size()); --i >= 0;)
            setPaintZeroCrossings (paintZeroCrossings[i], i);
    }

    void ChannelInfo::setPaintZeroCrossings (bool paintZeroCrossings)
    {
        for (auto& o: overlays)
            o->setPaintZeroCrossings (paintZeroCrossings);
    }

    void ChannelInfo::setPaintZeroCrossings (bool paintZeroCrossings, int channelIndex)
    {
        if (auto o = overlays[channelIndex])
            o->setPaintZeroCrossings (paintZeroCrossings);
    }

    void ChannelInfo::setValueOnNoInputForAll (const float value)
    {
        for (auto& o: overlays)
            o->setValueOnNoInput (value);
    }

    void ChannelInfo::setValueOnNoInput (const float value, int channelIndex)
    {
        if (auto overlay = getOverlay (channelIndex))
            overlay->setValueOnNoInput (value);
    }

    void ChannelInfo::setValueOnNoInput (const Array<float> values)
    {
        for (auto i = values.size(); --i >= 0;)
            setValueOnNoInput (values.getReference (i), i);
    }

    void ChannelInfo::setAbsoluteWaveformMode(bool isAbsolute)
    {
        for (auto o: overlays)
            o->setAbsoluteWaveformMode (isAbsolute);
        
        clear ();
    }

    bool ChannelInfo::getAbsoluteWaveformMode() const
    {
        if (auto o = getOverlay (0))
            return o->getAbsoluteWaveformMode();
        
        return false;
    }

    void ChannelInfo::setRangeForAbsoluteWaveformMode(const NormalisableRange<float> &range)
    {
        for (auto o: overlays)
            o->setRangeForAbsoluteWaveformMode (range);
    }

    NormalisableRange<float> ChannelInfo::getRangeForAbsoluteWaveformMode() const
    {
        if (auto o = getOverlay (0))
            return o->getRangeForAbsoluteWaveformMode();
        
        return NormalisableRange<float>();
    }

    void ChannelInfo::setDisplayMode(Mode mode)
    {
        phasor.setMode (mode == Mode::TriggerMode ? phasor.Mode::EnvelopeMode : phasor.Mode::OscillatingMode);
        displayMode = mode;
    }

    Mode ChannelInfo::getDisplayMode() const
    {
        return displayMode.get();
    }

    void ChannelInfo::setAmplitudeRampLengthInSecondsForAll(float lengthInSeconds)
    {
        for (auto o : overlays)
            o->setAmplitudeRampLengthInSeconds (lengthInSeconds);
    }

    float ChannelInfo::getAmplitudeRampLengthInSeconds() const
    {
        if (auto o = getOverlay (0))
            return o->getAmplitudeRampLengthInSeconds ();

        return -1.f;
    }

    bool ChannelInfo::isPrepard() { return sampleRate.get() > 0.0; }

    void ChannelInfo::setDisplay (Display* d)
    {
        jassert (d);
        jassert (!display); // there exists another instance of your UI??
        
        ScopedLock sl{ processingLock };
        display = d;
        
        display->addComponentListener (this);
        
        updateOverlayBuffers();
        
        if (! display->getBounds ().isEmpty())
            prepareWaveformImage ();
    }

    void ChannelInfo::removeDisplay()
    {
        ScopedLock sl{ processingLock };
        
        if (display)
            display->removeComponentListener (this);
        
        display = nullptr;
        displayWidth = 0;
        
        prepareWaveformImage ();
    }

    void ChannelInfo::componentMovedOrResized (Component& component, bool wasMoved, bool wasResized)
    {
        if (wasResized)
        {
            ScopedLock sl{ processingLock };
            
            updateOverlayBuffers();
            
            prepareWaveformImage();
            
            displayWidth = component.getWidth ();

            hasBeenResized = true;
        }
    }

    void ChannelInfo::updateOverlayBuffers()
    {
        
        ScopedLock sl{ processingLock };
        
        int newSize{ 0 };

        auto minSize = 2 * sampleRate.get();
        // for wrapping around it's more effecient to have buffers of size 2^n
        newSize = 1;
        while (newSize < minSize)
            newSize <<= 1;
        
        positionMask = jmax (0, newSize - 1);
        
        fifo = std::make_unique<AbstractFifo> (newSize);
        
        sampleInfos.resize(newSize);
        sampleInfos.fill({});
        
        for (auto& o : overlays)
        {
            o->setBufferSize(newSize);
        }
    }

    void ChannelInfo::prepareWaveformImage ()
    {
        ScopedLock sl{ getUiLock () };
        
        if (auto display = getDisplay ())
        {
            auto area =  getTotalWaveArea().transformedBy(getProcessingTransform());
            
            if (area.isEmpty())
                return;

#if JUCE_WINDOWS
            waveformImage = Image(Image::PixelFormat::ARGB, area.getWidth(), area.getHeight(), true, juce::SoftwareImageType{});
#else
            waveformImage = Image(Image::PixelFormat::ARGB, area.getWidth(), area.getHeight(), true);
#endif
            
            imageToDisplay = waveformImage.createCopy ();

//            startRealtimeThread({10,20});
        }
        else
        {
            waveformImage = Image ();
            stopThread (200);
        }
        
        clear ();
    }

    void ChannelInfo::clearImage (const Rectangle<int> rect)
    {
        if (rect.isEmpty())
            getWaveformImage ().clear (getTotalWaveArea().transformedBy (getProcessingTransform()));
        else
            getWaveformImage ().clear (rect.transformedBy (getProcessingTransform()));
    }

    void ChannelInfo::clearImage (Graphics& graphics, const Rectangle<int> rect)
    {
        auto& g = graphics.getInternalContext();

        auto area = rect.isEmpty () ? getTotalWaveArea() : rect;
        area = area.transformedBy (getProcessingTransform());

        g.setFill (Colours::transparentBlack);
        g.fillRect (area, true);
    }

    int ChannelInfo::getNumSamplesReady () const
    {
        if (fifo)
            return fifo->getNumReady();
        
        return -1;
    }

    void ChannelInfo::run ()
    {
        /**
         1. ich könnte hier auf dem thread durch die overlays gehen
         2. Die Samples sind hier geschrieben, jetzt hole ich mir je nach deltaTime die richtige anzahl an samples
         3. Ich brauche die position info vom playhead. die muss also je sampleblock gespeichert werden um sie hier verwenden zu können.
         4. Jetzt wird der Phasor geupdated durch position info und settings im display.
         5. durch den phasor weiß ich, wo ich ins bild schreibe
         6. je nach mode wird nun das DISPLAY das bild unterschiedlich darstellen.
         7. der thread läuft nur, wenn es ein Display gibt.
        */
        
        const int interval{ 1 };
        
        Clock clock;
        double time;
        double totalOffset{ 0 };

        while (! threadShouldExit ())
        {
            DBG ("Processing time: " << String(time * 1000.0) << " ms");
            ScopedTimeMeasurement stm{ time };
            
            read (clock);

            totalOffset += clock.getTimeSinceLastTick();

            if (totalOffset < 1.0)
                wait (interval);
            else
                totalOffset -= 1.0;
        }
    }
    
    void ChannelInfo::read (Clock& clock)
    {
        if (sampleRate.get() <= 0.0)
        {
            // call prepareToPlay first
            jassertfalse;
            return;
        }
        
        {
            
            if (clock.tick ())
            {
                
                auto display = getDisplay ();
                if (! display)
                {
                    // this should only be running if a display is available
                    jassertfalse;
                    return;
                }
                
                //                    DBG ("Delta: " + (String)clock.deltaTime);
                
                const int numSamplesWanted = roundToIntAccurate (clock.deltaTime / 1000.0 * sampleRate.get());
                const int numSamplesReady = getNumSamplesReady ();
                
                if (numSamplesReady < numSamplesBehind.get())
                {
                    if (newAudioSinceLastPaint.get())
                    {
                        blockedPainting.exchange(true);
                        return;
                    }
                }

                newAudioSinceLastPaint.set (false);
                
                if (! fifo)
                {
                    // call updateOverlayBuffers first
                    jassertfalse;
                    return;
                }
                
                if (numSamplesReady > fifo->getTotalSize() / 2)
                {
                    const int numSamplesToDrop = numSamplesReady - numSamplesWanted;
                    DBG ("Dropping samples: " << numSamplesToDrop);
                    fifo->read(numSamplesToDrop);
                }
                
                
                int numSamplesToRead = jmin (numSamplesWanted, getNumSamplesReady());
                
                auto& image = getWaveformImage ();
                
                if (image.isValid())
                {
                    // create a new context for the waveform image
                    Graphics g{ image };
                    
                    // read new samples
                    auto readInfo = fifo->read(numSamplesToRead);
                    jassert (readInfo.blockSize1 + readInfo.blockSize2 == numSamplesToRead);
                    
                    // update phasor
                    if (numSamplesToRead > 0)
                        if (auto pos = sampleInfos.getReference (readInfo.startIndex1).positionInfo; pos.hasValue())
                            if (pos->getBpm () > 0.0)
                                lastPosition = sampleInfos.getReference (readInfo.startIndex1).positionInfo;
                        

                    if (! lastPosition.hasValue())
                    {
                        lastPosition = AudioPlayHead::PositionInfo ();
                        updatePositionManually (*lastPosition, true, defaultBpm.get ());
                    }
    
                    if (lastPosition.hasValue())
                        phasor.update (*lastPosition);
                    
                    if (auto length = displayLengthInSeconds.get())
                        phasor.setSpeed (length);
                    else
                        phasor.setSpeed (display->getCurrentTimeSignature());       
                    
                    if (phasor.hasJustBeenReset())
                    {
                        clearImage (g);
                        for (auto& o : overlays)
                            o->clear (g);
                    }
                    
                    auto totalWaveArea = getTotalWaveArea ();

                    auto process = [&] (int numSamples, AbstractFifo::ScopedRead& subInfo){
                        
                        bool hasBeenReset = phasor.hasJustBeenReset () || hasBeenResized.compareAndSetBool(false, true);
                        
                        phasor.next (numSamples);
                        
                        // clearing has to be done before all overlays being painted
                        int startX = ! hasBeenReset ? lastEndX : floor (phasor.getLastValue() * totalWaveArea.getWidth () + totalWaveArea.getX ());
                        int endX = ceil (phasor.getValue () * totalWaveArea.getWidth () + totalWaveArea.getX ());
                        
                        Rectangle<int> clearingArea1;
                        Rectangle<int> clearingArea2;
                        
//                        if (lastStartX != startX && lastEndX != endX)
                        {
                            if (endX > startX)
                            {
                                clearingArea1 = totalWaveArea.withX(startX).withRight (endX);
                            }
                            else if (endX < startX)
                            {
                                clearingArea1 = totalWaveArea.withX(startX).withRight(totalWaveArea.getRight());
                                clearingArea2 = totalWaveArea.withRight(endX);
                            }
    
                            lastStartX = startX;
                            lastEndX = endX;
                        }
                        
                     
                        {
                            ScopedLock sl{ lock };
                            
                            if (! clearingArea1.isEmpty())
                                clearImage(g, clearingArea1);
                            if (! clearingArea2.isEmpty())
                                clearImage (g, clearingArea2);
                            
                            // paint overlays
                            for (auto& o : overlays)
                            {
                                if (hasBeenReset)
                                    o->reset ();
                                
                                o->paint(g, numSamples, subInfo, phasor);
                            }
                        }
                    };
                    
                    AbstractFifo::ScopedRead subInfo;
                    subInfo.startIndex1 = readInfo.startIndex1;
                    subInfo.blockSize1 = readInfo.blockSize1;
                    subInfo.startIndex2 = readInfo.startIndex2;
                    subInfo.blockSize2 = readInfo.blockSize2;
                    
                    
                    // in trigger mode, find the last reset spike
                    if (getDisplayMode() == TriggerMode)
                    {
                        int numSamplesToProcessSinceLastSpike = numSamplesWanted;
                        
                        for (int i = subInfo.blockSize2; --i >= 0;)
                        {
                            auto index = readInfo.startIndex2 + i;
                            
                            auto& info = sampleInfos.getReference (index);
                            if (info.reset)
                            {
                                clear ();
                                
                                subInfo.blockSize1 = 0;
                                subInfo.startIndex2 += i;
                                subInfo.blockSize2 -= i;
                                
                                numSamplesToProcessSinceLastSpike -= i;
                                
                                phasor.reset ();
                                
                                break;
                            }
                        }
                        
                        // if we detected a spike in block2 blockSize1 will be zero
                        for (int i = subInfo.blockSize1; --i >= 0;)
                        {
                            auto index = readInfo.startIndex1 + i;
                            
                            auto& info = sampleInfos.getReference (index);
                            if (info.reset)
                            {
                                clear ();
                                
                                subInfo.startIndex1 = index;
                                subInfo.blockSize1 -= i;
                                
                                numSamplesToProcessSinceLastSpike -= i;
                                
                                phasor.reset ();
                                
                                break;
                            }
                        }
                        
                        process (numSamplesToProcessSinceLastSpike, subInfo);
                    }
                    else
                    {
                        process (numSamplesWanted, subInfo);
                    }
                }
                
                //                    imageOffset = (waveformImage.getWidth () / getImageOversampling()) * (1.0 - phasor.getValue());
                imageOffset = (1.0 - phasor.getValue());
            }
            
        }
    }

    void ChannelInfo::updatePositionManually(AudioPlayHead::PositionInfo &position, bool running, double bpm)
    {
        position.setIsPlaying (running);
        AudioPlayHead::TimeSignature ts;
        ts.numerator = 4;
        ts.denominator = 4;
        position.setTimeSignature (ts);
        position.setBpm (bpm);
    }

    void ChannelInfo::updateOverlayAreas ()
    {
        for (int i = overlays.size(); --i >= 0;)
        {
            auto o = overlays.getUnchecked (i);
            auto originalBounds = o->getOriginalArea ();
            
            if (o->getArea().isEmpty())
                continue;

            jassert (! originalBounds.isEmpty ());
            if (! originalBounds.isEmpty ())
            {
                setArea (originalBounds, i);
            }
        }
    }
}; // end namespace YumAudio
}; // end namespace Oscilloscope
