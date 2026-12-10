#include "UI.h"

#include "../PluginEditor.h"
#include "../PluginProcessor.h"
#include "../ParameterEnum.generated.h"
#include "Fonts.h"

using namespace YumAudio;
using namespace LoFiDrifter;

//==============================================================================
//==============================================================================
Background::Background ()
{
    bgImage = LOAD_PNG (BinaryData::Drifter_BG_png);
}

void Background::paint (Graphics& g)
{
    const auto area = getLocalBounds ().toFloat ();
    g.drawImage (bgImage, area, RectanglePlacement::stretchToFit);
}

//==============================================================================
//==============================================================================
ModeUiNames::ModeUiNames (UI& ui)
:
ui (ui) 
{
    for (int i = 0; i < UI::ModeButtonTypes::NumModeButtons; ++i)
    {
        mouseOvers.add (false);
        ui.modeButtons [i]->addListener (this);
    } 

    setInterceptsMouseClicks (false, false);
}

ModeUiNames::~ModeUiNames ()
{
    for (int i = 0; i < UI::ModeButtonTypes::NumModeButtons; ++i)
    {
        ui.modeButtons [i]->removeListener (this);
    }
}

void ModeUiNames::paint (Graphics& g)
{
    g.setFont (Dosis::Regular ().withHeight (13.f));

    for (int i = 0; i < modeNameAreas.size (); ++i)
    {
        const auto over = mouseOvers [i];
        const auto n = modeNameAreas [i];
        g.setColour (over ? Colour(0xFFBCBCBC).brighter () : Colour(0xFFBCBCBC));
        g.drawText ("MODE", n, Justification::centred);
    }
}

void ModeUiNames::onMouseEnter (ComboBoxButtonList& list)
{
    const auto  idx = ui.modeButtons.indexOf (&list);
    if (idx >= 0 && idx < modeNameAreas.size())
    {
        mouseOvers.set (idx, true);
        repaint (modeNameAreas [idx]);
    }
}

void ModeUiNames::onMouseExit (ComboBoxButtonList& list)
{
    const auto  idx = ui.modeButtons.indexOf (&list);
    if (idx >= 0 && idx < modeNameAreas.size())
    {
        mouseOvers.set (idx, false);
        repaint (modeNameAreas [idx]);
    }
}

void ModeUiNames::resized ()
{
    modeNameAreas.clear ();
    modeNameAreas.add (Rectangle<int> (122, 63, 37, 16));
    modeNameAreas.add (Rectangle<int> (308, 63, 37, 16));
    modeNameAreas.add (Rectangle<int> (494, 63, 37, 16));
}

//==============================================================================
//==============================================================================
#define PROCPTR static_cast<LoFiDrifterProcessor*> (&editor.getProcessor())

