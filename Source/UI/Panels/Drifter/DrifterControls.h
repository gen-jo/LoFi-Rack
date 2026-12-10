#pragma once

// LoFi Rack: replaces LoFiDrifterEditor (RNBOEditor) as the source of the panel's controls.
#include <JuceHeader.h>
#include <ComboBoxElements/yum_ComboBoxElements.h>

namespace YumAudio::LoFiDrifter
{
/** Controls indexed by RNBO parameter index (ParameterEnum.generated.h); nullptr where a
    parameter is not of that type. */
struct DrifterControls
{
    juce::Array<YumAudio::ThreadSafeSlider*> sliders;
    juce::Array<YumAudio::SliderLabel*> sliderLabels;
    juce::Array<juce::ComboBox*> lists;
    juce::Array<juce::Component*> uiElements;
    YumAudio::Oscilloscope::Processor* scope = nullptr;
};
} // namespace YumAudio::LoFiDrifter
