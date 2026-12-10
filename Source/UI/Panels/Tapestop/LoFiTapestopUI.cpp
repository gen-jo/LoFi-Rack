#include "LoFiTapestopUI.h"

using namespace LoFiTapestopUI;
////==========================================================================
////==========================================================================
SliderReactiveUIElement::SliderReactiveUIElement(YumAudio::ThreadSafeSlider& s,
                                                       std::unique_ptr<Drawable> onNormal_,
                                                       std::unique_ptr<Drawable> onHover_)
:
slider (s),
states    {
                std::unique_ptr<Drawable> (onNormal_.release()),
                std::unique_ptr<Drawable> (onHover_.release())
            }
{
    slider.onMouseEnterExit.add ([&](bool)
    {
        repaint ();
    });

}

void SliderReactiveUIElement::paint (Graphics& g)
{
    const auto mouseOver { slider.mouseIsOver.get() };
   

    auto& drawable
    {
        states [mouseOver]
    };

    jassert (drawable);

    if (drawable)
        drawable->drawWithin(g, getLocalBounds().toFloat(), RectanglePlacement::centred, 1.0f);

}

////==========================================================================
////==========================================================================
PlayStateElement::PlayStateElement (ComboBox& states, YumAudio::ThreadSafeButton& trigger)
:
states (states),
trigger (trigger),
buttonLAF {
                {
                    Drawable::createFromImageData (BinaryData::Play_Off_Normal_svg,
                                                   BinaryData::Play_Off_Normal_svgSize),
                    Drawable::createFromImageData (BinaryData::Play_Off_Hover_svg,
                                                   BinaryData::Play_Off_Hover_svgSize),
                    Drawable::createFromImageData (BinaryData::Play_Off_Click_svg,
                                                   BinaryData::Play_Off_Click_svgSize),
                    Drawable::createFromImageData (BinaryData::Play_On_Normal_svg,
                                                   BinaryData::Play_On_Normal_svgSize),
                    Drawable::createFromImageData (BinaryData::Play_On_Hover_svg,
                                                   BinaryData::Play_On_Hover_svgSize),
                    Drawable::createFromImageData (BinaryData::Play_On_Click_svg,
                                                   BinaryData::Play_On_Click_svgSize)
                },
                {
                    Drawable::createFromImageData (BinaryData::Stop_Off_Normal_svg,
                                                   BinaryData::Stop_Off_Normal_svgSize),
                    Drawable::createFromImageData (BinaryData::Stop_Off_Hover_svg,
                                                   BinaryData::Stop_Off_Hover_svgSize),
                    Drawable::createFromImageData (BinaryData::Stop_Off_Click_svg,
                                                   BinaryData::Stop_Off_Click_svgSize),
                    Drawable::createFromImageData (BinaryData::Stop_On_Normal_svg,
                                                   BinaryData::Stop_On_Normal_svgSize),
                    Drawable::createFromImageData (BinaryData::Stop_On_Hover_svg,
                                                   BinaryData::Stop_On_Hover_svgSize),
                    Drawable::createFromImageData (BinaryData::Stop_On_Click_svg,
                                                   BinaryData::Stop_On_Click_svgSize)
                }
            }
{
    for (int b = 0; b < NUMSTATES; b++)
    {
        auto& button = buttons[b];
        addAndMakeVisible(button);
        button.setLookAndFeel (&buttonLAF[b]);

        button.onMouseDownUp.add( [&, b, but = &button](bool down, ModifierKeys)
        {
            if (down)
            {
                states.setSelectedItemIndex (b, sendNotificationSync);
                trigger.setToggleState(true, sendNotification);
            
            }
            else
            {
                trigger.setToggleState(false, sendNotification);
            }
            comboBoxChanged(&states);
        });
    }
    states.addListener (this);
    comboBoxChanged (&states);
}

PlayStateElement::~PlayStateElement ()
{
    for (int b = 0; b < NUMSTATES; b++)
    {
        auto& button = buttons[b];
        button.setLookAndFeel(nullptr);
    }
}

bool PlayStateElement::isPlaying ()
{
    return states.getSelectedItemIndex() == Play;
}

void PlayStateElement::comboBoxChanged (ComboBox *comboBoxThatHasChanged)
{
    const auto index  { states.getSelectedItemIndex() };
    jassert (index >= 0);
    if (index < 0) return;
    
    buttons[index].setToggleState (true, dontSendNotification);
    buttons [(index+1) %2].setToggleState (false, dontSendNotification);
    
    if (onPlayStateChanged)
        onPlayStateChanged (isPlaying ());
}

void PlayStateElement::paint (Graphics& g)
{
//    g.setColour (Colours::red);
//    g.drawRect (getLocalBounds());
}

void PlayStateElement::resized ()
{
    const auto buttonSize { getHeight () };
    auto area { getLocalBounds() };
    Rectangle<int> playButtonArea (area.removeFromLeft (buttonSize));
    Rectangle<int> stopButtonArea (area.removeFromRight (buttonSize));
    buttons[Play].setBounds (playButtonArea);
    buttons[Stop].setBounds (stopButtonArea);
}

//==============================================================================
//==============================================================================
TapeReels::TapeReels ()
{
#if UseSvgReels
    reel[0] = Drawable::createFromImageData(BinaryData::Reel_Left_svg,
                                            BinaryData::Reel_Left_svgSize);
    reel[1] = Drawable::createFromImageData(BinaryData::Reel_Right_svg,
                                            BinaryData::Reel_Right_svgSize);
#endif
    tape = Drawable::createFromImageData(BinaryData::Reel_Line_svg,
                                         BinaryData::Reel_Line_svgSize);

    reelImage[0] = ImageCache::getFromMemory(BinaryData::Reel_Left_png,
        BinaryData::Reel_Left_pngSize);
    reelImage[1] = ImageCache::getFromMemory(BinaryData::Reel_Right_png,
        BinaryData::Reel_Right_pngSize);
    
    currentRotationSpeed.reset (framerate, 0.1f);
    
    startTimerHz (framerate);
}

