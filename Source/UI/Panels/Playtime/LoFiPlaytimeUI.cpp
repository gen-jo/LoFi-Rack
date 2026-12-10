#include "LoFiPlaytimeUI.h"

using namespace LoFiPlaytimeUI;
//==========================================================================
//==========================================================================
TapeSpeedSelector::ButtonLAF::ButtonLAF (std::unique_ptr<Drawable> offDisabled,
                                         std::unique_ptr<Drawable> offNormal,
                                         std::unique_ptr<Drawable> offHover,
                                         std::unique_ptr<Drawable> offClick,
                                         std::unique_ptr<Drawable> onDisabled,
                                         std::unique_ptr<Drawable> onNormal,
                                         std::unique_ptr<Drawable> onHover,
                                         std::unique_ptr<Drawable> onClick)
: DrawableButtonLAF (std::unique_ptr<Drawable> (offDisabled.release()),
                     std::unique_ptr<Drawable> (offNormal.release()),
                     std::unique_ptr<Drawable> (offHover.release()),
                     std::unique_ptr<Drawable> (offClick.release()),
                     std::unique_ptr<Drawable> (onDisabled.release()),
                     std::unique_ptr<Drawable> (onNormal.release()),
                     std::unique_ptr<Drawable> (onHover.release ()),
                     std::unique_ptr<Drawable> (onClick.release ()))
{
    
}

