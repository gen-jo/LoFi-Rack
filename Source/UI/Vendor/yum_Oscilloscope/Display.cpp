#include "Display.h"

namespace YumAudio
{
namespace Oscilloscope
{
    // ========================================================
    // ========================================================

    Display::Display (Processor& waveFormDisplayProcessor)
        : processor (waveFormDisplayProcessor), channelInfo (processor.getChannelInfo())
    {

#if JUCE_DEBUG && OSCILLOSCOPE_DEBUG
        addAndMakeVisible (framerateLabel);
        addAndMakeVisible (debugLabel);

        counter.onCallsPerSecondChanged = [&](double fps){
            framerateLabel.setText (String(fps) + " fps", dontSendNotification);
        };
#endif

#if JUCE_WINDOWS
        fpsLimiter.setMaxFps(25);
#endif
        
    #if OSCILLOSCOPE_DISPLAY_LIMIT
        displayManagement->registerDisplay (this);
    #endif

        setAbsoluteWaveformMode(absWaveformButton.getToggleState());
        absWaveformButton.onClick = [&](){
            setAbsoluteWaveformMode(absWaveformButton.getToggleState());
        };
        
        channelInfo.setDisplay (this);
        
        setOpaque ( true );
        
        {
            int id = 1;
            for (auto t: timeSignatures)
                timeSignatureBox.addItem ((String) t + " note", id++);
    
            timeSignatureBox.setSelectedId (2);
    
            timeSignatureBox.onChange = [&]() {
                getChannelInfo().clear();
                updateTimeData();
            };
        }

        resetButton.onClick = [&]() { reset(); };

        {
            StringArray cpy = ModeNames;
            setModeNames (cpy);

            modeBox.setSelectedItemIndex (FreeMode);

            modeBox.onChange = [&]() {
                
                int mode = modeBox.getSelectedItemIndex();
                if (mode >= 0)
                {
                    setDisplayMode (mode);
                }
                else
                {
                    reset ();
                }
            };
        }

        {
            const auto initLayerCountBox = [&] (ComboBox& box, int selectedId, std::function<void (int)> callback) {
                for (int i = 1; i < 10; i++)
                    box.addItem ((String) i, i);

                box.setSelectedId (selectedId, sendNotification);

                box.onChange = [&box, callback]() { callback (box.getSelectedId()); };
            };

            initLayerCountBox (channelCountBox, processor.getChannelInfo().getNumChannels(), [&] (int value) {
                processor.setNumChannels (value);
            });

            initLayerCountBox (overlayCountBox, processor.getChannelInfo().getNumOverlaysPerChannel(), [&] (int value) {
                processor.setNumOverlaysPerChannel (value);
            });
        }

        shittyHostWarningIcon = Drawable::createFromImageData (shittyHostWarningIconData, 431);
        
        setIndents ((0.025f), (0.04f));
        setDisplayTimeInSeconds (8);
        setImageOversampling (1);
        setColoursForAllChannels (juce::Colours::green);
        // the timer is used as a fallback if vBlankUpdate fails or is stopped
        startTimerHz (24);
        
    }

    Display::~Display()
    {

    #if OSCILLOSCOPE_DISPLAY_LIMIT
        displayManagement->unregisterDisplay (this);
    #endif

        stopTimer ();
        channelInfo.removeDisplay ();
    }

#if OSCILLOSCOPE_DISPLAY_LIMIT


    void Display::numDisplaysChanged(int numDisplays, int indexOfThisInstance)
    {
        displayIndex = indexOfThisInstance;
        
        if (auto parent = getParentComponent())
        {
            const bool shouldBeVisible = indexOfThisInstance < DisplayManagement::MaximumNumberOfDisplays;
            setVisible(shouldBeVisible);
            
            for (auto child : parent->getChildren())
                if (child->getComponentID() == "meters" || dynamic_cast<Slider*> (child))
                    child->setVisible(shouldBeVisible);
            
            //const bool shouldParentBeVisible = indexOfThisInstance < DisplayManagement::MaximumNumberOfDisplays + 2;
            //parent->setVisible(shouldParentBeVisible);
        }
    }

#endif