void TapeReels::feedBuffer (const AudioBuffer<float>& buffer)
{
 //   currentRotationSpeed.setTargetValue (jmap (buffer.getSample(0, 0), -1.f, 1.f, 0.f, 1.f));
}

void TapeReels::feedDrawingValue(const float f) noexcept
{
    currentRotationSpeed.setTargetValue(jmap(f, -1.f, 1.f, 0.f, 1.f));
}

void TapeReels::timerCallback ()
{
    const auto rotSpeed { currentRotationSpeed.getNextValue() };
    
    for (int s = 0; s < NumSides; s++)
    {
      
        rotation[s].set (rotation[s].get() + (maxRotationSpeed[s] * rotSpeed));
        if (rotation[s].get() >= MathConstants<float>::twoPi)
            rotation[s].set(0.f);
    }
    
    repaint ();
}

void TapeReels::draw(Graphics& g, Rectangle<float> r)
{
    Rectangle<float> tapeReelArea[NumSides];
    auto area = r;
    tapeReelArea[0] = area.removeFromLeft(area.getHeight());
    tapeReelArea[1] = area.removeFromRight(area.getHeight());

    Rectangle<float> tapeArea;
    const auto tapeHeight = parentHeight.get() * (4.86f / UI::refH);
    const auto tapeWidth = parentWidth.get() * (181 / UI::refW);
    tapeArea = Rectangle<float>(tapeWidth, tapeHeight);
    tapeArea.setCentre(r.getCentreX(), r.getHeight() * (0.1f));

    if (tape)
       tape->drawWithin(g, tapeArea, RectanglePlacement::stretchToFit, 1.0f);
    for (int s = 0; s < NumSides; s++)
    {
        Graphics::ScopedSaveState save(g);
        g.addTransform(AffineTransform().rotated(rotation[s].get(), tapeReelArea[s].getCentreX(), tapeReelArea[s].getCentreY()));
#if UseSvgReels
        reel[s]->drawWithin(g, tapeReelArea[s], RectanglePlacement::centred, 1.0f);
#else
        g.drawImage(reelImage[s], tapeReelArea[s], RectanglePlacement::centred);
#endif
    }
}

void TapeReels::paint (Graphics& g)
{
    draw(g, getLocalBounds().toFloat());
}

void TapeReels::resized ()
{
    auto area { getLocalBounds().toFloat() };

    parentHeight.set(getParentComponent()->getHeight());
    parentWidth.set(getParentComponent()->getWidth());
}

////==========================================================================
////==========================================================================
TimeKnobLAF::TimeKnobLAF ()
:
RoundedRotaryArcLAF (Drawable::createFromImageData (BinaryData::Knob_BG_svg,
                                                    BinaryData::Knob_BG_svgSize),
                     Drawable::createFromImageData (BinaryData::Knob_BG_Mask_svg,
                                                    BinaryData::Knob_BG_Mask_svgSize),
                     nullptr, 0,
                     Colour (0xFF333333), Colour(0xFF333333), Colour (0xFF333333))
{
    indicator = Drawable::createFromImageData (BinaryData::Knob_Indicator_svg,
                                               BinaryData::Knob_Indicator_svgSize);
}

void TimeKnobLAF::drawAdditionalStuff (Graphics &g, Slider &s, bool over, bool down, Rectangle<float> area, float sliderPosProportional, float rotaryStartAngle, float rotaryEndAngle)
{
    
    Graphics::ScopedSaveState save (g);
    g.addTransform (AffineTransform().rotated ((rotaryEndAngle-rotaryStartAngle) * sliderPosProportional, area.getCentreX(), area.getCentreY()));
    indicator->drawWithin(g, area, RectanglePlacement::centred, 1.f);

}
////==========================================================================
////==========================================================================
PlayStateElement::ButtonLAF::ButtonLAF (std::unique_ptr<Drawable> offNormal,
                                         std::unique_ptr<Drawable> offHover,
                                         std::unique_ptr<Drawable> offClick,
                                         std::unique_ptr<Drawable> onNormal,
                                         std::unique_ptr<Drawable> onHover,
                                         std::unique_ptr<Drawable> onClick)
: DrawableButtonLAF (nullptr,
                     std::unique_ptr<Drawable> (offNormal.release()),
                     std::unique_ptr<Drawable> (offHover.release()),
                     std::unique_ptr<Drawable> (offClick.release()),
                     nullptr,
                     std::unique_ptr<Drawable> (onNormal.release()),
                     std::unique_ptr<Drawable> (onHover.release ()),
                     std::unique_ptr<Drawable> (onClick.release ()))
{

}

