#pragma once

#include "LookAndFeels.h"
#include "JuceHeader.h"

namespace YumAudio
{

class LoFiDrifterEditor;
namespace LoFiDrifter
{
    class UI;
    //==============================================================================
    //==============================================================================
    class Background : public Component
    {
    public:
        Background ();

    private:
        Image bgImage;

        void paint (Graphics& g) override;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Background)
    };

    //==============================================================================
    //==============================================================================
    class ModeUiNames : public Component, 
                        private ComboBoxButtonList::Listener
    {
    public:
        ModeUiNames (UI& ui);
        ~ModeUiNames () override;
    private:
        UI& ui;
        void paint (Graphics& g) override;
        void resized () override;

        Array<Rectangle<int>> modeNameAreas;
        Array<bool> mouseOvers;

        void onMouseEnter (ComboBoxButtonList& list) override;
        void onMouseExit (ComboBoxButtonList& list) override;
       
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModeUiNames)
    };

    //==============================================================================
    //==============================================================================
    class UI : public Component
    {
    public:
        UI (LoFiDrifterEditor& editor);
        ~UI () override;

    private:
        friend class ModeUiNames;
        LoFiDrifterEditor& editor;

        Background background;

        Array<YummyRNBO::ThreadSafeSlider*> sliders;
        Array<YummyRNBO::SliderLabel*> sliderLabels;
        Array<YummyRNBO::ComboBox*> lists;

        WidthSliderLAF widthSliderLAF;
        HissSliderLAF hissSliderLAF;
        MixSliderLAF mixSliderLAF;
        KnobLAF rippleKnobLAF, driftKnobLAF, dropoutKnobLAF;


        enum ModeButtonTypes { RippleModeButtons, DriftModeButtons, DroupoutModeButtons, NumModeButtons };
        OwnedArray<ComboBoxButtonList> modeButtons;
        
        MouseReactiveUiNames uiNamesWhite;
        MouseReactiveUiNames uiNamesBlack;
        std::unique_ptr<ModeUiNames> modeUiNames;

        Oscilloscope::Display oscilloscopeDisplay;

        YumPresetMenu::Presets& presets;
        YumLogo& yumLogo;
        PluginLogo pluginLogo;
        
        void resized () override;
        void paint (Graphics& g) override;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UI)
    };
}
;
};