void TapeSpeedSelector::ButtonLAF::drawAdditionalStuff(Graphics &g, ToggleButton &b, bool over, bool down, Rectangle<float> area)
{
    g.setFont ( YumFonts::NaomisHand::Regular().withHeight(area.getHeight() * (0.55f)) );
    const auto state { b.getToggleState() };
    const auto alpha { b.isEnabled() ? 1.0f : 0.5f };
    g.setColour (Colour (state ? 0xFFC0B6C4 : 0xFF1C1230).withAlpha (alpha));
    
    const auto xTranslation {area.getWidth() *  (state ?
                                                 down ? (-0.01f) :
                                                 over ? (0.005f) :
                                                        (0.0f)
                                                 
                                                 :
                                                 down ? (-0.01f) :
                                                 over ? (-0.007f) :
                                                        (0.0f)) };
    
    
    
    const auto yTranslation {area.getWidth() *  (state ?
                                                 down ? (-0.01f) :
                                                 over ? (-0.01f) :
                                                        (0.0f)
                                                 
                                                 :
                                                 down ? (-0.02f) :
                                                 over ? (-0.045f) :
                                                        (-0.05f)) };
    
    g.drawText (b.getName(), area.translated (xTranslation, yTranslation), Justification::centred);
}
//==========================================================================
TapeSpeedSelector::TapeSpeedSelector (const TapeDeckElement::Side& side, ComboBox& box)
:
linkedComboBox (box),
buttonLAF   (
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_Off_Disabled_svg,
                                              BinaryData::Speed_L_Off_Disabled_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_Off_Disabled_svg,
                                              BinaryData::Speed_R_Off_Disabled_svgSize),
             
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_Off_Normal_svg,
                                              BinaryData::Speed_L_Off_Normal_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_Off_Normal_svg,
                                              BinaryData::Speed_R_Off_Normal_svgSize),
             
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_Off_Hover_svg,
                                              BinaryData::Speed_L_Off_Hover_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_Off_Hover_svg,
                                              BinaryData::Speed_R_Off_Hover_svgSize),
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_Off_Click_svg,
                                              BinaryData::Speed_L_Off_Click_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_Off_Click_svg,
                                              BinaryData::Speed_R_Off_Click_svgSize),
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_On_Disabled_svg,
                                              BinaryData::Speed_L_On_Disabled_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_On_Disabled_svg,
                                              BinaryData::Speed_R_On_Disabled_svgSize),
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_On_Normal_svg,
                                              BinaryData::Speed_L_On_Normal_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_On_Normal_svg,
                                              BinaryData::Speed_R_On_Normal_svgSize),
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_On_Hover_svg,
                                              BinaryData::Speed_L_On_Hover_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_On_Hover_svg,
                                              BinaryData::Speed_R_On_Hover_svgSize),
             side == TapeDeckElement::Left ?
                Drawable::createFromImageData(BinaryData::Speed_L_On_Click_svg,
                                              BinaryData::Speed_L_On_Click_svgSize):
                Drawable::createFromImageData(BinaryData::Speed_R_On_Click_svg,
                                              BinaryData::Speed_R_On_Click_svgSize)
           )
{
    buttonLAF.setDisabledAlpha(0.7f);
    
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

TapeSpeedSelector::~TapeSpeedSelector ()
{
    for (auto& b : buttons)
    {
        b->setLookAndFeel (nullptr);
    }
}

void TapeSpeedSelector::setEnabled (bool state)
{
    Component::setEnabled(state);
    for (auto& b : buttons)
        b->setEnabled(state);
}

void TapeSpeedSelector::comboBoxChanged(ComboBox *c)
{
    auto selIdx = c->getSelectedItemIndex();
    if (selIdx >= 0)
    {
        selectButton (selIdx, dontSendNotification);
    }
}

void TapeSpeedSelector::selectButton (const int index, NotificationType notification)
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

void TapeSpeedSelector::paint (Graphics& g)
{
//    g.setColour(Colours::yellow.withAlpha (isEnabled() ? 1.f : 0.5f));
//    g.drawRect(getLocalBounds());
}

void TapeSpeedSelector::resized ()
{
    const auto area { getLocalBounds() };
    const auto buttonHeight { getHeight() };
    const auto buttonWidth { (getWidth() / 3.f) * (0.9f) };
    
    FlexBox flex
    {
        FlexBox::Direction::row,
        FlexBox::Wrap::noWrap,
        FlexBox::AlignContent::center,
        FlexBox::AlignItems::center,
        FlexBox::JustifyContent::center
    };
    
    for (auto& b : buttons)
        flex.items.add (FlexItem (*b).withHeight(buttonHeight).withWidth(buttonWidth));
    
    flex.performLayout(area);
}
//==========================================================================
//==========================================================================
TapeSpeedLightWay::TapeSpeedLightWay (ComboBox& box_, YumAudio::ThreadSafeButton& reverseButton_)
:
linkedComboBox (box_),
reverseButton (reverseButton_)
{
    setInterceptsMouseClicks(false, false);
    linkedComboBox.addListener (this);
    reverseButton.addListener (this);
    
    lightWay[0] = Drawable::createFromImageData(BinaryData::Dot_Lines_Off_svg,
                                                BinaryData::Dot_Lines_Off_svgSize);
    lightWay[1] = Drawable::createFromImageData(BinaryData::Dot_Lines_Slow_svg,
                                                BinaryData::Dot_Lines_Slow_svgSize);
    lightWay[2] = Drawable::createFromImageData(BinaryData::Dot_Lines_Normal_svg,
                                                BinaryData::Dot_Lines_Normal_svgSize);
    lightWay[3] = Drawable::createFromImageData(BinaryData::Dot_Lines_Fast_svg,
                                                BinaryData::Dot_Lines_Fast_svgSize);
}

void TapeSpeedLightWay::comboBoxChanged(ComboBox *comboBoxThatHasChanged)
{
    repaint ();
}

void TapeSpeedLightWay::buttonClicked (Button* b)
{
    repaint ();
}

void TapeSpeedLightWay::paint (Graphics& g)
{
//    g.setColour(Colours::white);
//    g.drawRect (getLocalBounds());
    const auto alpha { isEnabled () ? 1.0f : 0.5f };
    const auto index { reverseButton.getToggleState() ? linkedComboBox.getSelectedId() : 0 };
    lightWay[index]->drawWithin(g, getLocalBounds().toFloat(), RectanglePlacement::centred, alpha);
 
}
//==========================================================================
//==========================================================================
TapeDeckElement::TapeDeckElement (const Side& s)
:
side (s)
{
    setInterceptsMouseClicks (false, false);
    switch (side)
    {
        case Left:
        {
            bg[0] = Drawable::createFromImageData(BinaryData::Links_Fugen_BG_svg,
                                                  BinaryData::Links_Fugen_BG_svgSize);
            bg[1] = Drawable::createFromImageData(BinaryData::Links_Fugen_ON_svg,
                                                  BinaryData::Links_Fugen_ON_svgSize);
        }break;
            
        case Right:
        {
            bg[0] = Drawable::createFromImageData(BinaryData::Rechts_Fugen_BG_svg,
                                                  BinaryData::Rechts_Fugen_BG_svgSize);
            bg[1] = Drawable::createFromImageData(BinaryData::Rechts_Fugen_on_svg,
                                                  BinaryData::Rechts_Fugen_on_svgSize);

        }break;
            
        default: jassertfalse; break;
    };
}

void TapeDeckElement::paint (Graphics& g)
{
    const auto area { getLocalBounds().toFloat() };
    bg[isEnabled()]->drawWithin(g, area, RectanglePlacement::stretchToFit, 1.0f);
}

//==========================================================================
//==========================================================================
AgeKnobLAF::AgeKnobLAF ()
:
RoundedRotaryArcLAF(Drawable::createFromImageData(BinaryData::Age_BG_svg,
                                                   BinaryData::Age_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Age_Mask_svg,
                                                   BinaryData::Age_Mask_svgSize),
                     BinaryData::Age_Shadow_png,
                     BinaryData::Age_Shadow_pngSize,
                     Colour (0xFFBA1B1D), Colour(0xFFE0292C), Colour (0xFF590D0E))
{
    bg = Drawable::createFromImageData (BinaryData::Age_Symbol_BG_svg,
                                        BinaryData::Age_Symbol_BG_svgSize);
    mask = Drawable::createFromImageData(BinaryData::Age_Symbol_Mask_svg,
                                         BinaryData::Age_Symbol_Mask_svgSize)->getOutlineAsPath();
}

void AgeKnobLAF::drawAdditionalStuff(Graphics &g, Slider &s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    
    bg->drawWithin(g, area, RectanglePlacement::centred, s.isEnabled() ? 1.0f : 0.5f);
  
    {
        auto c {s.isEnabled () ? over ? overColour : normalColour : disabledColour };
        Graphics::ScopedSaveState save (g);
        auto normVal { jmap (s.getValue(), s.getRange().getStart(), s.getRange().getEnd(), 0., 1.) };
        auto transform { mask.getTransformToScaleToFit(area, true) };
        auto transformedMask { mask };
        transformedMask.applyTransform(transform);
        transformedMask.setUsingNonZeroWinding(false);
        g.reduceClipRegion (transformedMask);
        g.setColour (c.withAlpha ((float)normVal));
        g.fillRect (area.reduced (area.getHeight() * 0.05));
    }
    
    auto shadow { ImageCache::getFromMemory(BinaryData::Age_Shadow_Symbol_png,
                                            BinaryData::Age_Shadow_Symbol_pngSize) };
    g.drawImage (shadow, area, RectanglePlacement::centred);
}

//==========================================================================
//==========================================================================
BrightnessKnobLAF::BrightnessKnobLAF ()
:
RoundedRotaryArcLAF(Drawable::createFromImageData(BinaryData::Age_BG_svg,
                                                  BinaryData::Age_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Age_Mask_svg,
                                                   BinaryData::Age_Mask_svgSize),
                     BinaryData::Age_Shadow_png,
                     BinaryData::Age_Shadow_pngSize,
                     Colour (0xFFF7B32B), Colour(0xFFF9C04E), Colour(0xFF624304))
{
    bg = Drawable::createFromImageData (BinaryData::Bright_Symbol_BG_svg,
                                        BinaryData::Bright_Symbol_BG_svgSize);
    mask = Drawable::createFromImageData(BinaryData::Bright_Symbol_Mask_svg,
                                         BinaryData::Bright_Symbol_Mask_svgSize)->getOutlineAsPath();
}

void BrightnessKnobLAF::drawAdditionalStuff(Graphics &g, Slider &s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    
    bg->drawWithin(g, area, RectanglePlacement::centred, s.isEnabled() ? 1.0f : 0.5f);
  
    {
        auto c { s.isEnabled () ? over ? overColour : normalColour : disabledColour };
        Graphics::ScopedSaveState save (g);
        auto normVal { jmap (s.getValue(), s.getRange().getStart(), s.getRange().getEnd(), 0., 1.) };
        auto transform { mask.getTransformToScaleToFit(area, true) };
        auto transformedMask { mask };
        transformedMask.applyTransform(transform);
        transformedMask.setUsingNonZeroWinding(false);
        g.reduceClipRegion (transformedMask);
        g.setColour (c.withAlpha ((float)normVal));
        g.fillRect (area.reduced (area.getHeight() * 0.05));
    }
    
    auto shadow { ImageCache::getFromMemory(BinaryData::Bright_Shadow_Symbol_png,
                                            BinaryData::Bright_Shadow_Symbol_pngSize) };
    g.drawImage (shadow, area, RectanglePlacement::centred);
}

//==========================================================================
//==========================================================================
FeedbackKnobLAF::FeedbackKnobLAF ()
:
RoundedRotaryArcLAF(Drawable::createFromImageData(BinaryData::Basetime_BG_svg,
                                                  BinaryData::Basetime_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Basetime_Mask_svg,
                                                   BinaryData::Basetime_Mask_svgSize),
                     BinaryData::Basetime_Shadow_png,
                     BinaryData::Basetime_Shadow_pngSize,
                     Colour (0xFF0074CC), Colour(0xFF33A7FF))
{

}

//==========================================================================
//==========================================================================
GainKnobLAF::GainKnobLAF (const TapeDeckElement::Side& side)
:
RoundedRotaryArcLAF (Drawable::createFromImageData(BinaryData::Gain_BG_svg,
                                                   BinaryData::Gain_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Gain_Mask_svg,
                                                   BinaryData::Gain_Mask_svgSize),
                     BinaryData::Gain_Shadow_png,
                     BinaryData::Gain_Shadow_pngSize,
                     side == TapeDeckElement::Left ? Colour (0xFF247F68) : Colour (0xFF226081),
                     side == TapeDeckElement::Left ? Colour(0xFF50CEAE) : Colour (0xFF3E9ACC),
                     side == TapeDeckElement::Left ? Colour(0xFF333333) : Colour (0xFF333333),
                     false, true),
indicator           { Drawable::createFromImageData(BinaryData::Gain_Indicator_Disabled_svg,
                                                    BinaryData::Gain_Indicator_Disabled_svgSize),
                      side == TapeDeckElement::Left ?
                      Drawable::createFromImageData (BinaryData::Gain_Indicator_L_svg,
                                                     BinaryData::Gain_Indicator_L_svgSize)
                      :
                      Drawable::createFromImageData (BinaryData::Gain_Indicator_R_svg,
                                                     BinaryData::Gain_Indicator_R_svgSize)
                    }
{
    
}

void GainKnobLAF::drawAdditionalStuff (Graphics&g, Slider& s, bool over, bool down, Rectangle<float> area,  float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    const auto knobAngle { rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional) };
    const auto enabled {s.isEnabled()};
    {
        Graphics::ScopedSaveState save (g);
        
        AffineTransform rotation;
        rotation = rotation.rotated(knobAngle, area.getWidth() * 0.5f, area.getHeight() * 0.5f);
        g.addTransform(rotation);
        indicator[enabled]->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
    }
}