    void Display::setShowRangeValues (bool showRangeValues, 
                                      const Font& font, 
                                      const Colour& colour, 
                                      const Justification& just,
                                      const float indentX,
                                      const Array<float>& numbers,
                                      const Array<float>& numbersAbs)
    {
        rangeValuesOverlay.reset ();

        if (showRangeValues)
        {
            rangeValuesOverlay = std::make_unique<RangeValuesOverlay> (*this);
            addAndMakeVisible (*rangeValuesOverlay);
            rangeValuesOverlay->setFont (font, colour, just, indentX);
            rangeValuesOverlay->setNumbers (numbers);
            rangeValuesOverlay->setNumbersAbs (numbersAbs);
            resized ();
        }
    }

    
    void Display::setModeNames (const StringArray& modeNames)
    {
        jassert (modeNames.size() == NumModes);
        ModeNames.clear();
        ModeNames.addArray (modeNames);

        const auto currentBoxSelection = modeBox.getSelectedItemIndex();
        modeBox.clear();
        for (int i = 0; i < YumAudio::Oscilloscope::NumModes; i++)
        {
            modeBox.addItem (YumAudio::Oscilloscope::Display::ModeNames[i], i + 1);
        }
        modeBox.setSelectedItemIndex (currentBoxSelection, dontSendNotification);
    }

    StringArray Display::getCurrentModeNames() const { return ModeNames; }

    void Display::vBlankCallback()
    {

#if JUCE_DEBUG && TEST_TIMER_FALLBACK
    if (--numFramesToFallback < 0)
    {
        numFramesToFallback = 0;
        return;
    }
#endif

        lastVBlankUpdate = Time::getMillisecondCounterHiRes ();

        if (!fpsLimiter.tick())
            return;

#if OSCILLOSCOPE_DISPLAY_LIMIT
        if (displayIndex.get () >= DisplayManagement::MaximumNumberOfDisplays)
            return;
#endif

        getChannelInfo().read (clock);
        repaint ();
    }

    void Display::timerCallback ()
    {
//        auto currentTime = Time::getMillisecondCounterHiRes ();
//        
//        if (currentTime - lastVBlankUpdate.get() > 250.0)
//        {
//#if JUCE_DEBUG && TEST_TIMER_FALLBACK
//            DBG("Painting from timer");
//#endif
//            getChannelInfo ().read (clock);
//            repaint ();
//        }
    }


    bool Display::renderToImage (Image& img)
    {
        if (img.getWidth () > 32 && img.getHeight () > 32) //32 because nothing good will happen below i guess
        {                
            if (!fpsLimiter.tick())
                return false;
            
            img.clear (img.getBounds ());

            Graphics g {img};
            getChannelInfo ().read (clock);

            paint (g); 

            return true;
            
        }
        return false;
    }

    void Display::setAspectRatio()
    {
        float ratio = 0.f;
        if (bg)
        {
            ratio = bg->getWidth() / (float) bg->getHeight();
        }
        else
        {
            auto img = getBackground();
            if (img.getWidth() > 2)
            {
                ratio = img.getWidth() / (float) img.getHeight();
            }
            else if (shineImage.getWidth () > 2)
            {
                ratio = shineImage.getWidth() / (float) shineImage.getHeight();
            }
        }

        if (ratio == 0.f)
            ratio = 1.7f;
            
        constrainer.setFixedAspectRatio (ratio);
        resized ();
    }

    void Display::init (std::unique_ptr<Drawable> bg_, std::unique_ptr<Drawable> shine_)
    {
        bg.reset (bg_.release());
        shine.reset (shine_.release());
        setAspectRatio();
    }

    void Display::init (const char* bgImg_, const int bgImgSize_, const char* shineImg_, const int shineImgSize_)
    {
        bgImg = bgImg_;
        bgImgSize = bgImgSize_;
        shineImg = shineImg_;
        shineImgSize = shineImgSize_;

        setAspectRatio();
    }

