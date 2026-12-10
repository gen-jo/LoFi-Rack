#pragma once

#include "LookAndFeels.h"
#include "DrifterControls.h"
#include "JuceHeader.h"

namespace YumAudio
{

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
        UI (DrifterControls& controls); // LoFi Rack: controls instead of the RNBO editor
        ~UI () override;

    private:
        friend class ModeUiNames;
        DrifterControls& controls;

        Background background;

        Array<ThreadSafeSlider*> sliders;
        Array<SliderLabel*> sliderLabels;
        Array<ComboBox*> lists;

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

        // LoFi Rack: preset menu and logos removed, the rack has its own header.
        
        void resized () override;
        void paint (Graphics& g) override;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UI)
    };
}
;
};