//==========================================================================
//==========================================================================
SpreadKnobLAF::SpreadKnobLAF ()
{
   bg[0] = Drawable::createFromImageData(BinaryData::Spread_Dots_BG_svg,
                                         BinaryData::Spread_Dots_BG_svgSize);
   bg[1] = Drawable::createFromImageData(BinaryData::Spread_Knob_BG_svg,
                                         BinaryData::Spread_Knob_BG_svgSize);

   disabled[0] = Drawable::createFromImageData(BinaryData::Spread_Dots_Mono_svg,
                                               BinaryData::Spread_Dots_Mono_svgSize);
    disabled[1] = Drawable::createFromImageData(BinaryData::Spread_Knob_Mono_svg,
                                                BinaryData::Spread_Knob_Mono_svgSize);


    dotsMask = Drawable::createFromImageData(BinaryData::Spread_Dots_Mask_svg,
                                             BinaryData::Spread_Dots_Mask_svgSize)->getOutlineAsPath();
    
    indicator = Drawable::createFromImageData(BinaryData::Spread_Dot_Indicator_12_svg,
                                              BinaryData::Spread_Dot_Indicator_12_svgSize);
    
    arcMask = Drawable::createFromImageData(BinaryData::Spread_Knob_Mask_svg,
                                            BinaryData::Spread_Knob_Mask_svgSize)->getOutlineAsPath();
    
}

void SpreadKnobLAF::drawRotarySlider (Graphics& g, int x, int y, int width, int height,
                                      float sliderPosProportional, float rotaryStartAngle,
                                      float rotaryEndAngle, Slider& s)
{
    auto slider { (YumAudio::ThreadSafeSlider*) &s };
    const auto over { slider->mouseIsOver.get() };
    const auto area { s.getLocalBounds().toFloat() };
    const auto normalVal { jmap (s.getValue(), s.getRange().getStart(), s.getRange().getEnd(), 0., 1.) };
    const auto enabled { slider->isEnabled() };
    
    if (!enabled)
    {
        for (int i = 0; i < 2; i++)
        {
            if (disabled[i])
                disabled[i]->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
        }
    }
    else
    {
        for (int i = 0; i < 2; i++)
        {
            if (bg[i])
                bg[i]->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
        }
        
        auto fillColour { Colour(0xFFEFEFF0).withAlpha(over ? 1.0f : 0.77f) };
        
        {
            Graphics::ScopedSaveState save (g);
            auto transform { dotsMask.getTransformToScaleToFit( area, false, Justification::centred) };
            auto transformedMask { dotsMask };
            transformedMask.applyTransform (transform);
            transformedMask.setUsingNonZeroWinding(false);
            g.reduceClipRegion (transformedMask);
            
            const auto centerXRemoval { area.getWidth() * (0.125f) };
            const auto sideXPadding { area.getWidth() * (0.018f) };
            auto leftArea { area };
            auto rightArea { area };
            leftArea.removeFromRight  ((area.getWidth() * 0.5f) + centerXRemoval);
            rightArea.removeFromLeft  ((area.getWidth() * 0.5f) + centerXRemoval);
            leftArea.removeFromLeft   (sideXPadding);
            rightArea.removeFromRight (sideXPadding);
            leftArea = leftArea.removeFromRight (leftArea.getWidth() * normalVal);
            rightArea = rightArea.removeFromLeft(rightArea.getWidth() * normalVal);
            
           
            g.setColour (fillColour);
            g.fillRect(leftArea);
            g.fillRect(rightArea);
        }
        
     
        auto knobAngle { rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional) };
        
        {
            Graphics::ScopedSaveState save (g);
            
            AffineTransform rotation;
            rotation = rotation.rotated(knobAngle, width * 0.5f, height * 0.5f);
            g.addTransform(rotation);
            indicator->drawWithin(g, area, RectanglePlacement::centred, 1.0f);
        }
        
        {
            Graphics::ScopedSaveState save (g);
            auto transform { arcMask.getTransformToScaleToFit( area, true, Justification::centred) };
            auto transformedMask { arcMask };
            transformedMask.applyTransform (transform);
            transformedMask.setUsingNonZeroWinding(false);
            g.reduceClipRegion (transformedMask);
            
            auto pieSize { area.getHeight() * (1.2) };
            Rectangle<float> pieArea (pieSize, pieSize);
            Point<float> pieCentre (area.getX() + area.getWidth() * 0.5f,
                                    area.getY() + area.getHeight() * 0.5f);

            pieArea.setCentre (pieCentre);
            
            Path pie;
            auto sliderPos { rotaryStartAngle + ((rotaryEndAngle - rotaryStartAngle) * sliderPosProportional) };
            pie.addPieSegment(pieArea, rotaryStartAngle, sliderPos, 0.4f);
            
            g.setColour (fillColour);
            g.fillPath(pie);
        }
    }
    
    

        
}


