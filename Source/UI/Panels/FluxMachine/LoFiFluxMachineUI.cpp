#include "LoFiFluxMachineUI.h"

using namespace LoFiFluxMachineUI;


//==========================================================================
//==========================================================================
ComboBoxRadioGroup::ComboBoxRadioGroup (ComboBox& box, const RadioGroupImagePosition& groupImagePos, Array<Drawable*> groupImages_)
:
box (box),
radioPos (groupImagePos)
{
    box.addListener (this);
    
    jassert (groupImages_.size () == box.getNumItems());
    
    for (auto& g : groupImages_)
        groupImages.add (g);
    
}

void ComboBoxRadioGroup::setFont (Font f)
{
    font = f;
    repaint ();
}

void ComboBoxRadioGroup::setNormalFontHeight(float normalHeight)
{
    normalFontHeight = normalHeight;
    repaint ();
}

void ComboBoxRadioGroup::setTextColour(const Colour &c)
{
    textColour = c;
    repaint ();
}

void ComboBoxRadioGroup::setNormalTextPadding(float normalTextPadding_)
{
    normalTextPadding = normalTextPadding_;
    repaint ();
}

void ComboBoxRadioGroup::setNormalButtonPadding(float normalButtonPadding_)
{
    normalButtonPadding = normalButtonPadding_;
    repaint ();
}

void ComboBoxRadioGroup::comboBoxChanged (ComboBox *c)
{
    jassert (c == &box);
    
    repaint ();
}

void ComboBoxRadioGroup::setClickAnywhereCirclesOptions (bool state)
{
    clickAnywhereCircles = state;
}

void ComboBoxRadioGroup::mouseUp(const MouseEvent &e)
{
    if (clickAnywhereCircles)
    {
        auto current = box.getSelectedItemIndex();
        jassert (current >= 0);
        current = (current + 1) % box.getNumItems();
        box.setSelectedItemIndex (current);
    }
    else
    {
        for (auto& area : radioAreas)
        {
            if (area.contains (e.getPosition()))
            {
                auto index = radioAreas.indexOf (area);
                jassert (index >= 0);
                if (index >= 0)
                {
                    box.setSelectedItemIndex(index);
                    repaint ();
                }
                break;
            }
        }
    }

}

void ComboBoxRadioGroup::paint (Graphics& g)
{
    auto area = getLocalBounds ();

    for (int i = 0; i < box.getNumItems(); i++)
    {
        auto textArea = radioAreas[i].translated (0, radioAreas[i].getHeight() * normalButtonPadding * i);
        textArea.removeFromBottom(textArea.getHeight() * (normalButtonPadding));
        
        if (radioPos == Left)
        {
            textArea.removeFromLeft (groupImageArea.getWidth() + (getWidth() * normalTextPadding)).toFloat();
        }
        else if (radioPos == Right)
        {
            textArea.removeFromRight (groupImageArea.getWidth() + (getWidth() * normalTextPadding)).toFloat();
        }
        
        g.setColour (textColour);
        g.setFont  (font.withHeight(textArea.getHeight() * normalFontHeight));
        g.drawText (box.getItemText(i), textArea, radioPos == Left ? Justification::left : Justification::right);
    }
    
    auto selIndex = box.getSelectedItemIndex();
    if (selIndex >= 0)
    {
        auto groupImage = groupImages[selIndex];
        jassert (groupImage);
        
        if (groupImage)
            groupImage->drawWithin(g, groupImageArea, RectanglePlacement::centred, 1.0f);
    }
}

void ComboBoxRadioGroup::resized ()
{
    auto area = getLocalBounds();
    
    radioAreas.clear ();

    auto firstImage = groupImages[0];
    jassert (firstImage);
    if (firstImage)
    {
        auto numElements = groupImages.size ();
        auto elementHeight = getHeight () / (float)numElements;
        for (auto& img : groupImages)
            radioAreas.add (area.removeFromTop (elementHeight));
        
        area = getLocalBounds ();
        
        auto ratio = firstImage->getWidth() / (float)firstImage->getHeight();
        auto imgWidth = getHeight() * ratio;
        if (radioPos == Left)
            groupImageArea = area.removeFromLeft (imgWidth).toFloat();
        else if (radioPos == Right)
            groupImageArea = area.removeFromRight(imgWidth).toFloat();
        else jassertfalse; ///wut doing
    }
}

//==========================================================================
//==========================================================================
ComboBoxButtonList::ButtonLAF::ButtonLAF (Initializer& init)
: DrawableButtonLAF (std::unique_ptr<Drawable> (init.offDisabled.release()),
                     std::unique_ptr<Drawable> (init.offNormal.release()),
                     std::unique_ptr<Drawable> (init.offHover.release()),
                     std::unique_ptr<Drawable> (init.offClick.release()),
                     std::unique_ptr<Drawable> (init.onDisabled.release()),
                     std::unique_ptr<Drawable> (init.onNormal.release()),
                     std::unique_ptr<Drawable> (init.onHover.release ()),
                     std::unique_ptr<Drawable> (init.onClick.release ()))
{

}

void ComboBoxButtonList::ButtonLAF::setButtonFont (Font f)
{
    buttonFont = f;
}

void ComboBoxButtonList::ButtonLAF::setTextTranslation (const TextPosTranslation& trans)
{
    textTranslation = trans;
}

void ComboBoxButtonList::ButtonLAF::setTextColours (Colour offColour, Colour onColour)
{
    textColour[0] = offColour;
    textColour[1] = onColour;
}

void ComboBoxButtonList::ButtonLAF::drawAdditionalStuff(Graphics &g, ToggleButton &b, bool over, bool down, Rectangle<float> area)
{
    g.setFont ( buttonFont.withHeight (area.getHeight() * textTranslation.normalHeight) );
    const auto state { b.getToggleState() };
    const auto alpha { b.isEnabled() ? 1.0f : 0.5f };
    g.setColour (textColour[state].withAlpha (alpha));

    const auto xTranslation { area.getWidth() * textTranslation.x [state] [down ? 0 : over ? 1 : 2] };
    const auto yTranslation { area.getWidth() * textTranslation.y [state] [down ? 0 : over ? 1 : 2] };

    g.drawText (b.getName(), area.translated (xTranslation, yTranslation), Justification::centred);
}

//==========================================================================
ComboBoxButtonList::ComboBoxButtonList (ComboBox& box, ButtonLAF::Initializer init)
:
linkedComboBox (box),
buttonLAF   (init)
{
    buttonLAF.setDisabledAlpha (0.7f);

    box.addListener (this);
    for (int o = 0; o < box.getNumItems(); o++)
    {
        auto b = buttons.add (new YumAudio::ThreadSafeButton (box.getItemText(o)));
        addAndMakeVisible (b);
        b->setLookAndFeel (&buttonLAF);
        b->onClick = [&,o]()
        {
            selectButton (o, sendNotification);
        };
    }

    comboBoxChanged (&box);
}