////==========================================================================
////==========================================================================
ShapeButtons::ShapeButtons (ComboBox& curveType)
:
curveType (curveType)
{
    curveType.addListener (this);
    
    bgBox = Drawable::createFromImageData (BinaryData::Line_Flux_Shape_svg,
                                           BinaryData::Line_Flux_Shape_svgSize);
    
    leftIcon[0][0] = ImageCache::getFromMemory (BinaryData::Shape_L_Line_Off_Normal_png,
                                                BinaryData::Shape_L_Line_Off_Normal_pngSize);
    leftIcon[0][1] = ImageCache::getFromMemory (BinaryData::Shape_L_Line_Off_Hover_png,
                                                BinaryData::Shape_L_Line_Off_Hover_pngSize);
    leftIcon[0][2] = ImageCache::getFromMemory (BinaryData::Shape_L_Line_Off_Click_png,
                                                BinaryData::Shape_L_Line_Off_Click_pngSize);
    leftIcon[1][0] = ImageCache::getFromMemory (BinaryData::Shape_L_Line_On_Normal_png,
                                                BinaryData::Shape_L_Line_On_Normal_pngSize);
    leftIcon[1][1] = ImageCache::getFromMemory (BinaryData::Shape_L_Line_On_Hover_png,
                                                BinaryData::Shape_L_Line_On_Hover_pngSize);
    leftIcon[1][2] = ImageCache::getFromMemory (BinaryData::Shape_L_Line_On_Click_png,
                                                BinaryData::Shape_L_Line_On_Click_pngSize);
    
    rightIcon[0][0] = ImageCache::getFromMemory (BinaryData::Shape_C_Line_Off_Normal_png,
                                                 BinaryData::Shape_C_Line_Off_Normal_pngSize);
    rightIcon[0][1] = ImageCache::getFromMemory (BinaryData::Shape_C_Line_Off_Hover_png,
                                                 BinaryData::Shape_C_Line_Off_Hover_pngSize);
    rightIcon[0][2] = ImageCache::getFromMemory (BinaryData::Shape_C_Line_Off_Click_png,
                                                 BinaryData::Shape_C_Line_Off_Click_pngSize);
    rightIcon[1][0] = ImageCache::getFromMemory (BinaryData::Shape_C_Line_On_Normal_png,
                                                 BinaryData::Shape_C_Line_On_Normal_pngSize);
    rightIcon[1][1] = ImageCache::getFromMemory (BinaryData::Shape_C_Line_On_Hover_png,
                                                 BinaryData::Shape_C_Line_On_Hover_pngSize);
    rightIcon[1][2] = ImageCache::getFromMemory (BinaryData::Shape_C_Line_On_Click_png,
                                                 BinaryData::Shape_C_Line_On_Click_pngSize);
    
    centreHandle[0][0] = Drawable::createFromImageData (BinaryData::Shape_L_Normal_svg,
                                                        BinaryData::Shape_L_Normal_svgSize);
    centreHandle[0][1] = Drawable::createFromImageData (BinaryData::Shape_L_Hover_svg,
                                                        BinaryData::Shape_L_Hover_svgSize);
    centreHandle[0][2] = Drawable::createFromImageData (BinaryData::Shape_L_Click_svg,
                                                        BinaryData::Shape_L_Click_svgSize);
    centreHandle[1][0] = Drawable::createFromImageData (BinaryData::Shape_C_Normal_svg,
                                                        BinaryData::Shape_C_Normal_svgSize);
    centreHandle[1][1] = Drawable::createFromImageData (BinaryData::Shape_C_Hover_svg,
                                                        BinaryData::Shape_C_Hover_svgSize);
    centreHandle[1][2] = Drawable::createFromImageData (BinaryData::Shape_C_Click_svg,
                                                        BinaryData::Shape_C_Click_svgSize);
    
    comboBoxChanged (&curveType);
}

void ShapeButtons::timerCallback ()
{
    auto goingUp = fadingUp;
        
    if (goingUp && fade < 1.f)
    {
        fade += fadeInc;
    }
    else if (!goingUp && fade > 0.f)
    {
        fade -= fadeInc;
    }
    
    if (fade <= 0.f || fade >= 1.f)
    {
        fadeActive = false;
        fade = jlimit (0.f, 1.f, fade);
    }

    
    if (!fadeActive)
        stopTimer ();
    
    repaint ();
}

void ShapeButtons::comboBoxChanged (ComboBox *comboBoxThatHasChanged)
{
    state.set (curveType.getSelectedItemIndex());
    repaint ();
}

void ShapeButtons::mouseEnter (const MouseEvent& e)
{
    mouseMove (e);
}

void ShapeButtons::mouseExit (const MouseEvent& e)
{
    mouseMove (e);
}

void ShapeButtons::mouseMove (const MouseEvent& e)
{
    const auto pos { e.getPosition() };
    mouseIsOver[0].set (leftClickArea.contains(pos));
    mouseIsOver[1].set (centreClickArea.contains(pos));
    mouseIsOver[2].set (rightClickArea.contains(pos));
    
    const auto overAny = mouseIsOver[0].get () || mouseIsOver[1].get() || mouseIsOver[2].get();
    if (overAny)
    {
        if (fadeActive && !fadingUp)
        {
            fade = 0;
            fadeActive = false;
        }
        if (!fadeActive && fade < 1.f)
        {
            fadingUp = true;
            fadeActive = true;
            startTimerHz(30);
        }
    }
    else
    {
        if (fadeActive && fadingUp)
        {
            fade = 1;
            fadeActive = false;
        }
        
        if (!fadeActive && fade > 0.f)
        {
            fadingUp = false;
            fadeActive = true;
            startTimerHz(30);
        }
    }
    repaint ();
}

void ShapeButtons::mouseDown (const MouseEvent& e)
{
    const auto pos { e.getPosition() };
    mouseIsDown[0].set (leftClickArea.contains(pos));
    mouseIsDown[1].set (centreClickArea.contains(pos));
    mouseIsDown[2].set (rightClickArea.contains(pos));
    
    if (mouseIsDown[1].get())
        curveType.setSelectedItemIndex (!curveType.getSelectedItemIndex(), sendNotificationSync);
    else
        curveType.setSelectedItemIndex (mouseIsDown[2].get (), sendNotificationSync);
    
    repaint ();
}

void ShapeButtons::mouseUp (const MouseEvent& e)
{
    mouseIsDown[0].set (false);
    mouseIsDown[1].set (false);
    mouseIsDown[2].set (false);
    repaint ();
}

