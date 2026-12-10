#pragma once

#include <JuceHeader.h>

#include "../../DSP/Rack/ModuleInfo.h"

namespace LofiRack::UI
{
/**
    The controls that the gen~ wrapper of the original plugins creates for its panel
    (GenEditor), attached to the rack's prefixed host parameters.

    Sliders, buttons and combo boxes are in gen~ parameter order, one list per type, so the
    panels' own enums (FeedbackAmount, Mix, ...) index them as in the plugins.
*/
class GenPanelWidgets
{
public:
    GenPanelWidgets (juce::AudioProcessorValueTreeState& state, const ModuleInfo& info);
    ~GenPanelWidgets();

    juce::OwnedArray<YumAudio::ThreadSafeSlider> sliders;
    juce::OwnedArray<YumAudio::ThreadSafeButton> buttons;
    juce::OwnedArray<juce::ComboBox> comboBoxes;
    juce::OwnedArray<YumAudio::SliderLabel> sliderLabels;

private:
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliderAttachments;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ButtonAttachment> buttonAttachments;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ComboBoxAttachment> comboBoxAttachments;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GenPanelWidgets)
};
} // namespace LofiRack::UI