    void Display::init (const Image& bg_, const Image& shine_)
    {
        bgImage = bg_;
        shineImage = shine_;
        setAspectRatio();
    }

    void Display::setBgImage (const Image& img)
    {
        bgImage = img;
        setAspectRatio();
    }

    void Display::setFallbackSvgBackground (std::unique_ptr<Drawable> bg)
    {
        fallbackSvgBackground = std::move (bg);
        setAspectRatio();
    }

    void Display::setShineImage (const Image& img)
    {
        shineImage = img;
        setAspectRatio();
    }

    void Display::setMask (std::unique_ptr<Drawable> newMask, bool nonZeroWinding)
    {
        mask = std::move (newMask);
        
        if (mask)
        {
            maskPath = mask->getOutlineAsPath();
            this->nonZeroWinding = nonZeroWinding;
        }
        else
            maskPath.clear ();
    }

    void Display::setSplitLineStereoMode (bool split)
    {
        splitLineStereo.set (split);
        resized();
    }

    void Display::setXTranslation (float transX)
    {
        xTrans = transX;
        resized();
    }
    
    void Display::setYTranslation (float transY)
    {
        yTrans = transY;
        resized();
    }

    void Display::setLineStrengthForAllChannels (const float strength)
    {
        getChannelInfo().setLineStrength (strength);
    }

    void Display::setIndents (float x, float y)
    {
        setIndents ({y, x, y, x});
    }

    void Display::setIndents (BorderSize<float> newBorders)
    {
        borders = newBorders;
        resized();
    }

    void Display::setArea (const Rectangle<int>& area, int overlayIndex) { getChannelInfo().setArea (area, overlayIndex); }

    void Display::setDisplayTimeInSeconds (double seconds)
    {
        getChannelInfo().setDisplayTimeInSeconds (seconds);
    }

    double Display::getDisplayTimeInSeconds() 
    {
        return getChannelInfo().getDisplayTimeInSeconds();
    }

    void Display::clearDisplayTimeInSeconds()
    {
        getChannelInfo().clearDisplayTimeInSeconds();
    }

    void Display::reset() { getChannelInfo().clear(); }

    void Display::setDisplayMode (Mode mode)
    {
        if (mode != getDisplayMode())
        {
            reset();
            
            getChannelInfo().setDisplayMode (mode);
            modeBox.setSelectedItemIndex (mode, dontSendNotification);
//            getChannelInfo().updateOverlayBuffers();
        }
    }

    void Display::setDisplayMode (int mode)
    {
        if (mode >= 0 && mode < NumModes)
            setDisplayMode ((Mode) mode);
    }

    void Display::setResolution (float resolution) { outputResolution.set (jlimit (0.0f, 1.0f, resolution)); }

    Mode Display::getDisplayMode() { return getChannelInfo ().getDisplayMode (); }

    Point<float> Display::transformPoint (const Point<float> p, const Rectangle<float>& area, float widthOverSize)
    {
        Point<float> point{ area.getX() + p.x * widthOverSize, area.getY() + ((2.0f - (p.y + 1.0f)) * area.getHeight() * 0.5f) };
        return point;
    }

    
    ChannelInfo& Display::getChannelInfo() const { return processor.getChannelInfo(); }

    int Display::getTotalNumLayers() { return processor.getTotalNumLayers(); }

    const Image Display::getBackground()
    {
        //    jassert (bgImg);
        if (bgImg == nullptr || !firstResizeDone || bgImgSize < 2)
        {
            if (bgImage.getWidth() > 2)
                return bgImage;
            return {};
        }
        return ImageCache::getFromMemory (bgImg, bgImgSize);
    }

    const Image Display::getShine()
    {
        //    jassert (shineImg);
        if (shineImg == nullptr || !firstResizeDone || shineImgSize < 2)
        {
            if (shineImage.getWidth() > 2)
                return shineImage;
            else
                return {};
        }
        return ImageCache::getFromMemory (shineImg, shineImgSize);
    }