void ShapeButtons::paint (Graphics& g)
{
    bgBox->drawWithin (g, getLocalBounds().toFloat(), RectanglePlacement::stretchToFit, 1.0f);
    g.drawImage (leftIcon [!state.get()][mouseIsDown[0].get() ? 2 : mouseIsOver[0].get()], leftIconArea, RectanglePlacement::centred);
    g.drawImage (rightIcon [state.get()][mouseIsDown[2].get() ? 2 : mouseIsOver[2].get()], rightIconArea, RectanglePlacement::centred);
    centreHandle[state.get()][mouseIsDown[1].get() ? 2 : mouseIsOver[1].get()]->drawWithin(g, centreIconArea, RectanglePlacement::centred, 1.f);

    const auto highlightedText = mouseIsOver[0].get() ? 0 : mouseIsOver[1].get() ? 1 : mouseIsOver[2].get() ? 2 : -1;
    const auto regularColour = Colour (0xFF4D4D4D);
    const auto highlightColour = regularColour.interpolatedWith (Colour (0xFF2A2A26), fade);
    
    for (int i = 0; i < 3; i++)
    {
        const auto font = YumFonts::NaomisHand::Regular().withHeight(textArea[i].getHeight());
        Colour c = regularColour;
       
        if (i == highlightedText)
        {
            c = highlightColour;
        }
    
        g.setFont (font);
        g.setColour (c);
        g.drawText (names[i], textArea[i], Justification::centred, false);
    }
}

void ShapeButtons::resized ()
{
    const auto area { getLocalBounds() };
    const auto centrePieceWidth { getWidth() * (0.25f) };
    centreClickArea = Rectangle<int> (centrePieceWidth, getHeight());
    centreClickArea.setCentre (area.getCentre());
    leftClickArea = area;
    leftClickArea = leftClickArea.removeFromLeft (centreClickArea.getX());
    rightClickArea = area;
    rightClickArea = rightClickArea.removeFromRight (centreClickArea.getX());
    
    centreClickArea = centreClickArea.reduced (area.getHeight() * 0.1f);
    leftClickArea = leftClickArea.reduced (area.getHeight() * 0.1f);
    rightClickArea = rightClickArea.reduced (area.getHeight() * 0.1f);
    
    leftIconArea = leftClickArea.toFloat().removeFromBottom (leftClickArea.getHeight() * (0.85f)).translated (0, getHeight() * (0.1));
    centreIconArea = centreClickArea.toFloat().removeFromBottom (centreClickArea.getHeight() * (0.43f)).translated (0, getHeight() * (0.));
    rightIconArea = rightClickArea.toFloat().removeFromBottom (rightClickArea.getHeight() * (0.85f)).translated (0, getHeight() * (0.1));
    
    const auto textSmallHeight { getHeight() * (0.4) };
    const auto textLargeHeight { getHeight() * (0.5) } ;
    const auto smallFont = YumFonts::NaomisHand ().Regular().withHeight (textSmallHeight);
    const auto largeFont = YumFonts::NaomisHand ().Regular().withHeight (textLargeHeight);
    textArea[0] = Rectangle<float> (smallFont.getStringWidthFloat(names[0]), textSmallHeight);
    textArea[1] = Rectangle<float> (largeFont.getStringWidthFloat(names[1]), textLargeHeight);
    textArea[2] = Rectangle<float> (smallFont.getStringWidthFloat(names[2]), textSmallHeight);
    
    const auto smallTextY = getHeight() * (0.22);
    const auto largeTextY = getHeight() * (0.2);
    textArea[0].setCentre (leftIconArea.getCentreX(), smallTextY);
    textArea[1].setCentre (centreIconArea.getCentreX(), largeTextY);
    textArea[2].setCentre (rightIconArea.getCentreX(), smallTextY);
}

////==========================================================================
////==========================================================================
UnitsOverlay::UnitsOverlay ()
{
    setInterceptsMouseClicks (false, false);
}

void UnitsOverlay::setMsVisible (bool state, bool state2)
{
    msVisible[0] = state;
    msVisible[1] = state2;
    repaint ();
}

void UnitsOverlay::paint (Graphics &g)
{
    g.setColour (Colour(0xFF1A1A1A));

    if (msVisible[0])
    {
        g.setFont (YumFonts::BergenText::Regular().withHeight(textAreas[0].getHeight() * 0.95));
        g.drawText (units[0], textAreas[0], Justification::left, false);
    }
    
    if (msVisible[1])
    {
        g.setFont (YumFonts::BergenText::Regular().withHeight(textAreas[1].getHeight() * 0.95));
        g.drawText (units[1], textAreas[1], Justification::left, false);
    }

    for (int i = 2; i < units.size(); i++)
    {
        g.setFont (YumFonts::BergenText::Regular().withHeight(textAreas[i].getHeight() * 0.95));
        g.drawText (units[i], textAreas[i], Justification::left, false);
    }
    
}

void UnitsOverlay::resized ()
{
    const auto ui = static_cast<UI*> ( getParentComponent() );
    textAreas[0] = ui->getScaledArea<int> ({169,  (416), 26,  (23)});
    textAreas[1] = ui->getScaledArea<int> ({469,  (416), 26,  (23)});
    textAreas[2] = ui->getScaledArea<int> ({(1388), (179), (19), (25)});
    textAreas[3] = ui->getScaledArea<int> ({(1249), (322), (19), (25)});
    textAreas[4] = ui->getScaledArea<int> ({(1525), (322), (19), (25)});
}

////==========================================================================
////==========================================================================
UI::UI (YumAudio::Oscilloscope::Processor& osciProcessor,
    OwnedArray<YumAudio::ThreadSafeSlider>& sliders,
        OwnedArray<YumAudio::ThreadSafeButton>& buttons,
        OwnedArray<ComboBox>& comboBoxes)
:
oscilloscope     (osciProcessor),