//==========================================================================
//==========================================================================
ButtonReactiveUIElement::ButtonReactiveUIElement(YumAudio::ThreadSafeButton& b,
                                                       std::unique_ptr<Drawable> onNormal_,
                                                       std::unique_ptr<Drawable> onHover_,
                                                       std::unique_ptr<Drawable> onClick_,
                                                       std::unique_ptr<Drawable> offNormal_,
                                                       std::unique_ptr<Drawable> offHover_,
                                                       std::unique_ptr<Drawable> offClick_)
:

button (b),
onStates    {
                std::unique_ptr<Drawable> (onNormal_.release()),
                std::unique_ptr<Drawable> (onHover_.release()),
                std::unique_ptr<Drawable> (onClick_.release())
            },
offStates    {
                std::unique_ptr<Drawable> (offNormal_.release()),
                std::unique_ptr<Drawable> (offHover_.release()),
                std::unique_ptr<Drawable> (offClick_.release())
            }
{
    button.onMouseEnterExit.add ([&](bool)
    {
        repaint ();
    });
    button.onMouseDownUp.add([&](bool, ModifierKeys)
    {
        repaint ();
    });
}

void ButtonReactiveUIElement::paint (Graphics& g)
{
    const auto mouseOver { button.mouseIsOver.get() };
    const auto mouseDown { button.mouseIsDown.get() };
    const auto toggleState { button.getToggleState() };
    
    auto& drawable
    {
        (!toggleState && offStates[0]) ? offStates[mouseDown ? 2 : mouseOver]
                                       : onStates [mouseDown ? 2 : mouseOver]
    };
    
    jassert (drawable);
    
    if (drawable)
        drawable->drawWithin(g, getLocalBounds().toFloat(), RectanglePlacement::centred, 1.0f);
    
}
//==========================================================================
//==========================================================================
UI::UI (YumAudio::Oscilloscope::Processor& osciProcessor,
    OwnedArray<YumAudio::ThreadSafeSlider>& sliders,
        OwnedArray<YumAudio::ThreadSafeButton>& buttons,
        OwnedArray<ComboBox>& comboBoxes)
:
oscilloscope     (osciProcessor),

sliders             (sliders),
buttons             (buttons),
comboBoxes          (comboBoxes),

tapeDeck            {TapeDeckElement::Left, TapeDeckElement::Right},
tapeSpeedSelector   {{TapeDeckElement::Left,  *comboBoxes[Tape1Speed]},
                     {TapeDeckElement::Right, *comboBoxes[Tape2Speed]}},

lightWay            {{*comboBoxes[Tape1Speed], *buttons[Tape1Reverse]},
                     {*comboBoxes[Tape2Speed], *buttons[Tape2Reverse]}},

powerButtonLAF      {
                        {
                            nullptr,
                            Drawable::createFromImageData(BinaryData::Power_L_Off_Normal_svg,
                                                          BinaryData::Power_L_Off_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_L_Off_Hover_svg,
                                                          BinaryData::Power_L_Off_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_L_Off_Click_svg,
                                                          BinaryData::Power_L_Off_Click_svgSize),
                            nullptr,
                            Drawable::createFromImageData(BinaryData::Power_L_On_Normal_svg,
                                                          BinaryData::Power_L_On_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_L_On_Hover_svg,
                                                          BinaryData::Power_L_On_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_L_On_Click_svg,
                                                          BinaryData::Power_L_On_Click_svgSize)
                        },
                        {
                            nullptr,
                            Drawable::createFromImageData(BinaryData::Power_R_Off_Normal_svg,
                                                          BinaryData::Power_R_Off_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_R_Off_Hover_svg,
                                                          BinaryData::Power_R_Off_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_R_Off_Click_svg,
                                                          BinaryData::Power_R_Off_Click_svgSize),
                            nullptr,
                            Drawable::createFromImageData(BinaryData::Power_R_On_Normal_svg,
                                                          BinaryData::Power_R_On_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_R_On_Hover_svg,
                                                          BinaryData::Power_R_On_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Power_R_On_Click_svg,
                                                          BinaryData::Power_R_On_Click_svgSize)
                        }
                    },
freezeButtonLAF      (
                      nullptr,
                      Drawable::createFromImageData(BinaryData::Freeze_Off_Normal_svg,
                                                    BinaryData::Freeze_Off_Normal_svgSize),
                      Drawable::createFromImageData(BinaryData::Freeze_Off_Hover_svg,
                                                    BinaryData::Freeze_Off_Hover_svgSize),
                      Drawable::createFromImageData(BinaryData::Freeze_Off_Click_svg,
                                                    BinaryData::Freeze_Off_Click_svgSize),
                      nullptr,
                      Drawable::createFromImageData(BinaryData::Freeze_On_Normal_svg,
                                                    BinaryData::Freeze_On_Normal_svgSize),
                      Drawable::createFromImageData(BinaryData::Freeze_On_Hover_svg,
                                                    BinaryData::Freeze_On_Hover_svgSize),
                      Drawable::createFromImageData(BinaryData::Freeze_On_Click_svg,
                                                    BinaryData::Freeze_On_Click_svgSize)
                      ),
baseTimeModeButtonLAF(
                      nullptr,
                      Drawable::createFromImageData(BinaryData::Note_Off_Normal_svg,
                                                    BinaryData::Note_Off_Normal_svgSize),
                      Drawable::createFromImageData(BinaryData::Note_Off_Hover_svg,
                                                    BinaryData::Note_Off_Hover_svgSize),
                      Drawable::createFromImageData(BinaryData::Note_Off_Click_svg,
                                                    BinaryData::Note_Off_Click_svgSize),
                      nullptr,
                      Drawable::createFromImageData(BinaryData::Note_On_Normal_svg,
                                                    BinaryData::Note_On_Normal_svgSize),
                      Drawable::createFromImageData(BinaryData::Note_On_Hover_svg,
                                                    BinaryData::Note_On_Hover_svgSize),
                      Drawable::createFromImageData(BinaryData::Note_On_Click_svg,
                                                    BinaryData::Note_On_Click_svgSize)
                      ),