ComboBoxButtonList::~ComboBoxButtonList ()
{
    for (auto& b : buttons)
    {
        b->setLookAndFeel (nullptr);
    }
}

void ComboBoxButtonList::setEnabled (bool state)
{
    Component::setEnabled(state);
    for (auto& b : buttons)
        b->setEnabled(state);
}

void ComboBoxButtonList::comboBoxChanged(ComboBox *c)
{
    auto selIdx = c->getSelectedItemIndex();
    if (selIdx >= 0)
    {
        selectButton (selIdx, dontSendNotification);
    }
}

void ComboBoxButtonList::selectButton (const int index, NotificationType notification)
{
    for (int b = 0; b < buttons.size(); b++)
    {
        buttons[b]->setToggleState (b == index, dontSendNotification);
    }

    if (notification == sendNotification)
    {
        linkedComboBox.setSelectedItemIndex (index);
    }
}

void ComboBoxButtonList::setButtonFont (Font f)
{
    buttonLAF.setButtonFont (f);
}

void ComboBoxButtonList::setTextTranslation (const ComboBoxButtonList::ButtonLAF::TextPosTranslation& trans)
{
    buttonLAF.setTextTranslation (trans);
}

void ComboBoxButtonList::setTextColours (Colour offColour, Colour onColour)
{
    buttonLAF.setTextColours (offColour, onColour);
}


void ComboBoxButtonList::paint (Graphics& g)
{
//    g.setColour(Colours::yellow.withAlpha (isEnabled() ? 1.f : 0.5f));
//    g.drawRect(getLocalBounds());
}

void ComboBoxButtonList::resized ()
{
    const auto area { getLocalBounds() };
    const auto buttonWidth { getWidth() };
    const auto buttonHeight { buttonWidth * buttonLAF.getRatioHoW() };

    FlexBox flex
    {
        FlexBox::Direction::column,
        FlexBox::Wrap::noWrap,
        FlexBox::AlignContent::spaceAround,
        FlexBox::AlignItems::center,
        FlexBox::JustifyContent::spaceAround
    };

    for (auto& b : buttons)
        flex.items.add (FlexItem (*b).withHeight(buttonHeight).withWidth(buttonWidth));

    flex.performLayout(area);
}
////==========================================================================
////==========================================================================
WarbleFlutterNames::WarbleFlutterNames (YumAudio::ThreadSafeSlider& knob, bool isFlutter)
:
knob (knob)
{
    if (!isFlutter)
    {
        layers[0] = Drawable::createFromImageData (BinaryData::Warble_Sign_Off_svg, BinaryData::Warble_Sign_Off_svgSize);
        layers[1] = Drawable::createFromImageData (BinaryData::Warble_Sign_On_svg, BinaryData::Warble_Sign_On_svgSize);
    }
    else
    {
#if ! FLUXLIGHT
        layers[0] = Drawable::createFromImageData (BinaryData::Flutter_Sign_Off_svg, BinaryData::Flutter_Sign_Off_svgSize);
        layers[1] = Drawable::createFromImageData (BinaryData::Flutter_Sign_On_svg,  BinaryData::Flutter_Sign_On_svgSize);
#endif
    }
    
    knob.onValueChange = [&]()
    {
        repaint ();
    };
    
    knob.onMouseEnterExit.add ([&](bool inside)
    {
        mouseIsOver.set (inside);
        repaint ();
    });
}

void WarbleFlutterNames::paint (Graphics& g)
{
    const auto area = getLocalBounds ().toFloat();
    const float fade = jlimit(0., 1., jmap (knob.getValue(), knob.getRange().getStart(), knob.getRange().getEnd(), 0., 1.) + (mouseIsOver.get() ? 0.14f : 0.f));
    layers[0]->drawWithin (g, area, RectanglePlacement::stretchToFit, 1.0f);
    layers[1]->drawWithin (g, area, RectanglePlacement::stretchToFit, fade);
    
}

//==============================================================================
//==============================================================================
FlutterKnobLAF::FlutterKnobLAF ()
:
RoundedRotaryArcLAF (Drawable::createFromImageData(BinaryData::Flutter_BG_svg, BinaryData::Flutter_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Flutter_Mask_svg, BinaryData::Flutter_Mask_svgSize),
                     nullptr, 0, Colour(0xFF2F2F2F), Colour(0xFF1A1A1A), Colour(0xFF1A1A1A).darker(), true, false)
{
    knob = Drawable::createFromImageData (BinaryData::Flutter_Knob_svg, BinaryData::Flutter_Knob_svgSize);
}


void FlutterKnobLAF::drawAdditionalStuff (Graphics &g, Slider &s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    AffineTransform trans;
    trans = trans.rotated (rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional), area.getCentreX(), area.getCentreY());
    
    {
        Graphics::ScopedSaveState save (g);
        g.addTransform(trans);
        if (knob) knob->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
    }
    
    drawStepLines (g,
                   {0, 12.5f, 25, 37.5f, 50, 62.5f, 75, 87.5f, 100},
                   (0.75),
                   (0.62),
                   s, over, down, area, sliderPosProportional, rotaryStartAngle, rotaryEndAngle,
                   area.getHeight() * (0.019f),
                   bgColour, fillColour);
}

//==============================================================================
//==============================================================================
TimeKnobLAF::TimeKnobLAF ()
:
RoundedRotaryArcLAF (Drawable::createFromImageData(BinaryData::TimeSync_BG_svg, BinaryData::TimeSync_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::TimeSync_Mask_svg, BinaryData::TimeSync_Mask_svgSize),
                     nullptr, 0, Colour(0xFF2F2F2F), Colour(0xFF1A1A1A), Colour(0xFF1A1A1A).darker(), true, false)
{
    knob  = Drawable::createFromImageData (BinaryData::TimeSync_Knob_svg,  BinaryData::TimeSync_Knob_svgSize);
    shine = Drawable::createFromImageData (BinaryData::TimeSync_Shine_svg, BinaryData::TimeSync_Shine_svgSize);
}

void TimeKnobLAF::drawAdditionalStuff (Graphics &g, Slider &s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    AffineTransform trans;
    trans = trans.rotated(rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional), area.getCentreX(), area.getCentreY());
    
    {
        Graphics::ScopedSaveState save (g);
        g.addTransform(trans);
        if (knob) knob->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
    }

    if (shine) shine->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
    
    Array<float> steps;
    const auto min = s.getRange().getStart();
    const auto max = s.getRange().getEnd();
    int stepSize = 1;
    if (s.getName().containsIgnoreCase("time"))
        stepSize = s.getRange().getLength() > 2000 ? 250 : 50;
    
    for (int i = min; i <= max; i += stepSize)
        steps.add (i);

    drawStepLines (g,
                   steps,
                   (0.98f),
                   (0.85f),
                   s, over, down, area, sliderPosProportional, rotaryStartAngle, rotaryEndAngle,
                   area.getHeight() * (0.019f),
                   bgColour, fillColour);
}