sliders             (sliders),
buttons             (buttons),
comboBoxes          (comboBoxes),

playStateElement    (*comboBoxes[Playback], *buttons[Trigger]),
shapeButtons        (*comboBoxes[CurveType]),

timeModeButtonLAF   {
                        {
                            nullptr,
                            Drawable::createFromImageData(BinaryData::TimeMode_Play_Time_Normal_svg,
                                                          BinaryData::TimeMode_Play_Time_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Play_Time_Hover_svg,
                                                          BinaryData::TimeMode_Play_Time_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Play_Time_Click_svg,
                                                          BinaryData::TimeMode_Play_Time_Click_svgSize),
                            nullptr,
                            Drawable::createFromImageData(BinaryData::TimeMode_Play_Note_Normal_svg,
                                                          BinaryData::TimeMode_Play_Note_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Play_Note_Hover_svg,
                                                          BinaryData::TimeMode_Play_Note_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Play_Note_Click_svg,
                                                          BinaryData::TimeMode_Play_Note_Click_svgSize)
                        },
                        {
                            nullptr,
                            Drawable::createFromImageData(BinaryData::TimeMode_Stop_Time_Normal_svg,
                                                          BinaryData::TimeMode_Stop_Time_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Stop_Time_Hover_svg,
                                                          BinaryData::TimeMode_Stop_Time_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Stop_Time_Click_svg,
                                                          BinaryData::TimeMode_Stop_Time_Click_svgSize),
                            nullptr,
                            Drawable::createFromImageData(BinaryData::TimeMode_Stop_Note_Normal_svg,
                                                          BinaryData::TimeMode_Stop_Note_Normal_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Stop_Note_Hover_svg,
                                                          BinaryData::TimeMode_Stop_Note_Hover_svgSize),
                            Drawable::createFromImageData(BinaryData::TimeMode_Stop_Note_Click_svg,
                                                          BinaryData::TimeMode_Stop_Note_Click_svgSize)
                        }
                    },

fluxSliderLAF       {
                        Drawable::createFromImageData (BinaryData::Flux_BG_svg, BinaryData::Flux_BG_svgSize),
                        nullptr,
                        Colours::transparentBlack,
                        Drawable::createFromImageData (BinaryData::Flux_Knob_svg, BinaryData::Flux_Knob_svgSize)
                    },
dustMuffleLAF       {
                        Drawable::createFromImageData (BinaryData::MuffleSlider_BG_svg, BinaryData::MuffleSlider_BG_svgSize),
                        Drawable::createFromImageData (BinaryData::MuffleSlider_Mask_svg, BinaryData::MuffleSlider_Mask_svgSize),
                        Colour (0xFF333333),
                        Drawable::createFromImageData (BinaryData::MuffleSlider_Handle_svg, BinaryData::MuffleSlider_Handle_svgSize)
                    },

muffleIcon          {
                        *sliders[Muffle],
                        Drawable::createFromImageData (BinaryData::Muffle_Icon_Normal_svg,
                                                       BinaryData::Muffle_Icon_Normal_svgSize),
                        Drawable::createFromImageData (BinaryData::Muffle_Icon_Hover_svg,
                                                       BinaryData::Muffle_Icon_Hover_svgSize)
                    },
dustIcon          {
                        *sliders[Dust],
                        Drawable::createFromImageData (BinaryData::Dust_Icon_Normal_svg,
                                                       BinaryData::Dust_Icon_Normal_svgSize),
                        Drawable::createFromImageData (BinaryData::Dust_Icon_Hover_svg,
                                                       BinaryData::Dust_Icon_Hover_svgSize)
                    }
                     