reverseButtonLAF      {
                        {
                             Drawable::createFromImageData(BinaryData::Reverse_L_Off_Disabled_svg,
                                                           BinaryData::Reverse_L_Off_Disabled_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_Off_Normal_svg,
                                                           BinaryData::Reverse_L_Off_Normal_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_Off_Hover_svg,
                                                           BinaryData::Reverse_L_Off_Hover_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_Off_Click_svg,
                                                           BinaryData::Reverse_L_Off_Click_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_On_Disabled_svg,
                                                           BinaryData::Reverse_L_On_Disabled_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_On_Normal_svg,
                                                           BinaryData::Reverse_L_On_Normal_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_On_Hover_svg,
                                                           BinaryData::Reverse_L_On_Hover_svgSize),
                             Drawable::createFromImageData(BinaryData::Reverse_L_On_Click_svg,
                                                           BinaryData::Reverse_L_On_Click_svgSize)
                        },
                        {
                            Drawable::createFromImageData(BinaryData::Reverse_R_Off_Disabled_svg,
                                                          BinaryData::Reverse_R_Off_Disabled_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_Off_Normal_svg,
                                                          BinaryData::Reverse_R_Off_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_Off_Hover_svg,
                                                          BinaryData::Reverse_R_Off_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_Off_Click_svg,
                                                          BinaryData::Reverse_R_Off_Click_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_On_Disabled_svg,
                                                          BinaryData::Reverse_R_On_Disabled_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_On_Normal_svg,
                                                          BinaryData::Reverse_R_On_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_On_Hover_svg,
                                                          BinaryData::Reverse_R_On_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::Reverse_R_On_Click_svg,
                                                          BinaryData::Reverse_R_On_Click_svgSize)
                          }
                    },
mixSliderLAF        (Drawable::createFromImageData(BinaryData::Mix_BG_svg,
                                                   BinaryData::Mix_BG_svgSize),
                     Drawable::createFromImageData(BinaryData::Mix_Mask_svg,
                                                   BinaryData::Mix_Mask_svgSize),
                     Colour(0xFFEFEFF0)
                     ),
gainKnobLAF         {TapeDeckElement::Left, TapeDeckElement::Right},

feedbackLine            (*buttons[Freeze],
                         Drawable::createFromImageData (BinaryData::Freeze_Line_On_Normal_svg,
                                                        BinaryData::Freeze_Line_On_Normal_svgSize),
                         Drawable::createFromImageData (BinaryData::Freeze_Line_On_Hover_svg,
                                                        BinaryData::Freeze_Line_On_Hover_svgSize),
                         Drawable::createFromImageData (BinaryData::Freeze_Line_On_Click_svg,
                                                        BinaryData::Freeze_Line_On_Click_svgSize),
                         Drawable::createFromImageData (BinaryData::Freeze_Line_Off_Normal_svg,
                                                        BinaryData::Freeze_Line_Off_Normal_svgSize),
                         Drawable::createFromImageData (BinaryData::Freeze_Line_Off_Hover_svg,
                                                        BinaryData::Freeze_Line_Off_Hover_svgSize),
                         Drawable::createFromImageData (BinaryData::Freeze_Line_Off_Click_svg,
                                                        BinaryData::Freeze_Line_Off_Click_svgSize)),

