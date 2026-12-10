#include "GenPanelWidgets.h"

namespace LofiRack::UI
{
GenPanelWidgets::GenPanelWidgets (juce::AudioProcessorValueTreeState& state, const ModuleInfo& info)
{
    // Same widgets and settings as GenEditor::initUiElementsForGenParameters (yum_GenWrapper).
    for (const auto& spec : info.parameters)
    {
        const auto id = parameterId (info, spec);

        switch (spec.kind)
        {
            case ParameterSpec::Kind::continuous:
            case ParameterSpec::Kind::integer:
            {
                auto* slider = sliders.add (new YumAudio::ThreadSafeSlider (spec.name));

                if (spec.sourceUnit.endsWith ("Off"))
                    slider->minValueShouldSetLabelOff = true;

                slider->unit = spec.sourceUnit;
                sliderAttachments.add (new juce::AudioProcessorValueTreeState::SliderAttachment (state, id, *slider));

                if (spec.key.containsIgnoreCase ("sync"))
                    sliderLabels.add (new YumAudio::SliderLabel (*slider, true, new YumAudio::SliderLabel::NoteValueTranslator()));
                else
                    sliderLabels.add (new YumAudio::SliderLabel (*slider));

                break;
            }

            case ParameterSpec::Kind::choice:
            {
                auto* box = comboBoxes.add (new juce::ComboBox (spec.name));
                box->addItemList (spec.choices, 1);
                comboBoxAttachments.add (new juce::AudioProcessorValueTreeState::ComboBoxAttachment (state, id, *box));
                break;
            }

            case ParameterSpec::Kind::toggle:
            {
                auto* button = buttons.add (new YumAudio::ThreadSafeButton (spec.name));
                buttonAttachments.add (new juce::AudioProcessorValueTreeState::ButtonAttachment (state, id, *button));
                break;
            }
        }
    }
}

GenPanelWidgets::~GenPanelWidgets()
{
    // Attachments first, they refer to the widgets.
    sliderAttachments.clear();
    buttonAttachments.clear();
    comboBoxAttachments.clear();
    sliderLabels.clear();
}
} // namespace LofiRack::UI