{

    setOpaque (true);

    YumAudio::UnitLabel::UnitFont labelMainFont
    {
        YumFonts::BergenText::Regular (),
        1.f,           /// float heightNormal,
        -0.0f, 0.0f,  /// float xTransNumber, float yTransNumber,
        -0.0f, 0.0f,   /// float xTransUnit, float yTransUnit,
        0.03f, -0.04f,   /// float xTransEditor, float yTransEditor
        Justification::centred
    };

    Array<Colour> labelColours
    {
        Colour (0xFFCCCCCC),
        Colour (0xFFCCCCCC),
        Colour (0xFFE6E6E6),
        Colour (0xFFE6E6E6)
    };
    
    fluxLabel = std::make_unique<YumAudio::UnitLabel> (*sliders[Flux], "", 3, "1234567890", labelMainFont, labelMainFont,
                                                       nullptr,
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize),
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize),
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize));
    addAndMakeVisible (fluxLabel.get());
    fluxLabel->setTextColours (labelColours);
    
    muffleLabel = std::make_unique<YumAudio::UnitLabel> (*sliders[Muffle], "", 3, "1234567890", labelMainFont, labelMainFont,
                                                       nullptr,
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize),
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize),
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize));
    addAndMakeVisible (muffleLabel.get());
    muffleLabel->setTextColours (labelColours);
    
    dustLabel = std::make_unique<YumAudio::UnitLabel> (*sliders[Dust], "", 3, "1234567890", labelMainFont, labelMainFont,
                                                       nullptr,
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize),
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize),
                                                       Drawable::createFromImageData(BinaryData::Flux_Box_svg,
                                                                                     BinaryData::Flux_Box_svgSize));
    addAndMakeVisible (dustLabel.get());
    dustLabel->setTextColours (labelColours);
    
    int sliderIndexForLabel { SliderParameters::StartTime_Time };
    for (int s = 0; s < TapeReels::NumSides; s++)
    {
        for (int n = 0; n < 2; n++) //for notes/ms
        {
            timeLabel[s][n] = std::make_unique<YumAudio::UnitLabel>(*sliders[sliderIndexForLabel++],
                                                                    n != 0 ? YumAudio::noteSyncUnit : "",
                                                                    5,
                                                                    n != 0 ? "1234567890DTdt/" : "1234567890",
                                                                    labelMainFont, labelMainFont,
                                                                    nullptr,
                                                                    Drawable::createFromImageData(BinaryData::Start_Stop_Box_BG_svg,
                                                                                                  BinaryData::Start_Stop_Box_BG_svgSize),
                                                                    Drawable::createFromImageData(BinaryData::Start_Stop_Box_BG_svg,
                                                                                                  BinaryData::Start_Stop_Box_BG_svgSize),
                                                                    Drawable::createFromImageData(BinaryData::Start_Stop_Box_BG_svg,
                                                                                                  BinaryData::Start_Stop_Box_BG_svgSize));
            
            addAndMakeVisible(timeLabel[s][n].get());
            timeLabel[s][n]->setTextColours (labelColours);
        }
        
    }
    
    
    addAndMakeVisible (tapeReels);
    addAndMakeVisible (playStateElement);
    
    addAndMakeVisible (shapeButtons);
    
    for (auto& s : sliders)
    {
        addAndMakeVisible (s);
        s->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle(Slider::NoTextBox, true, 0, 0);
    }
    
    for (auto& b : buttons)
    {
        addAndMakeVisible (b);
    }
    
    
    timeModeButtonLAF[TapeReels::Left].setRectanglePlacement(RectanglePlacement::stretchToFit);
    timeModeButtonLAF[TapeReels::Right].setRectanglePlacement(RectanglePlacement::stretchToFit);
    
    sliders[StartTime_Notes]->setLookAndFeel (&timeKnobLAF);
    sliders[StopTime_Notes]->setLookAndFeel  (&timeKnobLAF);
    sliders[StartTime_Time]->setLookAndFeel  (&timeKnobLAF);
    sliders[StopTime_Time]->setLookAndFeel   (&timeKnobLAF);
    sliders[Flux]->setLookAndFeel            (&fluxSliderLAF);
    
    dustMuffleLAF.setBgRectanglePlacement      (RectanglePlacement::stretchToFit);
    sliders[Dust]->setLookAndFeel            (&dustMuffleLAF);
    sliders[Muffle]->setLookAndFeel          (&dustMuffleLAF);
    
    buttons[StartTimeMode]->setLookAndFeel (&timeModeButtonLAF[TapeReels::Left]);
    buttons[StopTimeMode]-> setLookAndFeel (&timeModeButtonLAF[TapeReels::Right]);

    buttons[StartTimeMode]->onClick = [&]()
    {
        handleBaseTimeModeChange ();
    };
    buttons[StopTimeMode]->onClick = [&]()
    {
        handleBaseTimeModeChange ();
    };
    handleBaseTimeModeChange();
    
    fluxBgBox = Drawable::createFromImageData (BinaryData::Line_Flux_Shape_svg,
                                               BinaryData::Line_Flux_Shape_svgSize);
    muffleDustBgBox = Drawable::createFromImageData (BinaryData::Line_Flux_Shape_svg,
                                                     BinaryData::Line_Flux_Shape_svgSize);
    
    tapeLines = Drawable::createFromImageData (BinaryData::Line_Tapes_svg,
                                               BinaryData::Line_Tapes_svgSize);
    
    topMenuLine = Drawable::createFromImageData(BinaryData::Line_Top_Menu_svg,
                                                BinaryData::Line_Top_Menu_svgSize);

    addAndMakeVisible (muffleIcon);
    addAndMakeVisible (dustIcon);
    
    addAndMakeVisible (unitsOverlay);
    
    addAndMakeVisible (uiNames);
    uiNames.setTextColours(Colour (0xFF4D4D4D), Colour (0xFF2A2A26), Colours::transparentBlack);
    uiNames.addComponent   (sliders[StartTime_Time],    "Start    Time",  true, {
                                                                                    timeLabel[TapeReels::Left][0].get(),
                                                                                    timeLabel[TapeReels::Left][1].get(),
                                                                                    sliders[StartTime_Notes]
                                                                                });
    uiNames.addComponent   (sliders[StopTime_Time],    "Stop     Time",  true, {
                                                                                    timeLabel[TapeReels::Right][0].get(),
                                                                                    timeLabel[TapeReels::Right][1].get(),
                                                                                    sliders[StopTime_Notes]
                                                                                    });
    uiNames.addComponent   (buttons[StartTimeMode],    "Time\nMode",  true,     {   buttons[StopTimeMode]   });
    uiNames.addComponent   (sliders[Flux],             "Flux",        true,     { fluxLabel.get() });
    uiNames.addComponent   (sliders[Dust],             "Dust",        true,     { dustLabel.get() });
    uiNames.addComponent   (sliders[Muffle],           "Muffle",      true,     { muffleLabel.get() });