    void Display::setChannelAlpha (int ch, float alpha)
    {
        jassert (ch == 0 || ch == 1);
        channelAlpha[ch].set (alpha);
    }

    void Display::updateTimeData()
    {
        int selIndex = timeSignatureBox.getSelectedItemIndex();
        timeSignatureIndex.set (selIndex);
    }

    void Display::checkBpm()
    {
        if (lastBpm != processor.currentBpm.get())
            bpmChanged();

        lastBpm = processor.currentBpm.get();
    }

   


    void Display::paint (Graphics& g)
    {
        // this will update once the fpsLimiter if necessary
        bool shittyHost = false; //this is legacy, for back when we didn't have Direct2D powering things

        counter.inc();

        if (shittyHost)
            g.fillAll (Colours::black);

        auto area = bgArea.toFloat ();
        
        if (! shittyHost)
        {
            if (parentImage.getWidth() > 2)
                g.drawImage (parentImage, area, RectanglePlacement::stretchToFit);

            if (bg)
                bg->drawWithin (g, area, RectanglePlacement::centred, 1.0f);
            else if (bgImage.getWidth() > 2)
                g.drawImage (bgImage, area, RectanglePlacement::centred);
            else
            {
                bgImage = getBackground();
                shineImage = getShine();
                g.drawRect (area);
            }
        }
        else
        {
            // DRAW SHITTY FALLBACK BACKGROUND
            if (fallbackSvgBackground)
            {
                fallbackSvgBackground->drawWithin (g, area, RectanglePlacement::stretchToFit, 1.0f);
            }

            //THIS IS A SHITTY HOST WARNING
            if (shittyHostWarningIcon!= nullptr && shittyHostWarningIconArea.getWidth() > 2)
            {
               shittyHostWarningIcon->drawWithin (g, shittyHostWarningIconArea, RectanglePlacement::centred, 1.0f);
            }

            g.setColour (shittyHostWarningColour);
            g.setFont (shittyHostWarningTextArea.getHeight ());
            g.drawText (shittyHostWarning, shittyHostWarningTextArea, Justification::centredLeft);
        }
        
        {

            Graphics::ScopedSaveState sss{ g };

            if (! maskPath.isEmpty())
                YumAudio::ReduceClipRegion(g, area.expanded (1.f), maskPath, nonZeroWinding, 0.0f);

            auto multipliedBorders = borders.multipliedBy(bgArea.getWidth());
            auto imgArea = multipliedBorders.subtractedFrom(bgArea.toFloat ());
            imgArea.translate(xTrans * bgArea.getWidth (),
                              yTrans * bgArea.getHeight ());
            
            {
                // ScopedLock sl{ getChannelInfo().getUiLock() };

                const auto& waveform = getChannelInfo().getWaveformImage ();

                const auto nOffset = getChannelInfo().getWaveformImageOffset();
                const auto waveformAreaOffset = nOffset * imgArea.getWidth ();

                if (getDisplayMode() != FreeMode)
                {
                    g.drawImage (waveform, imgArea);
                }
                else
                {                    
                    Path p;
                    p.addRectangle(imgArea);
                    g.reduceClipRegion (p);
                    
                    g.drawImage (waveform, imgArea.translated (-imgArea.getWidth () + waveformAreaOffset, 0)); // left part
                    g.drawImage (waveform, imgArea.translated (waveformAreaOffset, 0)); // right part
                }
            }
            
        }

        // drawing this in paintOverChildren might make the Graphics::ScopedSavedState in 385 redundant !!!! need to check how long clip region is reduced though.
        if (! shittyHost)
        {
            if (shine)
                shine->drawWithin (g, area, RectanglePlacement::centred, 1.0f);
            else if (shineImage.getWidth() > 2)
                g.drawImage (shineImage, area, RectanglePlacement::centred);
        }        
    }

    void Display::setAbsoluteWaveformMode(bool enableAbsoluteWaveform)
    {
        getChannelInfo().setAbsoluteWaveformMode(enableAbsoluteWaveform);
        
        if (rangeValuesOverlay != nullptr)
            rangeValuesOverlay->updateValues ();
    }