baseTimeLine            (*buttons[BaseTimeMode],
                         Drawable::createFromImageData (BinaryData::Note_Line_Normal_svg,
                                                        BinaryData::Note_Line_Normal_svgSize),
                         Drawable::createFromImageData (BinaryData::Note_Line_Hover_svg,
                                                        BinaryData::Note_Line_Hover_svgSize),
                         Drawable::createFromImageData (BinaryData::Note_Line_Click_svg,
                                                        BinaryData::Note_Line_Click_svgSize))
{

    setOpaque (true);

    YumAudio::UnitLabel::UnitFont labelMainFont
    {
        YumFonts::Strawberry::Regular (), 0.8f,
        -0.06f, 0.07f,
        -0.05f, 0.0f,
        -0.06f, 0.04f
    };
    YumAudio::UnitLabel::UnitFont labelUnitFont
    {
        YumFonts::Strawberry::Regular (), 0.8f,
        -0.06f, 0.07f,
        -0.05f, 0.0f,
        -0.06f, 0.04f,
        Justification::right
    };
    
    YumAudio::UnitLabel::UnitFont dbLabelFont
    {
        YumFonts::Strawberry::Regular (), 0.8f,
        -0.06f, 0.07f,
         0.03f, 0.0f,
        -0.06f, 0.04f,
        Justification::right
    };
    
    YumAudio::UnitLabel::UnitFont labelNotesFont
    {
        YumFonts::Strawberry::Regular (), 0.8f,
        -0.00f, 0.07f,
        -0.05f, 0.0f,
        -0.06f, 0.04f   
    };
    
    YumAudio::UnitLabel::UnitFont labelMsFont
    {
        YumFonts::NaomisHand::Regular(), 0.8f,
        -0.06f, 0.07f,
        -0.06f, -0.05f,
        -0.06f, 0.04f,
        Justification::right
    };
        
    auto setupStandardLabel = [&, labelMainFont, labelMsFont](std::unique_ptr<YumAudio::UnitLabel>& l, YumAudio::ThreadSafeSlider& s, const String& unit, const int maxLength, const String& charRestr, YumAudio::UnitLabel::UnitFont& mainFont, YumAudio::UnitLabel::UnitFont& unitFont)
    {
        l = std::make_unique<YumAudio::UnitLabel>(s, unit, maxLength, charRestr, mainFont, unitFont,
                                                  Drawable::createFromImageData (BinaryData::Number_Frame_Off_Normal_svg,
                                                                                 BinaryData::Number_Frame_Off_Normal_svgSize),
                                                  Drawable::createFromImageData (BinaryData::Number_Frame_Off_Normal_svg,
                                                                                 BinaryData::Number_Frame_Off_Normal_svgSize),
                                                  Drawable::createFromImageData (BinaryData::Number_Frame_On_Hover_svg,
                                                                                 BinaryData::Number_Frame_On_Hover_svgSize),
                                                  Drawable::createFromImageData (BinaryData::Number_Frame_On_Click_svg,
                                                                                 BinaryData::Number_Frame_On_Click_svgSize)
                                                  );
        
        addAndMakeVisible(l.get());
        l->setAlwaysOnTop (true);
    };
    
    setupStandardLabel (tape1AgeLabel        , *sliders[Tape1Age],        "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (tape1BrightnessLabel , *sliders[Tape1Brightness], "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (tape2AgeLabel        , *sliders[Tape2Age],        "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (tape2BrightnessLabel , *sliders[Tape2Brightness], "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (feedbackLabel        , *sliders[FeedbackAmount],  "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (spreadLabel          , *sliders[TapeSpread],      "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (mixLabel             , *sliders[Mix],             "%",    3, "1234567890",   labelMainFont, labelUnitFont);
    setupStandardLabel (tape1GainLabel       , *sliders[Tape1Gain],      "dB",    5, ".-1234567890", labelMainFont, dbLabelFont);
    setupStandardLabel (tape2GainLabel       , *sliders[Tape2Gain],      "dB",    5, ".-1234567890", labelMainFont, dbLabelFont);
    
    baseTimeNotesLabel = std::make_unique<YumAudio::UnitLabel>(*sliders[BaseTimeNotes],
                                                               YumAudio::noteSyncUnit,
                                                               4, "123468/TDtd", labelNotesFont, labelNotesFont,
                                              Drawable::createFromImageData (BinaryData::Number_Frame_Off_Normal_svg,
                                                                             BinaryData::Number_Frame_Off_Normal_svgSize),
                                              Drawable::createFromImageData (BinaryData::Number_Frame_Off_Normal_svg,
                                                                             BinaryData::Number_Frame_Off_Normal_svgSize),
                                              Drawable::createFromImageData (BinaryData::Number_Frame_On_Hover_svg,
                                                                             BinaryData::Number_Frame_On_Hover_svgSize),
                                              Drawable::createFromImageData (BinaryData::Number_Frame_On_Click_svg,
                                                                             BinaryData::Number_Frame_On_Click_svgSize)
                                              );
    addAndMakeVisible(baseTimeNotesLabel.get());
    baseTimeNotesLabel->setAlwaysOnTop (true);
    
    baseTimeMsLabel = std::make_unique<YumAudio::UnitLabel> (*sliders[BaseTimeMs],
                                                             "ms", 3, "1234567890",  labelMainFont, labelMsFont,
                                                             Drawable::createFromImageData (BinaryData::Number_Frame_MS_Off_Normal_svg,
                                                                                            BinaryData::Number_Frame_MS_Off_Normal_svgSize),
                                                             Drawable::createFromImageData (BinaryData::Number_Frame_MS_Off_Normal_svg,
                                                                                            BinaryData::Number_Frame_MS_Off_Normal_svgSize),
                                                             Drawable::createFromImageData (BinaryData::Number_Frame_MS_On_Hover_svg,
                                                                                            BinaryData::Number_Frame_MS_On_Hover_svgSize),
                                                             Drawable::createFromImageData (BinaryData::Number_Frame_MS_On_Click_svg,
                                                                                            BinaryData::Number_Frame_MS_On_Click_svgSize)
                                                             );
    addAndMakeVisible(baseTimeMsLabel.get());
    baseTimeMsLabel->setAlwaysOnTop (true);
    
    addAndMakeVisible (buttons[Tape1Enabled]);
    buttons[Tape1Enabled]->setLookAndFeel (&powerButtonLAF[TapeDeckElement::Left]);
    buttons[Tape1Enabled]->onClick = [&]()
    {
        setTapeDeckEnabled (TapeDeckElement::Left, buttons[Tape1Enabled]->getToggleState());
    };
    setTapeDeckEnabled (TapeDeckElement::Left, buttons[Tape1Enabled]->getToggleState());
    
    addAndMakeVisible (buttons[Tape2Enabled]);
    buttons[Tape2Enabled]->setLookAndFeel (&powerButtonLAF[TapeDeckElement::Right]);
    buttons[Tape2Enabled]->onClick = [&]()
    {
        setTapeDeckEnabled (TapeDeckElement::Right, buttons[Tape2Enabled]->getToggleState());
    };
    setTapeDeckEnabled (TapeDeckElement::Right, buttons[Tape2Enabled]->getToggleState());
    
    addAndMakeVisible (buttons[Tape1Reverse]);
    buttons[Tape1Reverse]->setLookAndFeel (&reverseButtonLAF[TapeDeckElement::Left]);

    addAndMakeVisible (buttons[Tape2Reverse]);
    buttons[Tape2Reverse]->setLookAndFeel (&reverseButtonLAF[TapeDeckElement::Right]);
    
    for (int s = 0; s < TapeDeckElement::NUMSIDES; s++)
    {
        addAndMakeVisible (tapeDeck[s]);
        addAndMakeVisible (tapeSpeedSelector[s]);
        addAndMakeVisible (lightWay[s]);
    }
    
    auto setupArcKnob = [&](Slider* s, LookAndFeel_V4& laf, float rotaryStart)
    {
        addAndMakeVisible (s);
        s->setLookAndFeel (&laf);
        s->setSliderStyle  (Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle (Slider::TextBoxBelow, true, 0, 0);
            Slider::RotaryParameters rotaryParams;
            rotaryParams.startAngleRadians = rotaryStart;
            rotaryParams.endAngleRadians =   (8.66f);
            rotaryParams.stopAtEnd = true;
        s->setRotaryParameters (rotaryParams);
    };
    
    setupArcKnob (sliders[Tape1Age], tapeAgeLAF, 3.8f);
    setupArcKnob (sliders[Tape2Age], tapeAgeLAF, 3.8f);
    setupArcKnob (sliders[Tape1Brightness], tapeBrightnessLAF, 3.8f);
    setupArcKnob (sliders[Tape2Brightness], tapeBrightnessLAF, 3.8f);
    setupArcKnob (sliders[FeedbackAmount], feedbackKnobLAF, 3.89f);
    setupArcKnob (sliders[BaseTimeMs], feedbackKnobLAF, 3.89f);
    setupArcKnob (sliders[BaseTimeNotes], feedbackKnobLAF, 3.89f);
    setupArcKnob (sliders[Tape1Gain], gainKnobLAF[TapeDeckElement::Left], 3.8f);
    setupArcKnob (sliders[Tape2Gain], gainKnobLAF[TapeDeckElement::Right], 3.8f);
    
    addAndMakeVisible(buttons[Freeze]);
    buttons[Freeze]->setLookAndFeel (&freezeButtonLAF);
    
    addAndMakeVisible(buttons[BaseTimeMode]);
    buttons[BaseTimeMode]->setLookAndFeel(&baseTimeModeButtonLAF);
    buttons[BaseTimeMode]->onClick = [&]()
    {
        handleBaseTimeModeChange();
    };
   

    addAndMakeVisible(sliders[Mix]);
    sliders[Mix]->setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
    sliders[Mix]->setLookAndFeel (&mixSliderLAF);
    mixSliderLAF.setSubstractHandleWidthFromBackground (false);
    sliders[Mix]->setTextBoxStyle(Slider::NoTextBox, true, 0, 0);
//    sliders[Mix]->setVelocityBasedMode (true);
//    sliders[Mix]->setVelocityModeParameters (3.5);
    
    setupArcKnob (sliders[TapeSpread], spreadKnobLAF, 3.8f);
//    sliders[TapeSpread]->setVelocityBasedMode (true);
//    sliders[TapeSpread]->setVelocityModeParameters (4.5);
    
    
    handleBaseTimeModeChange ();
    
    addAndMakeVisible (feedbackLine);
    addAndMakeVisible (baseTimeLine);
    
    
    addAndMakeVisible (uiNames);
    uiNames.addComponent (sliders[Mix],              "Mix",       true,  {mixLabel.get()});
    uiNames.addComponent (sliders[FeedbackAmount],   "Feedback",  true,  {feedbackLabel.get(),
                                                                          buttons[Freeze]});
    uiNames.addComponent (sliders[BaseTimeMs],       "Basetime",  true,  {sliders[BaseTimeNotes],
                                                                          baseTimeMsLabel.get(),
                                                                          baseTimeNotesLabel.get(),
                                                                          buttons[BaseTimeMode]});
    uiNames.addComponent (sliders[TapeSpread],       "Spread",    true,   {spreadLabel.get()});
      
    uiNames.addComponent (buttons[Tape1Enabled],     "Tape I",    true);
    uiNames.addComponent (buttons[Tape2Enabled],     "Tape II",   true);
    uiNames.addComponent (buttons[Tape1Reverse],     "Reverse",   true);
    uiNames.addComponent (buttons[Tape2Reverse],     "Reverse",   true);
    uiNames.addComponent (sliders[Tape1Age],         "Age",       true,   {tape1AgeLabel.get()});
    uiNames.addComponent (sliders[Tape2Age],         "Age",       true,   {tape2AgeLabel.get()});
    uiNames.addComponent (sliders[Tape1Brightness],  "Shine",     true,   {tape1BrightnessLabel.get()});
    uiNames.addComponent (sliders[Tape2Brightness],  "Shine",     true,   {tape2BrightnessLabel.get()});
    uiNames.addComponent (buttons[Freeze],           "Freeze",    true);
    uiNames.addComponent (buttons[BaseTimeMode],     "Time Mode", true);
    uiNames.addComponent (sliders[Tape1Gain],        "Gain",      true, {tape1GainLabel.get()} );
    uiNames.addComponent (sliders[Tape2Gain],        "Gain",      true, {tape2GainLabel.get()} );

    uiNames.setTextColours (Colour (0xFF9C9BA7).withAlpha (0.23f),
                            Colour (0xFF9B9AA6),
                            Colour (0xFF9C9BA7).withAlpha(0.13f));

    

    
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
    oscilloscope.setShineImage (ImageCache::getFromMemory (BinaryData::Display_Glanz_png,
                                                           BinaryData::Display_Glanz_pngSize));
    oscilloscope.setSplitLineStereoMode (true);
    oscilloscope.setResolution (0.1f);
    oscilloscope.setIndents ((0.01f), (0.07f));
    oscilloscope.setYTranslation ((0.05f));
    oscilloscope.setDisplayTimeInSeconds (3.5f);
    oscilloscope.setChannelColours ({
        Colour (0xFF50CEAE),    // CH 1 | OV 1
        Colour (0xFF50CEAE),    // CH 1 | OV 2
        Colour (0xFF3E9ACC),    // CH 2 | OV 1
        Colour (0xFF3E9ACC)     // CH 2 | OV 2
    });
    oscilloscope.setFallbackSvgBackground (LOAD_SVG (BinaryData::DisplayBG_Playtime_Fallback_svg));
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

void UI::handleBaseTimeModeChange ()
{
    auto mode { buttons[BaseTimeMode]->getToggleState() }; //false is ms, true is note

    sliders[BaseTimeMs]->setVisible (!mode);
    baseTimeMsLabel->setVisible (!mode);
    
    sliders[BaseTimeNotes]->setVisible (mode);
    baseTimeNotesLabel->setVisible (mode);
}

void UI::setTapeDeckEnabled (const TapeDeckElement::Side& side, const bool enabled)
{
    tapeDeck[side].setEnabled (enabled);
    tapeSpeedSelector[side].setEnabled (enabled);
    lightWay[side].setEnabled (enabled);
    
//    effectLineDisplay.setChannelAlpha (side, enabled ? 1.f : 0.35f);
//    waveFormDisplay.setChannelAlpha   (side, enabled ? 1.f : 0.35f);
    
    if (side == TapeDeckElement::Left)
    {
        oscilloscope.setAlpha(enabled ? 0.35f : 0.05f, 0);
        oscilloscope.setAlpha(enabled ? 1.f : 0.35f, 1);
        
        buttons[Tape1Reverse]->setEnabled (enabled);
        sliders[Tape1Age]->setEnabled (enabled);
        sliders[Tape1Brightness]->setEnabled (enabled);
        sliders[Tape1Gain]->setEnabled (enabled);
        tape1AgeLabel->setEnabled (enabled);
        tape1BrightnessLabel->setEnabled (enabled);
        
    }
    else if (side == TapeDeckElement::Right)
    {
        oscilloscope.setAlpha (enabled ? 0.35f : 0.05f, 2);
        oscilloscope.setAlpha (enabled ? 1.f : 0.35f, 3);
        
        buttons[Tape2Reverse]->setEnabled(enabled);
        sliders[Tape2Age]->setEnabled (enabled);
        sliders[Tape2Brightness]->setEnabled (enabled);
        sliders[Tape2Gain]->setEnabled (enabled);
        tape2AgeLabel->setEnabled (enabled);
        tape2BrightnessLabel->setEnabled (enabled);
    }
    
    repaint ();
}



void UI::setStereoModeEnabled (bool state)
{
//    effectLineDisplay.setNumChannels (int(state) + 1);

//    waveFormDisplay.init (2, //always two, doesn't reflect stereo on this plugin but the 2 tape sides
//                          BinaryData::Display_BG_png,
//                          BinaryData::Display_BG_pngSize,
//                          BinaryData::Display_Glanz_png,
//                          BinaryData::Display_Glanz_pngSize);
    
    sliders[TapeSpread]->setEnabled (state);
    spreadLabel->setVisible (state);
}

const Image UI::getBackgroundImage()
{
    return ImageCache::getFromMemory (BinaryData::Background_png, BinaryData::Background_pngSize);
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

void UI::paint(Graphics& g)
{
    draw(g, getLocalBounds().toFloat());
}


void UI::resized ()
{
    const auto area { getLocalBounds() };



    
//    waveFormDisplay.setBounds (getScaledArea<int>( {553, 107, 524, 303} ));
//    waveFormDisplay.setLineStrength(getHeight() * (0.005f));
//    waveFormDisplay.setIndents (waveFormDisplay.getWidth() * (0.015f),
//                                waveFormDisplay.getHeight() * (0.14f));
//    
    tapeDeck[TapeDeckElement::Left].setBounds  (getScaledArea<int>( {0, 70, 535, 430} ));
    tapeDeck[TapeDeckElement::Right].setBounds  (getScaledArea<int>( {1092, 70, 535, 430} ));
    
    tapeSpeedSelector[TapeDeckElement::Left].setBounds (getScaledArea<int>({ (35), (185), (470), (66)}));
    tapeSpeedSelector[TapeDeckElement::Right].setBounds (getScaledArea<int>({(1125), 185, 470, 66}));
    
    buttons[Tape1Enabled]->setBounds (getScaledArea<int> ({480, 87, 36, 39}));
    buttons[Tape2Enabled]->setBounds (getScaledArea<int> ({(1112), (87), 36, 39}));
    
    buttons[Freeze]->setBounds (getScaledArea<int>({465, 571, 52, 52}));
    buttons[BaseTimeMode]->setBounds (getScaledArea<int>({1075, 531, 106, 67}));
    
    auto reverseButtonSize { (50) };
    buttons[Tape1Reverse]->setBounds (getScaledArea<int>({(249), (110), reverseButtonSize, reverseButtonSize}));
    buttons[Tape2Reverse]->setBounds (getScaledArea<int>({(1343), (110), reverseButtonSize, reverseButtonSize}));
    
    lightWay[TapeDeckElement::Left].setBounds (getScaledArea<int>({114, 110, 320, 90}));
    lightWay[TapeDeckElement::Right].setBounds (getScaledArea<int>({1208, 110, 320, 90}));
    
    sliders[Tape1Age]->setBounds (getScaledArea<int>({19, 254, 207, 207}));
    sliders[Tape2Age]->setBounds (getScaledArea<int>({1111, 254, 207, 207}));
    sliders[Tape1Brightness]->setBounds (getScaledArea<int>({307, 254, 207, 207}));
    sliders[Tape2Brightness]->setBounds (getScaledArea<int>({1398, 254, 207, 207}));
    
    sliders[FeedbackAmount]->setBounds (getScaledArea<int>({599, 456, 180, 180}));
    sliders[BaseTimeMs]->setBounds (getScaledArea<int>({850, 456, 180, 180}));
    sliders[BaseTimeNotes]->setBounds (getScaledArea<int>({850, 456, 180, 180}));
    
    sliders[Mix]->setBounds (getScaledArea<int>({53, 572, 275,15}));
    sliders[TapeSpread]->setBounds (getScaledArea<int>({1263, 539, 356, 99}));
    
    sliders[Tape1Gain]->setBounds (getScaledArea<int>({227, 315, 81, 81}));
    sliders[Tape2Gain]->setBounds (getScaledArea<int>({1318, 315, 81, 81}));
    
    tape1AgeLabel->setBounds (getScaledArea<int> ({(89), 446, 64, 34}));
    tape1BrightnessLabel->setBounds (getScaledArea<int> ({(376), 446, 64, 34}));
    tape1GainLabel->setBounds (getScaledArea<int> ({(236), 446, 64, 34}));
    tape2AgeLabel->setBounds (getScaledArea<int> ({(1183), 446, 64, 34}));
    tape2BrightnessLabel->setBounds (getScaledArea<int> ({(1470), 446, 64, 34}));
    tape2GainLabel->setBounds (getScaledArea<int> ({(1326), 446, 64, 34}));
    feedbackLabel->setBounds (getScaledArea<int> ({655, 525, 64, 34}));
    baseTimeMsLabel->setBounds (getScaledArea<int> ({892, 525, 92, 34}));
    baseTimeNotesLabel->setBounds (getScaledArea<int> ({910, 525, 64, 34}));
    spreadLabel->setBounds (getScaledArea<int> ({1409, 513, 64, 34}));
    mixLabel->setBounds (getScaledArea<int> ({51, 532, 64, 34}));
    
    feedbackLine.setBounds (getScaledArea<int> ({(488), 534, 89, 33}));
    auto baseTimeLineArea { getScaledArea<int> ({(1028), (562), 33, 3}) };
    baseTimeLine.setBounds (baseTimeLineArea);
    
    const auto yumlogoWidth { getWidth () *  (0.13f) };
    const auto yumlogoHeight { yumlogoWidth * yumLogo.getAspectRatio() };
    Rectangle<int> yumlogoArea (getWidth () * (-0.022f),
                               getHeight () *  (-0.035f),
                                yumlogoWidth, yumlogoHeight);
    yumLogo.setBounds (yumlogoArea);
    
    
    const auto pluginLogoWidth { getWidth () *  (0.06f) };
    const auto pluginLogoHeight { pluginLogoWidth * yumLogo.getAspectRatio() };
    Rectangle<int> pluginLogoArea (getWidth () * (0.93f),
                               getHeight () *  (0.015f),
                             pluginLogoWidth, pluginLogoHeight);
    pluginLogo.setBounds (pluginLogoArea);

    const auto uiNamesFont { YumFonts::NaomisHand::Regular().withHeight(getHeight() * (50 / refH)) };
    const auto tapeDeckFont{ YumFonts::NaomisHand::Regular().withHeight(getHeight() * (60 / refH))};
    
    uiNames.setBounds (area);
    uiNames.positionCompText (sliders[Mix],             getScaledArea<int>({53,   596, 55,  65}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[FeedbackAmount],  getScaledArea<int>({625,  608, 127, 65}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[BaseTimeMs],      getScaledArea<int>({878,  608, 127, 65}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[TapeSpread],      getScaledArea<int>({1376, 608, 127, 65}).getCentre(), uiNamesFont);
    uiNames.positionCompText (buttons[Tape1Enabled],    getScaledArea<int>({26,   72,  73,  41}).getCentre(), tapeDeckFont);
    uiNames.positionCompText (buttons[Tape2Enabled],    getScaledArea<int>({1522, 72,  80,  41}).getCentre(), tapeDeckFont);
    uiNames.positionCompText (buttons[Tape1Reverse],    getScaledArea<int>({232,  72,  74,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (buttons[Tape2Reverse],    getScaledArea<int>({1319, 72,  74,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[Tape1Age],        getScaledArea<int>({(100),  397, 38,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[Tape1Brightness], getScaledArea<int>({(383),  397, 48,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[Tape1Gain],       getScaledArea<int>({(247),  397, 38,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[Tape2Age],        getScaledArea<int>({(1194), 397, 38,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[Tape2Brightness], getScaledArea<int>({(1475), 397, 48,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (sliders[Tape2Gain],       getScaledArea<int>({(1327),  397, 38,  33}).getCentre(), uiNamesFont);
    uiNames.positionCompText (buttons[Freeze],          getScaledArea<int>({458,  608, 66,  65}).getCentre(), uiNamesFont);
    uiNames.positionCompText (buttons[BaseTimeMode],    buttons[BaseTimeMode]->getBounds().getCentre().withY(getHeight() * ((640)/refH)), uiNamesFont);

    oscilloscope.setBounds (getScaledArea<int>( {553, 107, 524, 303} ));
    oscilloscope.setLineStrength (getHeight() * (0.006f), 1);
    oscilloscope.setLineStrength (getHeight() * (0.006f), 3);
                              
}