//    addAndMakeVisible (waveFormDisplay);
//    waveFormDisplay.setSplitLineStereoMode (false);
//    waveFormDisplay.setChannelColours (Colour (0xFFBF2217), Colour (0x00000000));
//    waveFormDisplay.setFullWaveFormDrawingEnabled(false);
//    waveFormDisplay.init (BinaryData::Display_BG_png,
//                          BinaryData::Display_BG_pngSize,
//                          BinaryData::Display_Glanz_png,
//                          BinaryData::Display_Glanz_pngSize);
//    waveFormDisplay.setNumChannels (1);



    addAndMakeVisible (yumLogo);
    yumLogo.setStillImageAlpha (0.85f);
    yumLogo.onClick = [&]()
    {
        if (onYumLogoClicked) onYumLogoClicked ();
    };
    addAndMakeVisible (pluginLogo);
    pluginLogo.setManualData (YUM_LOAD_MANUAL_FROM_BINARY_DATA);


    playStateElement.onPlayStateChanged = [&](bool playing)
    {
        oscilloscope.getChannelInfo().setValueOnNoInputForAll (playing ? 1 : -1);
    };
    
    addAndMakeVisible (oscilloscope);
    oscilloscope.setBgImage (ImageCache::getFromMemory (BinaryData::Display_BG_png,
                                                        BinaryData::Display_BG_pngSize));
    oscilloscope.setShineImage (ImageCache::getFromMemory (BinaryData::Display_Glanz_png,
                                                           BinaryData::Display_Glanz_pngSize));
    oscilloscope.setSplitLineStereoMode (false);
    oscilloscope.setResolution (0.1f);
    oscilloscope.setDisplayTimeInSeconds (3.5f);
    oscilloscope.setChannelColours({Colour (0xFFBF2217)});
    oscilloscope.getChannelInfo().setValueOnNoInputForAll (playStateElement.isPlaying() ? 1 : -1);

    oscilloscope.setIndents ((0.027f), (0.1f));
    oscilloscope.setYTranslation ((0.02f));

    oscilloscope.setFallbackSvgBackground (LOAD_SVG (BinaryData::DisplayBG_Tapestop_Fallback_svg));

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

void UI::feedDrawingValue(const float f) noexcept
{
    tapeReels.feedDrawingValue(f);
}

void UI::handleBaseTimeModeChange ()
{
    const auto startMode { buttons[StartTimeMode]->getToggleState() };
    const auto stopMode { buttons[StopTimeMode]->getToggleState() };
    
    sliders[StartTime_Time]->setVisible(!startMode);
    sliders[StartTime_Notes]->setVisible(startMode);
    
    sliders[StopTime_Time]->setVisible(!stopMode);
    sliders[StopTime_Notes]->setVisible(stopMode);
    

    timeLabel[TapeReels::Left][0/*ms*/]->setVisible(!startMode);
    timeLabel[TapeReels::Left][1/*notes*/]->setVisible(startMode);
    timeLabel[TapeReels::Right][0/*ms*/]->setVisible(!stopMode);
    timeLabel[TapeReels::Right][1/*notes*/]->setVisible(stopMode);
    
    unitsOverlay.setMsVisible (!startMode, !stopMode);
}


void UI::feedDisplayBuffer (const int index, const AudioBuffer<float>& buffer)
{
    tapeReels.feedBuffer (buffer);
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
    const auto height = area.getHeight();
    g.fillAll(Colour(0xFF1A1A1A));
    g.drawImage(getBackgroundImage(), area, RectanglePlacement::stretchToFit);

    g.setColour(Colour(0xFF2A2A26));
    const auto lineStrength{ height * (0.003f) };
    for (auto& l : elementConnectionLines)
        g.drawLine(l, lineStrength);
    if (fluxBgBoxArea.getWidth() > 2)
    {
        fluxBgBox->drawWithin(g, fluxBgBoxArea, RectanglePlacement::stretchToFit, 1.f);
        muffleDustBgBox->drawWithin(g, muffleDustBgBoxArea, RectanglePlacement::stretchToFit, 1.f);
        topMenuLine->drawWithin(g, topMenuLineArea, RectanglePlacement::stretchToFit, 1.f);
    }


    for (int t = 0; t < TapeReels::NumSides; t++)
        tapeLines->drawWithin(g, tapeLinesArea[t], RectanglePlacement::stretchToFit, 1.0f);
}

void UI::paint(Graphics& g)
{
    draw(g, getLocalBounds().toFloat());
}