    bool Display::getAbsoluteWaveformMode()
    {
        return getChannelInfo().getAbsoluteWaveformMode();
    }

    void Display::setRangeForAbsoluteWaveformMode(NormalisableRange<float> range)
    {
        getChannelInfo().setRangeForAbsoluteWaveformMode(range);
    }

    NormalisableRange<float> Display::getRangeForAbsoluteWaveformMode()
    {
        return getChannelInfo().getRangeForAbsoluteWaveformMode();
    }

    #if UseWebUI
    WebSocketServer::ServerFunctionProvider Display::getDisplayFunctions () 
    {
        return { 
            WebSocketServer::ServerFunction 
            { 
                "setImageAsset", 
                [&, that = WeakReference<Display> (this)](const Array<var>& args)
                {
                    if (that == nullptr) return;

                    const auto isBg = args[0];
                    const auto format = args[1].toString ().toLowerCase ();
                    const auto size = args[2];
                    const auto rawImageData = args[3];

                    if (format == "png")
                    {
                        if (auto mb = rawImageData.getBinaryData ())
                        {
                            MemoryInputStream stream (*mb, false);
                            PNGImageFormat png;
                            const auto img = png.decodeImage (stream);
                            //not checking validity so we can also clear the image from the frontend
                            if (isBg)
                                setBgImage (img);
                            else
                                setShineImage (img);  
                        }
                        else jassertfalse;
                    }
                    else
                    {
                        DBG("Unsupported image format: " + args[1].toString ());
                            jassertfalse;
                    }
                }
            }
        };
    }
    #endif

    void Display::resized()
    {
        constrainer.checkComponentBounds (this);

        bgArea = getLocalBounds();
        
        if (rangeValuesOverlay != nullptr)
            rangeValuesOverlay->setBounds (bgArea);

        waveArea = bgArea;

       shittyHostWarningTextArea = bgArea.toFloat().reduced (5);
       shittyHostWarningTextArea = shittyHostWarningTextArea.removeFromTop (13);
       shittyHostWarningTextArea = shittyHostWarningTextArea.removeFromRight (Font (13).getStringWidthFloat (shittyHostWarning));
       shittyHostWarningIconArea = shittyHostWarningTextArea.translated (-15, 0).withWidth (13);

        for (int i = 0; i < getTotalNumLayers(); i++)
        {
            if (!splitLineStereo.get())
            {
                processor.getChannelInfo().setArea (waveArea, i);
            }
            else
            {
                auto chArea{ waveArea };

                int chanIndex = getChannelInfo().getChannelForOverlay (i);

                /** sorry – only stereo is supported for now */
                jassert (chanIndex < 2);

                if (chanIndex == 0)
                {
                    chArea.removeFromBottom (waveArea.getHeight() * 0.53f);
                }
                else
                {
                    chArea.removeFromTop (waveArea.getHeight() * 0.53f);
                }

                processor.getChannelInfo().setArea (chArea, i);
            }
        }

#if JUCE_DEBUG && OSCILLOSCOPE_DEBUG
        framerateLabel.setBounds (waveArea.withWidth (100).withHeight (30).translated (10,10));
        debugLabel.setBounds (waveArea.withLeft (10).withRight (waveArea.getRight () - 10).withHeight (30).translated (0,50));
#endif
        
        for (auto parent = getParentComponent(); parent != nullptr; parent = parent->getParentComponent())
        {
            auto nextParent = parent->getParentComponent();

            if (parent->isOpaque() || nextParent == nullptr)
            {
                const auto previousVisibility = isVisible();
                setVisible(false);
                
                const auto bounds = parent->getLocalArea(this, getLocalBounds());
                parentImage = parent->createComponentSnapshot(bounds);
                
                setVisible(previousVisibility);

                break;
            }
        }
        
        if (!firstResizeDone)
            firstResizeDone = true;
    }


} // end namespace Oscilloscope
} // end namespace YumAudio