//==============================================================================
//==============================================================================
#if ! FLUXLIGHT
ToneControlKnobLAF::ToneControlKnobLAF (bool fillFromCenter)
:
RoundedRotaryArcLAF (Drawable::createFromImageData(BinaryData::Saturate_BG_svg, BinaryData::Saturate_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Saturate_Mask_svg, BinaryData::Saturate_Mask_svgSize),
                     nullptr, 0, Colour(0xFF2F2F2F), Colour(0xFF1A1A1A), Colour(0xFF1A1A1A).darker(), !fillFromCenter, fillFromCenter)
{
    knob = Drawable::createFromImageData (BinaryData::Saturate_Knob_svg, BinaryData::Saturate_Knob_svgSize);
    shine = Drawable::createFromImageData (BinaryData::Saturate_Shine_svg, BinaryData::Saturate_Shine_svgSize);
}

void ToneControlKnobLAF::drawAdditionalStuff(Graphics &g, Slider &s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    AffineTransform trans;
    trans = trans.rotated(rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional), area.getCentreX(), area.getCentreY());
    {
        Graphics::ScopedSaveState save (g);
        g.addTransform(trans);
        if (knob) knob->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
    }
    if (shine) shine->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
}

//==============================================================================
//==============================================================================
ToneControlSection::Cover::Cover ()
{
    c = Drawable::createFromImageData (BinaryData::ToneControl_Cover_svg,
                                           BinaryData::ToneControl_Cover_svgSize);
}

void ToneControlSection::Cover::paint (Graphics& g)
{
    if (c)
        c->drawWithin(g,
                          getLocalBounds().toFloat().translated( UI::refW * (1 / UI::refW),
                                                                 UI::refH * (1 / UI::refH))
                                                    .withWidth (getWidth() - (UI::refW * (1 / UI::refW))),
                          RectanglePlacement::stretchToFit, 1.0f);
}
//==============================================================================
ToneControlSection::ToneControlSection (OwnedArray<YumAudio::ThreadSafeSlider>& sliders,
                                        OwnedArray<YumAudio::ThreadSafeButton>& buttons,
                                        OwnedArray<YumAudio::SliderLabel>& sliderLabels)