UI::UI (LoFiDrifterEditor& e)
:
editor (e),
rippleKnobLAF  (LOAD_SVG(BinaryData::Ripple_color_svg), *editor.getSliders () [drifter_ripple]),
driftKnobLAF   (LOAD_SVG(BinaryData::Drift_color_svg), *editor.getSliders () [drifter_drift]),
dropoutKnobLAF (LOAD_SVG(BinaryData::Dropout_color_svg), *editor.getSliders () [drifter_dropout]),
oscilloscopeDisplay (PROCPTR->oscilloscopeProcessor),
presets (*editor.getPresets ()),
yumLogo (*editor.getYumLogo ()),
pluginLogo (
    LOAD_SVG (BinaryData::Logo_Normal_svg),
    LOAD_SVG (BinaryData::Logo_Over_svg),
    LOAD_SVG (BinaryData::Logo_Click_svg),
    { 
        editor.getProcessor ().getFoodstamps().getProductId (), 
        ProjectInfo::companyName, 
        1.5f
    }
)
{   
    setOpaque (true);

    addAndMakeVisible (background);

    sliders = editor.getSliders ();
    sliderLabels = editor.getSliderLabels ();
    lists = editor.getComboBoxes ();

    for (auto& el : editor.getUIElements ())
    {
        if(auto comp = el->getAs<Component>())
            addAndMakeVisible (comp);
    }

    for (auto& l : sliderLabels)
    {
        if (l != nullptr)
        {
            addAndMakeVisible (l);
        }
    }

    const auto setupSlider = [&](ThreadSafeSlider& s, LookAndFeel_V4& laf)
    {
        s.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        s.setLookAndFeel (&laf);
    };
    setupSlider (*sliders [drifter_ripple],      rippleKnobLAF);
    setupSlider (*sliders [drifter_drift],       driftKnobLAF);
    setupSlider (*sliders [drifter_dropout],     dropoutKnobLAF);
    setupSlider (*sliders [drifter_rippleWidth], widthSliderLAF);
    setupSlider (*sliders [drifter_driftWidth],  widthSliderLAF);
    setupSlider (*sliders [drifter_hiss],        hissSliderLAF);
    setupSlider (*sliders [drifter_mix],         mixSliderLAF);
    
    {
        //hide mask asset corners
        widthSliderLAF.setYIndent (0.1f);
        hissSliderLAF.setYIndent (0.1f);
        mixSliderLAF.setXIndent (0.1f);
    }

    const auto setupLabel = [&](SliderLabel& l)
    {
        addAndMakeVisible (l);
        l.setFont (VT323::Regular ());
        l.setTextHeightNormal (20.f / 23.f);
        l.setTextColours (Colour(0xFF2F2F2F), Colour (0xFF2F2F2F));
        l.setDrawRectOnDefault (false);
        l.setNormalTextTranslation (0.f, (-0.04f));
        l.setNormalEditorTranslation ((0.05f), (-0.09f));
       
        const Array<Drawable*> drawables {
            LOAD_SVG (BinaryData::Valuebox_Normal_svg).release (),
            LOAD_SVG (BinaryData::Valuebox_Over_svg).release (),
            LOAD_SVG (BinaryData::Valuebox_Click_svg).release ()
        };
        l.setBgDrawablesFromArray (drawables, SliderLabel::State::Normal);
        l.setNormalUnitTranslation (-0.15f, -0.04f);
    };
    for (auto& l : sliderLabels)
        if (l != nullptr) setupLabel (*l);


    modeButtons.add (new ComboBoxButtonList (*lists [drifter_rippleMode], {
        nullptr,
        LOAD_SVG (BinaryData::ModeButton_Off_Normal_svg),
        LOAD_SVG (BinaryData::ModeButton_Off_Over_svg),
        LOAD_SVG (BinaryData::ModeButton_Off_Click_svg),
        nullptr,
        LOAD_SVG (BinaryData::ModeButton_Ripple_On_Normal_svg),
        LOAD_SVG (BinaryData::ModeButton_Ripple_On_Over_svg),
        LOAD_SVG (BinaryData::ModeButton_All_On_Click_svg)
    }));
    modeButtons.add (new ComboBoxButtonList (*lists [drifter_driftMode], {
        nullptr,
        LOAD_SVG (BinaryData::ModeButton_Off_Normal_svg),
        LOAD_SVG (BinaryData::ModeButton_Off_Over_svg),
        LOAD_SVG (BinaryData::ModeButton_Off_Click_svg),
        nullptr,
        LOAD_SVG (BinaryData::ModeButton_Drift_On_Normal_svg),
        LOAD_SVG (BinaryData::ModeButton_Drift_On_Over_svg),
        LOAD_SVG (BinaryData::ModeButton_All_On_Click_svg)
    }));
    modeButtons.add (new ComboBoxButtonList (*lists [drifter_dropoutMode], {
        nullptr,
        LOAD_SVG (BinaryData::ModeButton_Off_Normal_svg),
        LOAD_SVG (BinaryData::ModeButton_Off_Over_svg),
        LOAD_SVG (BinaryData::ModeButton_Off_Click_svg),
        nullptr,
        LOAD_SVG (BinaryData::ModeButton_Dropout_Normal_svg),
        LOAD_SVG (BinaryData::ModeButton_Dropout_Over_svg),
        LOAD_SVG (BinaryData::ModeButton_All_On_Click_svg)
    }));

    for (auto& m : modeButtons)
    {
        addAndMakeVisible (m);
        m->setTextColours (Colours::transparentBlack, Colours::transparentBlack);
    }


                                    
    modeUiNames = std::make_unique<ModeUiNames> (*this);
    addAndMakeVisible (*modeUiNames);
    
    addAndMakeVisible (uiNamesWhite);
    addAndMakeVisible (uiNamesBlack);
    uiNamesWhite.setTextColours (Colour(0xFFBCBCBC), Colour(0xFFBCBCBC).brighter ());
    uiNamesWhite.addComponent (sliders [drifter_ripple],      "RIPPLE",  true, { sliderLabels [drifter_ripple]       });
    uiNamesWhite.addComponent (sliders [drifter_drift],       "DRIFT",   true, { sliderLabels [drifter_drift]        });
    uiNamesWhite.addComponent (sliders [drifter_dropout],     "DROPOUT", true, { sliderLabels [drifter_dropout]      });
    
    uiNamesBlack.setTextColours (Colour(0xFF4C4C4C), Colour(0xFF4C4C4C).darker ());
    uiNamesBlack.addComponent (sliders [drifter_rippleWidth], "WIDTH",   true, { sliderLabels [drifter_rippleWidth]  });
    uiNamesBlack.addComponent (sliders [drifter_driftWidth],  "WIDTH",   true, { sliderLabels [drifter_driftWidth]   });
    uiNamesBlack.addComponent (sliders [drifter_hiss],        "HISS",    true, { sliderLabels [drifter_hiss]         });
    uiNamesBlack.addComponent (sliders [drifter_mix],         "MIX",     true, { sliderLabels [drifter_mix]          });

    
    addAndMakeVisible (presets);
    presets.setMenuOpacity (0.0f);
    presets.setTextColour (Colour(0xFF668795));

    addAndMakeVisible (yumLogo);
    addAndMakeVisible (pluginLogo);
    pluginLogo.setManualData (YUM_LOAD_MANUAL_FROM_BINARY_DATA);

    {
        addAndMakeVisible (oscilloscopeDisplay);
        oscilloscopeDisplay.init (LOAD_PNG (BinaryData::Drifter_Display_png), {});
        oscilloscopeDisplay.setFallbackSvgBackground (LOAD_SVG(BinaryData::Display_LoQual_svg));
        oscilloscopeDisplay.setMask (LOAD_SVG (BinaryData::Display_Mask_svg));

        const Colour osciOrange (0xFFEE964B);
        const Colour osciYellow (0xFFF4D35E);
        oscilloscopeDisplay.setChannelColours ({osciOrange, osciYellow});
        

        oscilloscopeDisplay.setPaintZeroLineForAllChannels (false);
    }
}