void UI::resized ()
{
    const auto area { getLocalBounds() };
    pluginLogo.setNotificationsWidthRatio ((1.7f));
    pluginLogo.setNotificationBubbleHeightRatio ((1.0f));

    topMenuLineArea = getScaledArea<float> ({0, 68, (float)refW, 2});
    tapeReels.setBounds (getScaledArea<int> ({9, 74, 531, 230}));
    playStateElement.setBounds (getScaledArea<int>({(23), (90), (505), (203)}));
    tapeLinesArea[TapeReels::Left] = getScaledArea<float>({43, 202, 163, 253});
    tapeLinesArea[TapeReels::Right] = getScaledArea<float>({343, 202, 163, 253});
    




    sliders[StartTime_Notes]->setBounds (getScaledArea<int> ({85, 328, 80, 80}));
    sliders[StopTime_Notes]->setBounds (getScaledArea<int> ({385, 328, 80, 80}));
    
    sliders[StartTime_Time]->setBounds (getScaledArea<int> ({85, 328, 80, 80}));
    sliders[StopTime_Time]->setBounds (getScaledArea<int> ({385, 328, 80, 80}));
    
    
    sliders[Muffle]->setBounds (getScaledArea<int>({1122, 293, 187, 19}));
    sliders[Dust]->setBounds   (getScaledArea<int>({1398, 293, 187, 19}));
    
    sliders[Flux]->setBounds (getScaledArea<int> ({ (1100), (130), (510), (51)}));
    fluxBgBoxArea = getScaledArea<float> ({1102.f, 92.f, 503.f, 123.f});
    
    buttons[StartTimeMode]->setBounds (getScaledArea<int>({44, 468, 163, 40}));
    buttons[StopTimeMode]->setBounds (getScaledArea<int> ({343, 468, 163, 40}));
    
    muffleDustBgBoxArea = getScaledArea<float> ({1102.f, 240.f, 503.f, 123.f});
    
    shapeButtons.setBounds (getScaledArea<int>({1102, 389, 503, 121}));
    
    fluxLabel->setBounds (getScaledArea<int>({1327, (176), 57, 32}));
    muffleLabel->setBounds (getScaledArea<int> ({1187, 318, 57, 32}));
    dustLabel->setBounds   (getScaledArea<int> ({1463, 318, 57, 32}));
    
    for (int n = 0; n < 2; n++) //for ms/notes
    {
        auto leftArea  { getScaledArea<int>({83, 412, 80, 32}) };
        auto rightArea { getScaledArea<int>({384, 412, 80, 32}) };
        
        timeLabel [TapeReels::Left][n]->setBounds (leftArea);
        timeLabel [TapeReels::Right][n]->setBounds (rightArea);
        
        timeLabel [TapeReels::Left][n]->setCentrePosition(tapeLinesArea[TapeReels::Left].getCentreX(), leftArea.getCentreY());
        timeLabel [TapeReels::Right][n]->setCentrePosition(tapeLinesArea[TapeReels::Right].getCentreX(), rightArea.getCentreY());
        
    }
    
    elementConnectionLines.clearQuick ();
    elementConnectionLines.add (
    {
        {
            tapeLinesArea[TapeReels::Left].getCentreX(),
            tapeLinesArea[TapeReels::Left].getBottom() - 1
        },
        {
            tapeLinesArea[TapeReels::Left].getCentreX(),
            (float) buttons[StartTimeMode]->getY()
        }
    });
    elementConnectionLines.add (
    {
        {
            tapeLinesArea[TapeReels::Right].getCentreX(),
            tapeLinesArea[TapeReels::Right].getBottom() - 1
        },
        {
            tapeLinesArea[TapeReels::Right].getCentreX(),
            (float) buttons[StopTimeMode]->getY()
        }
    });
    elementConnectionLines.add (
    {
        {
            fluxBgBoxArea.getCentreX(),
            fluxBgBoxArea.getBottom() - 1
        },
        {
            fluxBgBoxArea.getCentreX(),
            muffleDustBgBoxArea.getY()
        }
    });
    elementConnectionLines.add (
    {
        {
            muffleDustBgBoxArea.getCentreX(),
            muffleDustBgBoxArea.getBottom() - 1
        },
        {
            muffleDustBgBoxArea.getCentreX(),
            (float)shapeButtons.getY()
        }
    });
    elementConnectionLines.add (
    {
        {
            (float) buttons[StartTimeMode]->getRight() - 1,
            (float) buttons[StartTimeMode]->getBounds().getCentreY()
        },
        {
            (float) buttons[StartTimeMode]->getRight() + (buttons[StartTimeMode]->getHeight() * 0.8f),
            (float) buttons[StartTimeMode]->getBounds().getCentreY()
        }
    });
    
    elementConnectionLines.add (
    {
        {
            (float) buttons[StopTimeMode]->getX() - (buttons[StopTimeMode]->getHeight() * 0.8f),
            (float) buttons[StopTimeMode]->getBounds().getCentreY()
        },
        {
            (float) buttons[StopTimeMode]->getX() + 1,
            (float) buttons[StopTimeMode]->getBounds().getCentreY()
        }
    });

    const auto yumlogoWidth { getWidth () *   (0.13f) };
    const auto yumlogoHeight { yumlogoWidth * yumLogo.getAspectRatio() };
    Rectangle<int> yumlogoArea (getWidth () *  (0.014f),
                               getHeight () *   (-0.044f),
                                yumlogoWidth, yumlogoHeight);
    yumLogo.setBounds (yumlogoArea);


    const auto pluginLogoWidth { getWidth () *   (0.07f) };
    const auto pluginLogoHeight { pluginLogoWidth * yumLogo.getAspectRatio() };
    Rectangle<int> pluginLogoArea (getWidth () *  (0.90f),
                               getHeight () *  (0.007f),
                             pluginLogoWidth, pluginLogoHeight);
    pluginLogo.setBounds (pluginLogoArea);

    uiNames.setBounds (area);
    const auto naomisHand { YumFonts::NaomisHand::Regular() };
    
    uiNames.positionCompText (sliders[StartTime_Notes],
                              tapeLinesArea[TapeReels::Left].getCentre().toInt().translated (0, getHeight() * (-0.025f)),
                              naomisHand.withHeight(getHeight() * (0.075)));
    uiNames.positionCompText (sliders[StopTime_Notes],
                              tapeLinesArea[TapeReels::Right].getCentre().toInt().translated (0, getHeight() * (-0.025f)),
                              naomisHand.withHeight(getHeight() * (0.075)));
    const int timeModeTextCentreX = buttons[StopTimeMode]->getX() - ((buttons[StopTimeMode]->getX() - buttons[StartTimeMode]->getRight()) / 2.);
    uiNames.positionCompText(buttons[StartTimeMode], {timeModeTextCentreX, buttons[StopTimeMode]->getBounds().getCentreY()  + int(getHeight() * (0.01f))}, naomisHand.withHeight(getHeight() * 0.075f));
    
    uiNames.positionCompText(sliders[Flux], getScaledArea<int>({1319, 100, 70, 27}).getCentre(), naomisHand.withHeight (getHeight() * (0.11f)));
    uiNames.positionCompText(sliders[Muffle], getScaledArea<int>({1128, 260, 90, 19}).getCentre(), naomisHand.withHeight (getHeight() * (0.08f)));
    uiNames.positionCompText(sliders[Dust], getScaledArea<int>({1387, 260, 90, 19}).getCentre(), naomisHand.withHeight (getHeight() * (0.08f)));
    
    dustMuffleLAF.setXIndent((0.03f));
    
    muffleIcon.setBounds (getScaledArea<int> ({1276, 254, 31, 31}));
    dustIcon.setBounds (getScaledArea<int> ({1549, 254, 31, 31}));
    
    unitsOverlay.setBounds (area);

    oscilloscope.setBounds (getScaledArea<int>({544, 119, 541, 364}));
    oscilloscope.setLineStrengthForAllChannels (getHeight() * (0.006f));
}