:
sliders (sliders),
buttons (buttons),
sliderLabels (sliderLabels),
toneControlButtonLAF (
                      nullptr,
                      Drawable::createFromImageData (BinaryData::Power_Off_Normal_svg, BinaryData::Power_Off_Normal_svgSize),
                      Drawable::createFromImageData (BinaryData::Power_Off_Hover_svg,  BinaryData::Power_Off_Hover_svgSize),
                      Drawable::createFromImageData (BinaryData::Power_Off_Click_svg,  BinaryData::Power_Off_Click_svgSize),
                      nullptr,
                      Drawable::createFromImageData (BinaryData::Power_On_Normal_svg, BinaryData::Power_On_Normal_svgSize),
                      Drawable::createFromImageData (BinaryData::Power_On_Hover_svg,  BinaryData::Power_On_Hover_svgSize),
                      Drawable::createFromImageData (BinaryData::Power_On_Click_svg,  BinaryData::Power_On_Click_svgSize)
                      )
{

    
    auto saturationKnob = sliders[Saturate];
    auto noiseKnob = sliders[Noise];
    auto widthKnob = sliders[Width];
    auto volKnob = sliders[Volume];
    
    auto setupSlider = [&](YumAudio::ThreadSafeSlider* s, LookAndFeel_V4* laf)
    {
        addAndMakeVisible  (s);
        s->setLookAndFeel  (laf);
        s->setSliderStyle  (Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle (Slider::NoTextBox, true, 0, 0);
    };
    setupSlider (saturationKnob, &knobLAF);
    setupSlider (noiseKnob, &knobLAF);
    setupSlider (widthKnob, &knobLAF);
    setupSlider (volKnob, &volKnobLAF);
    setupSlider (sliders [Dark], &hiCutLAF);
    setupSlider (sliders [Bright],  &loCutLAF);

    auto setupSliderLabel = [&](YumAudio::SliderLabel* label,
                                const std::pair<YumAudio::SliderLabel::State, Image>* images)
    {
        addAndMakeVisible (label);
        label->setBgImages (images);
        label->setFont (YumFonts::VCR_OSD::Mono());
        label->setNormalEditorTranslation((0.03f), (-0.15f));
        label->setTextColours (Colour(0xFFE6E6E6), Colour(0xFFE6E6E6).brighter());
        label->setTextHeightNormal(0.6f);
    };
    std::pair<YumAudio::SliderLabel::State, Image> smallLabelImages [YumAudio::SliderLabel::State::NumStates]
    {
        {
            YumAudio::SliderLabel::State::Disabled,
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        },                                                 
        {                                                  
            YumAudio::SliderLabel::State::Normal,          
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        },                                                
        {                                                 
            YumAudio::SliderLabel::State::Hover,          
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        },                                                
        {                                                 
            YumAudio::SliderLabel::State::Click,          
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        }
    };
    std::pair<YumAudio::SliderLabel::State, Image> dbLabelImages [YumAudio::SliderLabel::State::NumStates]
    {
        {
            YumAudio::SliderLabel::State::Disabled,
            ImageCache::getFromMemory (BinaryData::Numberbox_dB_png,
                                       BinaryData::Numberbox_dB_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Normal,
            ImageCache::getFromMemory (BinaryData::Numberbox_dB_png,
                                       BinaryData::Numberbox_dB_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Hover,
            ImageCache::getFromMemory (BinaryData::Numberbox_dB_png,
                                       BinaryData::Numberbox_dB_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Click,
            ImageCache::getFromMemory (BinaryData::Numberbox_dB_png,
                                       BinaryData::Numberbox_dB_pngSize)
        }
    };
    std::pair<YumAudio::SliderLabel::State, Image> hiLoCutLabelImages [YumAudio::SliderLabel::State::NumStates]
    {
        {
            YumAudio::SliderLabel::State::Disabled,
            ImageCache::getFromMemory (BinaryData::NumberBox_LoHiCut_png,
                                       BinaryData::NumberBox_LoHiCut_pngSize)
        },                                        
        {                                         
            YumAudio::SliderLabel::State::Normal, 
            ImageCache::getFromMemory (BinaryData::NumberBox_LoHiCut_png,
                                       BinaryData::NumberBox_LoHiCut_pngSize)
        },                                        
        {                                         
            YumAudio::SliderLabel::State::Hover,  
            ImageCache::getFromMemory (BinaryData::NumberBox_LoHiCut_png,
                                       BinaryData::NumberBox_LoHiCut_pngSize)
        },                                        
        {                                         
            YumAudio::SliderLabel::State::Click,  
            ImageCache::getFromMemory (BinaryData::NumberBox_LoHiCut_png,
                                       BinaryData::NumberBox_LoHiCut_pngSize)
        }
    };
    
    setupSliderLabel (sliderLabels [Dark],  hiLoCutLabelImages);
    setupSliderLabel (sliderLabels [Bright],   hiLoCutLabelImages);
    setupSliderLabel (sliderLabels [Saturate], smallLabelImages);
    setupSliderLabel (sliderLabels [Noise],    smallLabelImages);
    setupSliderLabel (sliderLabels [Width],    smallLabelImages);
    setupSliderLabel (sliderLabels [Volume],   dbLabelImages);
    
    addAndMakeVisible (cover);
    cover.setAlwaysOnTop (true);
    
    auto toneControlButton = buttons[ToneControl];
    toneControlButton->setAlwaysOnTop (true);
    addAndMakeVisible (toneControlButton);
    toneControlButton->setLookAndFeel (&toneControlButtonLAF);
    toneControlButton->onClick = [&, toneControlButton]()
    {
        setCoverOpen (toneControlButton->getToggleState());
    };
    setCoverOpen (toneControlButton->getToggleState());
    

    addAndMakeVisible (uiNamesDark);
    uiNamesDark.addComponent (sliders[Saturate],           "Saturate",   true,  { sliderLabels[Saturate] });
    uiNamesDark.addComponent (sliders[Noise],                "Noise",   true,  { sliderLabels[Noise] });
    uiNamesDark.addComponent (sliders[Width],                "Width",   true,  { sliderLabels[Width] });
    uiNamesDark.addComponent (sliders[Volume],                "Volume",   true,  { sliderLabels[Volume] });
    uiNamesDark.addComponent (sliders[Dark],                "Dark",   true,  { sliderLabels[Dark] });
    uiNamesDark.addComponent (sliders[Bright],                "Bright",   true,  { sliderLabels[Bright] });
    uiNamesDark.setTextColours (Colour (0xFF474747),
                            Colour (0xFF1F1F1F),
                            Colour (0xFF474747).withAlpha(0.15f));

    addAndMakeVisible (uiUnitsDark);
    uiUnitsDark.addComponent (sliders[Saturate], "%", false);
    uiUnitsDark.addComponent (sliders[Noise], "%", false);
    uiUnitsDark.addComponent (sliders[Width], "%",      false);
    uiUnitsDark.addComponent (sliders[Volume], "dB",     false);
    uiUnitsDark.addComponent (sliders[Dark], "%",      false);
    uiUnitsDark.addComponent (sliders[Bright], "%",     false);
    uiUnitsDark.setTextColours (Colour (0xFF474747),
                                Colour (0xFF1F1F1F),
                                Colour (0xFF474747).withAlpha(0.15f));


    saturateIcon = Drawable::createFromImageData (BinaryData::Saturate_Icon_svg,
                                                  BinaryData::Saturate_Icon_svgSize);

    noiseIcon = Drawable::createFromImageData (BinaryData::Noise_Icon_svg,
                                               BinaryData::Noise_Icon_svgSize);

}

void ToneControlSection::setCoverOpen (bool state)
{
    coverIsOpened.set (state);
    animator.animateComponent (&cover, coverPositions[state], 1.0f, 300, false, 0.05, 0.05);
}

const Image ToneControlSection::getBackgroundImage()
{
    return ImageCache::getFromMemory (BinaryData::ToneControl_BG_png, BinaryData::ToneControl_BG_pngSize);
}

void ToneControlSection::paint (Graphics& g)
{
    const auto area { getLocalBounds ().toFloat () };
    g.drawImage (getBackgroundImage(), area, RectanglePlacement::stretchToFit);

    if (saturateIcon && saturateIconArea.getWidth() > 2)
    {
        saturateIcon->drawWithin (g, saturateIconArea, RectanglePlacement::centred, 1.0f);
    }

    if (noiseIcon && noiseIconArea.getWidth() > 2)
    {
        noiseIcon->drawWithin (g, noiseIconArea, RectanglePlacement::centred, 1.0f);
    }
}

void ToneControlSection::resized ()
{
    const auto area = getLocalBounds ();
    coverPositions[0] = area;
    coverPositions[1] = area.translated (0, getHeight());
    
    if (animator.isAnimating(&cover))
        animator.cancelAllAnimations (true);
    
    cover.setBounds (coverPositions[coverIsOpened.get ()]);
    
    
    auto toneControlButtonSize { getHeight() * (0.28f) };
       Rectangle<int> toneControlButtonArea (toneControlButtonSize, toneControlButtonSize);
       toneControlButtonArea.setCentre (area.getCentreX(),
                                        (toneControlButtonSize * 0.5f) + (getHeight() * (0.02f)));
       auto toneControlButton = buttons[ToneControl];
       toneControlButton->setBounds (toneControlButtonArea);
    
    uiNamesDark.setBounds (area);
    uiUnitsDark.setBounds (area);
}

//==========================================================================
//==========================================================================
HiLoCutLAF::HiLoCutLAF (bool fillFromRight_)
:
HorizontalSliderLAF (
                     Drawable::createFromImageData (BinaryData::LowCut_BG_svg,
                                                    BinaryData::LowCut_BG_svgSize),
                     Drawable::createFromImageData (BinaryData::LowCut_Mask_svg,
                                                    BinaryData::LowCut_Mask_svgSize),
                     Colour (0xFF242C37),
                     Drawable::createFromImageData (BinaryData::LowCut_Knob_svg,
                                                    BinaryData::LowCut_Knob_svgSize)
                     ),
fillFromRightSide (fillFromRight_)
{
    setBgRectanglePlacement (RectanglePlacement::centred);
}
//==========================================================================
//==========================================================================
UI::UI (YumAudio::Oscilloscope::Processor& osciProcessor,
        OwnedArray<YumAudio::ThreadSafeSlider>& sliders_,
        OwnedArray<YumAudio::ThreadSafeButton>& buttons_,
        OwnedArray<ComboBox>& comboBoxes_,
        OwnedArray<YumAudio::SliderLabel>& sliderLabels_)
:
oscilloscope     (osciProcessor),

sliders             (sliders_),
buttons             (buttons_),
comboBoxes          (comboBoxes_),
sliderLabels        (sliderLabels_),

toneControlSection (sliders, buttons, sliderLabels),

warbleName  (*sliders[Warble], false),
flutterName (*sliders[Flutter], true),

tapeFlutterTypeButtons (*comboBoxes[TapeFlutterType],
                        {
                            nullptr,
                            Drawable::createFromImageData (BinaryData::Preset_Off_Normal_svg, BinaryData::Preset_Off_Normal_svgSize),
                            Drawable::createFromImageData (BinaryData::Preset_Off_Hover_svg,  BinaryData::Preset_Off_Hover_svgSize),
                            Drawable::createFromImageData (BinaryData::Preset_Off_Click_svg,  BinaryData::Preset_Off_Click_svgSize),
                            nullptr,
                            Drawable::createFromImageData (BinaryData::Preset_On_Normal_svg, BinaryData::Preset_On_Normal_svgSize),
                            Drawable::createFromImageData (BinaryData::Preset_On_Hover_svg,  BinaryData::Preset_On_Hover_svgSize),
                            Drawable::createFromImageData (BinaryData::Preset_On_Click_svg,  BinaryData::Preset_On_Click_svgSize)
                         }
                        ),

instabilitySelector (*comboBoxes [InstabilityType], ComboBoxRadioGroup::Left,
                     {
                            Drawable::createFromImageData(BinaryData::Jitter_Normal_svg,
                                                          BinaryData::Jitter_Normal_svgSize).release(),
                            Drawable::createFromImageData(BinaryData::Slow_Normal_svg,
                                                          BinaryData::Slow_Normal_svgSize).release()
                      }),

instabilityLAF (
                    Drawable::createFromImageData (BinaryData::Instability_BG_svg,
                                                   BinaryData::Instability_BG_svgSize),
                    Drawable::createFromImageData (BinaryData::Instability_Mask_svg,
                                                   BinaryData::Instability_Mask_svgSize),
                    Colour (0xFF242C37),
                    Drawable::createFromImageData (BinaryData::Instability_Knob_svg,
                                                   BinaryData::Instability_Knob_svgSize)
                ),
intensityLAF (
                    Drawable::createFromImageData (BinaryData::Intensity_BG_svg,
                                                   BinaryData::Intensity_BG_svgSize),
                    Drawable::createFromImageData (BinaryData::Intensity_Mask_svg,
                                                   BinaryData::Intensity_Mask_svgSize),
                    Colour (0xFF242C37),
                    Drawable::createFromImageData (BinaryData::Intensity_Knob_svg,
                                                   BinaryData::Intensity_Knob_svgSize)
                ),
timeModeButtonLAF (
                        
                            nullptr,
                            Drawable::createFromImageData(BinaryData::Time_Normal_svg,
                                                          BinaryData::Time_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Time_Hover_svg,
                                                          BinaryData::Time_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Time_Click_svg,
                                                          BinaryData::Time_Click_svgSize),
                            nullptr,
                            Drawable::createFromImageData(BinaryData::Note_Normal_svg,
                                                          BinaryData::Note_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Note_Hover_svg,
                                                          BinaryData::Note_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Note_Click_svg,
                                                          BinaryData::Note_Click_svgSize)
                       

                    )

{
    setOpaque (true);

    addAndMakeVisible (toneControlSection);


    auto setupSlider = [&](YumAudio::ThreadSafeSlider* s, LookAndFeel_V4* laf)
    {
        addAndMakeVisible  (s);
        s->setLookAndFeel  (laf);
        s->setSliderStyle  (Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle (Slider::NoTextBox, true, 0, 0);
        Slider::RotaryParameters rotParams;
        rotParams.startAngleRadians = (3.85f);
        rotParams.endAngleRadians = (8.7f);
        rotParams.stopAtEnd = true;
        s->setRotaryParameters (rotParams);
    };


    auto setupButton = [&](YumAudio::ThreadSafeButton* b, LookAndFeel_V4*laf)
    {
        addAndMakeVisible (b);
        b->setLookAndFeel (laf);
    };
    
    auto setupSliderLabel = [&](YumAudio::SliderLabel* label,
                                const std::pair<YumAudio::SliderLabel::State, Image>* images)
    {
        addAndMakeVisible (label);
        label->setBgImages (images);
        label->setFont (YumFonts::VCR_OSD::Mono());
        label->setNormalEditorTranslation((0.03f), (-0.15f));
        label->setTextColours (Colour(0xFFE6E6E6), Colour(0xFFE6E6E6).brighter());
        label->setTextHeightNormal(0.6f);
    };

    addAndMakeVisible (warbleName);
    addAndMakeVisible (flutterName);
    
//    intensityLAF.setBgRectanglePlacement(RectanglePlacement::stretchToFit);
    setupSlider (sliders [Warble],        &flutterKnobLAF);
    setupSlider (sliders [Flutter],       &flutterKnobLAF);
    setupSlider (sliders [WarbleSpeedTime],     &timeKnobLAF);
    setupSlider (sliders [WarbleSpeedSync],     &timeKnobLAF);
    setupSlider (sliders [FlutterSpeedTime],    &timeKnobLAF);
    setupSlider (sliders [FlutterSpeedSync],    &timeKnobLAF);
    setupSlider (sliders [Instability],         &instabilityLAF);
    setupSlider (sliders [WarbleWidth],         &instabilityLAF);

    setupSlider (sliders [Intensity],              &intensityLAF);
    

    
    std::pair<YumAudio::SliderLabel::State, Image> smallLabelImages [YumAudio::SliderLabel::State::NumStates]
    {
        {
            YumAudio::SliderLabel::State::Disabled,
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Normal,
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Hover,
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Click,
            ImageCache::getFromMemory (BinaryData::NumberBox_small_png,
                                       BinaryData::NumberBox_small_pngSize)
        }
    };
    
    std::pair<YumAudio::SliderLabel::State, Image> timeSyncLabelImages [YumAudio::SliderLabel::State::NumStates]
    {
        {
            YumAudio::SliderLabel::State::Disabled,
            ImageCache::getFromMemory (BinaryData::NumberBox_TimeSync_png,
                                       BinaryData::NumberBox_TimeSync_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Normal,
            ImageCache::getFromMemory (BinaryData::NumberBox_TimeSync_png,
                                       BinaryData::NumberBox_TimeSync_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Hover,
            ImageCache::getFromMemory (BinaryData::NumberBox_TimeSync_png,
                                       BinaryData::NumberBox_TimeSync_pngSize)
        },
        {
            YumAudio::SliderLabel::State::Click,
            ImageCache::getFromMemory (BinaryData::NumberBox_TimeSync_png,
                                       BinaryData::NumberBox_TimeSync_pngSize)
        }
    };
    
    setupSliderLabel (sliderLabels [Warble],      smallLabelImages);
    setupSliderLabel (sliderLabels [Flutter],     smallLabelImages);
    setupSliderLabel (sliderLabels [WarbleSpeedTime],   timeSyncLabelImages);
    setupSliderLabel (sliderLabels [WarbleSpeedSync],   timeSyncLabelImages);
    setupSliderLabel (sliderLabels [FlutterSpeedTime],  timeSyncLabelImages);
    setupSliderLabel (sliderLabels [FlutterSpeedSync],  timeSyncLabelImages);
    setupSliderLabel (sliderLabels [Instability],       smallLabelImages);
    setupSliderLabel (sliderLabels [WarbleWidth],       smallLabelImages);
    setupSliderLabel (sliderLabels [Intensity],            smallLabelImages);
    
    
    setupButton (buttons [WarbleSpeedType] ,     &timeModeButtonLAF);
    setupButton (buttons [FlutterSpeedType],    &timeModeButtonLAF);

    buttons[WarbleSpeedType]->onClick = [&]()
    {
        setWarbleTimeMode  (buttons[WarbleSpeedType]->getToggleState());
    };
    buttons[FlutterSpeedType]->onClick = [&]()
    {
        setFlutterTimeMode  (buttons[FlutterSpeedType]->getToggleState());
    };
    addAndMakeVisible (instabilitySelector);
    instabilitySelector.setFont (YumFonts::FZMEmbossed::Text_Light());
    instabilitySelector.setClickAnywhereCirclesOptions (true);
    
    addAndMakeVisible (tapeFlutterTypeButtons);
    tapeFlutterTypeButtons.setButtonFont (YumFonts::FZMEmbossed::Text_Light());
    tapeFlutterTypeButtons.setTextColours (Colour(0xFF333333), Colour(0xFFB3B3B3));

#if JUCE_MAC
    tapeFlutterTypeButtons.setTextTranslation
    ({
         { /// x
             { /// off
                  (-0.033f), /// down
                  (-0.033f), /// hover
                  (-0.033f)  /// normal
             },
             { /// on
                 (-0.04f), /// down
                 (-0.04f), /// hover
                 (-0.04f)  /// normal
             }
         },
         { /// y
             { /// off
                 (-0.005f), /// down
                 (-0.005f), /// hover
                 (-0.005f)  /// normal
             },
             { /// on
                  (0.f), /// down
                  (0.f), /// hover
                  (0.f)  /// normal
             }
         },
         (0.35f) /// normalHeight
    });
#endif

#if JUCE_WINDOWS
    instabilitySelector.setNormalFontHeight((0.75f));
    tapeFlutterTypeButtons.setTextTranslation
    ({
         { /// x
             { /// off
                  (-0.033f), /// down
                  (-0.033f), /// hover
                  (-0.033f)  /// normal
             },
             { /// on
                 (-0.04f), /// down
                 (-0.04f), /// hover
                 (-0.04f)  /// normal
             }
         },
         { /// y
             { /// off
                (-0.005f), /// down
                (-0.005f), /// hover
                (-0.005f)  /// normal
             },
             { /// on
                  (0.f), /// down
                  (0.f), /// hover
                  (0.f)  /// normal
             }
         },
        (0.45f) /// normalHeight
        });
#endif

    addAndMakeVisible (uiNamesDark);
    addAndMakeVisible (uiNamesBright);
    addAndMakeVisible (uiUnitsDark);
    addAndMakeVisible (uiUnitsBright);
    
    uiNamesDark.addComponent (sliders[Instability],        "Instability",   true,  { sliderLabels[Instability] });
    uiNamesDark.addComponent (sliders[WarbleWidth],        "Warble Width",  true,  { sliderLabels[WarbleWidth] });
    uiNamesBright.addComponent (sliders[FlutterSpeedSync],   "Time Sync",     true,  { sliderLabels[FlutterSpeedSync],
                                                                                   sliders[FlutterSpeedTime],
                                                                                     sliderLabels[FlutterSpeedTime],
                                                                                           buttons [FlutterSpeedType]
    });
    uiNamesBright.addComponent (sliders[WarbleSpeedSync],        "Time Sync",   true,  { sliderLabels[WarbleSpeedSync],
                                                                                        sliders[WarbleSpeedTime],
                                                                                          sliderLabels[WarbleSpeedTime],
                                                                                            buttons [WarbleSpeedType]
    });


    uiUnitsDark.addComponent (sliders[Instability], "%", false);
    uiUnitsDark.addComponent (sliders[WarbleWidth], "%", false);
    uiUnitsDark.addComponent (sliders[Warble], "%",      false);
    uiUnitsDark.addComponent (sliders[Flutter], "%",     false);
    uiUnitsDark.addComponent (sliders[Intensity], "%",   false);

    uiUnitsBright.addComponent(sliders[WarbleSpeedTime], "ms", false);
    uiUnitsBright.addComponent(sliders[FlutterSpeedTime], "ms", false);

    uiNamesDark.setTextColours (Colour (0xFF474747),
                                Colour (0xFF1F1F1F),
                                Colour (0xFF474747).withAlpha(0.15f));
    
    uiNamesBright.setTextColours (Colour (0xFF8F8F8F),
                                  Colour (0xFFB3B3B3),
                                  Colour (0xFF8F8F8F).withAlpha(0.15f));
    
    uiUnitsDark.setTextColours (Colour (0xFF474747),
                                Colour (0xFF1F1F1F),
                                Colour (0xFF474747).withAlpha(0.15f));
    
    uiUnitsBright.setTextColours (Colour (0xFF8F8F8F),
                                  Colour (0xFFB3B3B3),
                                  Colour (0xFF8F8F8F).withAlpha(0.15f));


    setWarbleTimeMode  (buttons[WarbleSpeedType]->getToggleState());
    setFlutterTimeMode (buttons[FlutterSpeedType]->getToggleState());

    addAndMakeVisible (yumLogo);
    yumLogo.setStillImageAlpha (0.45f);
    yumLogo.onClick = [&]()
    {
        if (onYumLogoClicked) onYumLogoClicked ();
    };
    addAndMakeVisible (pluginLogo);
    pluginLogo.setManualData (YUM_LOAD_MANUAL_FROM_BINARY_DATA);
    
    bgImage = getBackgroundImage();

    addAndMakeVisible (oscilloscope);
    oscilloscope.setBgImage (ImageCache::getFromMemory (BinaryData::Display_BG_png,
                                                        BinaryData::Display_BG_pngSize));
    oscilloscope.setShineImage (ImageCache::getFromMemory (BinaryData::Display_Shine_png,
                                                           BinaryData::Display_Shine_pngSize));
    oscilloscope.setSplitLineStereoMode (false);
    oscilloscope.setDisplayTimeInSeconds (3.f);

    
    oscilloscope.setChannelColours({Colour (0xFFD16666), Colour (0xFFFF8552)});
    oscilloscope.setIndents ((0.02), (0.07));
    oscilloscope.setFallbackSvgBackground (LOAD_SVG (BinaryData::DisplayBG_FluxMachine_Fallback_svg));
    
}

UI::~UI ()
{
    for (auto& b : buttons)
        b->setLookAndFeel (nullptr);
    for (auto& s : sliders)
        s->setLookAndFeel (nullptr);
    for (auto& c : comboBoxes)
        c->setLookAndFeel (nullptr);
}

void UI::setWarbleTimeMode (bool isInNotes)
{
    sliders [WarbleSpeedTime]->setVisible (!isInNotes);
    sliders [WarbleSpeedSync]->setVisible (isInNotes);
    
    sliderLabels [WarbleSpeedTime]->setVisible (!isInNotes);
    sliderLabels [WarbleSpeedSync]->setVisible (isInNotes);

    resized ();
}

void UI::setFlutterTimeMode (bool isInNotes)
{
    sliders [FlutterSpeedTime]->setVisible (!isInNotes);
    sliders [FlutterSpeedSync]->setVisible (isInNotes);
    
    sliderLabels [FlutterSpeedTime]->setVisible (!isInNotes);
    sliderLabels [FlutterSpeedSync]->setVisible (isInNotes);

    resized ();
}



const Image UI::getBackgroundImage()
{
    return ImageCache::getFromMemory (BinaryData::BG_png, BinaryData::BG_pngSize);
}

const float UI::getRatioWidthOverHeight ()
{
    auto bg { getBackgroundImage() };
    return (float)bg.getWidth() / (float)bg.getHeight();
}

void UI::draw(Graphics& g, Rectangle<float> area)
{
    g.fillAll(Colour(0xFF1A1A1A));
    g.drawImage(bgImage, area, RectanglePlacement::centred);
}

void UI::paint (Graphics& g)
{
    draw(g, getLocalBounds().toFloat());    
}

void UI::resized ()
{    
    const auto area { getLocalBounds() };

    auto toneCtrlArea = getScaledArea<int> ({291, 427, 1045, 235});
    toneCtrlArea = toneCtrlArea.withY (getBottom() - toneCtrlArea.getHeight());
    toneControlSection.setBounds (toneCtrlArea);
    toneControlSection.hiCutLAF.setXIndent(getWidth() * (0.00001f));
    toneControlSection.loCutLAF.setXIndent(getWidth() * (0.00001f));
    
    
    oscilloscope.setLineStrengthForAllChannels (getHeight() * (0.005f));
   
    
    auto warbleKnob = sliders [Warble];
    warbleKnob->setBounds (getScaledArea<int>({345, 195, 228, 228}));
    auto flutterKnob = sliders [Flutter];
    flutterKnob->setBounds (getScaledArea<int>({1056, 195, 228, 228}));
    
    warbleName.setBounds (getScaledArea<int> ({253, 405, 136, 44}));
    flutterName.setBounds (getScaledArea<int> ({1160, 129, 138, 42}));
    
    tapeFlutterTypeButtons.setBounds (getScaledArea<int>({(1318), (90), (285), (235)}));
    instabilitySelector.setBounds (getScaledArea<int> ({337, 103, (180), 79}));
    
    sliders[WarbleSpeedTime]->setBounds  (getScaledArea<int>({80, 353, 134, 134}));
    sliders[WarbleSpeedSync]->setBounds  (getScaledArea<int>({80, 353, 134, 134}));
    sliders[FlutterSpeedTime]->setBounds (getScaledArea<int>({1413, 353, 134, 134}));
    sliders[FlutterSpeedSync]->setBounds (getScaledArea<int>({1413, 353, 134, 134}));
    
    instabilityLAF.setXIndent (getWidth () * (0.00001f));
    intensityLAF.setXIndent   (getWidth() * (0.00001f));
    
    sliders [Instability]->setBounds (getScaledArea<int>({43, 131, 280,  20}));
    sliders [WarbleWidth]->setBounds (getScaledArea<int>({43, 266, 280,  20}));
    sliders [Dark]->setBounds        (getScaledArea<int>({583, 512, 360, 46}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliders [Bright]->setBounds      (getScaledArea<int>({583, 595, 360, 46}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliders[Saturate]->setBounds     (getScaledArea<int>({338, 502, 82,  82}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliders[Noise]->setBounds        (getScaledArea<int>({456, 502, 82,  82}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliders[Width]->setBounds        (getScaledArea<int>({1091, 502, 82, 82}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliders[Volume]->setBounds       (getScaledArea<int>({1209, 502, 82, 82}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    
    
    sliders [Intensity]->setBounds      (getScaledArea<int>({585, 108, 391, 21}));
    
    buttons [WarbleSpeedType] ->setBounds (getScaledArea<int>({66, 541, 155, 37}));
    buttons [FlutterSpeedType]->setBounds (getScaledArea<int>({1398, 541, 155, 37}));

    sliderLabels [Warble]->setBounds      (getScaledArea<int>({428, 377, 58, 34}));
    sliderLabels [Flutter]->setBounds     (getScaledArea<int>({1139, 377, 58, 34}));
    sliderLabels [WarbleSpeedTime]->setBounds   (getScaledArea<int>({99, 501, 95, 35}));
    sliderLabels [WarbleSpeedSync]->setBounds   (getScaledArea<int>({99, 501, 95, 35}));
    sliderLabels [FlutterSpeedTime]->setBounds  (getScaledArea<int>({1432, 501, 95, 35}));
    sliderLabels [FlutterSpeedSync]->setBounds  (getScaledArea<int>({1432, 501, 95, 35}));
    sliderLabels [Instability]->setBounds       (getScaledArea<int>({58, 155, 58, 34}));
    sliderLabels [WarbleWidth]->setBounds       (getScaledArea<int>({58, 289, 58, 34}));
    
    sliderLabels [Intensity]->setBounds            (getScaledArea<int>({984, 99, 58, 34}));
    
    sliderLabels [Dark]->setBounds           (getScaledArea<int>({953, 518, 89, 35}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliderLabels [Bright]->setBounds            (getScaledArea<int>({953, 598, 89, 35}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    
    sliderLabels [Saturate]->setBounds        (getScaledArea<int>({350, 597, 58, 34}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliderLabels [Noise]->setBounds           (getScaledArea<int>({468, 597, 58, 34}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliderLabels [Width]->setBounds           (getScaledArea<int>({1103, 597, 58, 34}).translated (-toneControlSection.getX(), -toneControlSection.getY()));
    sliderLabels [Volume]->setBounds          (getScaledArea<int>({1201, 597, 98, 34}).translated (-toneControlSection.getX(), -toneControlSection.getY()));


    const auto yumlogoWidth { getWidth () *  (0.11f) };
    const auto yumlogoHeight { yumlogoWidth * yumLogo.getAspectRatio() };
    Rectangle<int> yumlogoArea (getWidth () * (-0.01f),
                               getHeight () *  (-0.035f),
                                yumlogoWidth, yumlogoHeight);
    yumLogo.setBounds (yumlogoArea);
    
    
    const auto pluginLogoWidth { getWidth () *  (0.053f) };
    const auto pluginLogoHeight { pluginLogoWidth * yumLogo.getAspectRatio() };
    Rectangle<int> pluginLogoArea (getWidth () * (0.935f),
                               getHeight () *  (0.015f),
                             pluginLogoWidth, pluginLogoHeight);
    pluginLogo.setBounds (pluginLogoArea);
//    

    float fontMultiplier = 1.0f;
#if JUCE_WINDOWS
    fontMultiplier = (1.45f);
#endif
    auto uiNamesFontMini = YumFonts::FZMEmbossed::Text_Light().withHeight(getHeight () * (14.f * fontMultiplier / refH));
    auto uiNamesFontSmall = YumFonts::FZMEmbossed::Text_Light().withHeight(getHeight () * (16.f * fontMultiplier / refH));
    auto uiNamesFontLarge = YumFonts::FZMEmbossed::Text_Light().withHeight(getHeight() * ((18.f) * fontMultiplier / refH));
    
    uiNamesDark.setBounds (area);
    uiNamesBright.setBounds (area);
    uiUnitsBright.setBounds (area);
    uiUnitsDark.setBounds (area);
    
    uiNamesDark.positionCompText (sliders[Instability],         getScaledArea<int>({47,   110, 220,  18}).getCentre(), uiNamesFontLarge);
    uiNamesDark.positionCompText (sliders[WarbleWidth],         getScaledArea<int>({53, 245, 239, 18}).getCentre(), uiNamesFontLarge);
    uiNamesBright.positionCompText (sliders[WarbleSpeedSync],    getScaledArea<int>({51, 600, 189, 12}).getCentre(), uiNamesFontLarge);
    uiNamesBright.positionCompText (sliders[FlutterSpeedSync],     getScaledArea<int>({1384, 600, 189,12}).getCentre(), uiNamesFontLarge);
    
    uiUnitsDark.positionCompText (sliders[Instability], getScaledArea<int>({110, 162, 37, 25}).getCentre(), uiNamesFontLarge);
    uiUnitsDark.positionCompText (sliders[WarbleWidth], getScaledArea<int>({110, 298, 37, 25}).getCentre(), uiNamesFontLarge);
    uiUnitsDark.positionCompText (sliders[Warble], getScaledArea<int>({480, 386, 37, 20}).getCentre(), uiNamesFontLarge);
    uiUnitsDark.positionCompText (sliders[Flutter], getScaledArea<int>({1190, 386, 43, 20}).getCentre(), uiNamesFontLarge);
    uiUnitsDark.positionCompText (sliders[Intensity], getScaledArea<int>({1036, 108, 34, 25}).getCentre(), uiNamesFontLarge);

    if (sliders[WarbleSpeedTime]->isVisible())
        uiUnitsBright.positionCompText (sliders[WarbleSpeedTime], getScaledArea<int>({193, 498, 43, 43}).getCentre(), uiNamesFontLarge);
    else uiUnitsBright.positionCompText (sliders[WarbleSpeedTime], getScaledArea<int>({-1000, -1000, 3, 3}).getCentre(), Font().withHeight(0.0f));

    if (sliders[FlutterSpeedTime]->isVisible())
        uiUnitsBright.positionCompText (sliders[FlutterSpeedTime], getScaledArea<int>({1526, 498, 43, 43}).getCentre(), uiNamesFontLarge);
    else uiUnitsBright.positionCompText (sliders[FlutterSpeedTime], getScaledArea<int>({-1000, -1000, 3, 3}).getCentre(), Font().withHeight(0.0f));

    auto toneControlPoint = [&](const Point<int>& p) -> Point<int>
    {
        return p.translated (-toneControlSection.getX(), -toneControlSection.getY());
    };
    toneControlSection.uiNamesDark.positionCompText (sliders[Saturate],  toneControlPoint (getScaledArea<int>({316, 484, 123, 16}).getCentre()), uiNamesFontMini);
    toneControlSection.uiNamesDark.positionCompText (sliders[Noise],     toneControlPoint (getScaledArea<int>({456, 484, 79, 16}).getCentre()), uiNamesFontMini);
    toneControlSection.uiNamesDark.positionCompText (sliders[Dark],      toneControlPoint (getScaledArea<int>({578, 496, 120, 16}).getCentre()), uiNamesFontMini);
    toneControlSection.uiNamesDark.positionCompText (sliders[Bright],    toneControlPoint (getScaledArea<int>({(593), 574, 120, 16}).getCentre()), uiNamesFontMini);
    toneControlSection.uiNamesDark.positionCompText (sliders[Width],     toneControlPoint (getScaledArea<int>({1075, 484, 112, 16}).getCentre()), uiNamesFontMini);
    toneControlSection.uiNamesDark.positionCompText (sliders[Volume],    toneControlPoint (getScaledArea<int>({1193, 484, 124, 16}).getCentre()), uiNamesFontMini);

    toneControlSection.uiUnitsDark.positionCompText (sliders[Saturate],  toneControlPoint(getScaledArea<int>({412,  595, 16, 49}).getCentre()),  uiNamesFontSmall);
    toneControlSection.uiUnitsDark.positionCompText (sliders[Noise],     toneControlPoint(getScaledArea<int>({532,  595, 16, 49}).getCentre()),  uiNamesFontSmall);
    toneControlSection.uiUnitsDark.positionCompText (sliders[Dark],      toneControlPoint(getScaledArea<int>({1044, 513, 16, 49}).getCentre()), uiNamesFontSmall);
    toneControlSection.uiUnitsDark.positionCompText (sliders[Bright],    toneControlPoint(getScaledArea<int>({1044, 595, 16, 49}).getCentre()), uiNamesFontSmall);
    toneControlSection.uiUnitsDark.positionCompText (sliders[Width],     toneControlPoint(getScaledArea<int>({1163, 595, 16, 49}).getCentre()), uiNamesFontSmall);
    toneControlSection.uiUnitsDark.positionCompText (sliders[Volume],    toneControlPoint(getScaledArea<int>({1303, 595, 16, 49}).getCentre()), uiNamesFontSmall);

    auto toneControlArea = [&](const Rectangle<float>& r) -> Rectangle<float>
    {
        return r.translated (-toneControlSection.getX(), -toneControlSection.getY());
    };

    toneControlSection.saturateIconArea = toneControlArea (getScaledArea<float>({408.f, 563.f, 20.f, 30.f}));
    toneControlSection.noiseIconArea = toneControlArea (getScaledArea<float>({525.f, 569.f, 24.f, 23.f}));

    oscilloscope.setBounds (getScaledArea<int>( {586, 148, 456, 272} ));
}




#endif