UI::~UI ()
{
    for (auto& el : editor.getUIElements ())
    {
        if(auto comp = el->getAs<Component>())
            comp->setLookAndFeel (nullptr);
    }
}

void UI::paint (Graphics& g)
{
    g.fillAll (Colours::black);
}

void UI::resized ()
{
    const auto area = getLocalBounds ();
    background.setBounds (area);


    sliders [drifter_ripple]->setBounds (24, 140, 74, 74);
    sliders [drifter_rippleWidth]->setBounds (18, 262, 149, 25);

    sliders [drifter_drift]->setBounds (210, 140, 74, 74);
    sliders [drifter_driftWidth]->setBounds (204, 262, 149, 25);

    sliders [drifter_dropout]->setBounds (396, 140, 74, 74);

    sliders [drifter_hiss]->setBounds (631, 292, 195, 27);
    sliders [drifter_mix]->setBounds (944, 106, 23, 217);


    sliderLabels [drifter_ripple]->setBounds (24, 100, 62, 23);
    sliderLabels [drifter_rippleWidth]->setBounds (24, 287, 62, 23);
    sliderLabels [drifter_drift]->setBounds (210, 100, 62, 23);
    sliderLabels [drifter_driftWidth]->setBounds (210, 287, 62, 23);
    sliderLabels [drifter_dropout]->setBounds (396, 100, 62, 23);
    sliderLabels [drifter_hiss]->setBounds (839, 294, 62, 23);
    sliderLabels [drifter_mix]->setBounds (923, 72, 62, 23);

    modeButtons [RippleModeButtons]->setBounds ((130), (91), (20), (135));

    modeButtons [DriftModeButtons]->setBounds (316, 91, 20, 135);
    modeButtons [DroupoutModeButtons]->setBounds (502, 91, 20, 135);


    uiNamesWhite.setBounds (area);
    uiNamesBlack.setBounds (area);
    if (modeUiNames != nullptr) modeUiNames->setBounds (area);

    const auto uiNamesFont = VT323::Regular ().withHeight (22.f);
    uiNamesWhite.positionCompText (sliders[drifter_ripple],  Rectangle<int>(25, 58, (60), 23).getCentre (), uiNamesFont);
    uiNamesWhite.positionCompText (sliders[drifter_drift],   Rectangle<int>(211, 58, (50), 23).getCentre (), uiNamesFont);
    uiNamesWhite.positionCompText (sliders[drifter_dropout], Rectangle<int>(397, 58, (68), 23).getCentre (), uiNamesFont);

    uiNamesBlack.positionCompText (sliders[drifter_rippleWidth], Rectangle<int>(32, 241, (35), 23).getCentre (), uiNamesFont);
    uiNamesBlack.positionCompText (sliders[drifter_driftWidth],  Rectangle<int>(209, 241, (52), 23).getCentre (), uiNamesFont);
    uiNamesBlack.positionCompText (sliders[drifter_hiss],        Rectangle<int>(579, 293, (45), 23).getCentre (), uiNamesFont);
    uiNamesBlack.positionCompText (sliders[drifter_mix],         Rectangle<int>(922, 47, (63), 23).getCentre (), uiNamesFont);

    presets.setPresetsYPos ((41));
    presets.setBounds (261, 5, (485), 30);

    pluginLogo.setBounds (834, 13, 152, 15);

    const auto yumLogoWidth = (120);
    const auto yumLogoHeight = yumLogoWidth * yumLogo.getAspectRatio ();
    yumLogo.setBounds ((-25), (-12), yumLogoWidth, yumLogoHeight);

    
    oscilloscopeDisplay.setBounds (555, 50, 354, 234);

    oscilloscopeDisplay.setLineStrengthForAllChannels ((2.75f));
    oscilloscopeDisplay.setIndents ( (0.f), (0.05f) );
}