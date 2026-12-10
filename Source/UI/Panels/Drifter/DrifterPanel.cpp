// Compiles the original LoFi Drifter panel with its own binary data, and wires it to the rack.
#include <JuceHeader.h>
#include <DrifterBinaryData.h>

#define BinaryData DrifterBinaryData
#include "LookAndFeels.cpp"
#include "UI.cpp"
#undef BinaryData

#include "../../Hosts/PanelFactory.h"

namespace LofiRack::UI
{
namespace
{
constexpr int drifterWidth = 1000; // LoFiDrifterEditor: POSITION_RESIZABLE_UI (1000, 330)
constexpr int drifterHeight = 330;

class DrifterContent final : public juce::Component
{
public:
    DrifterContent (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
    {
        // Same widgets as RNBOEditor creates for the Drifter export, indexed by RNBO parameter index.
        for (const auto& spec : info.parameters)
        {
            const auto id = parameterId (info, spec);

            if (spec.kind == ParameterSpec::Kind::choice)
            {
                auto* box = comboBoxes.add (new juce::ComboBox (spec.name));
                box->addItemList (spec.choices, 1);
                comboAttachments.add (new juce::AudioProcessorValueTreeState::ComboBoxAttachment (state, id, *box));
                controls.lists.add (box);
                controls.sliders.add (nullptr);
                controls.sliderLabels.add (nullptr);
                controls.uiElements.add (box);
                continue;
            }

            auto* slider = sliders.add (new YumAudio::ThreadSafeSlider (spec.name));
            slider->setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
            sliderAttachments.add (new juce::AudioProcessorValueTreeState::SliderAttachment (state, id, *slider));

            auto* label = labels.add (new YumAudio::SliderLabel (*slider));
            label->setUnitString (spec.unit, spec.unit.isNotEmpty() ? 0.05f : 0.0f);

            controls.sliders.add (slider);
            controls.sliderLabels.add (label);
            controls.lists.add (nullptr);
            controls.uiElements.add (slider);
        }

        controls.scope = &visuals.getScope();
        ui = std::make_unique<YumAudio::LoFiDrifter::UI> (controls);
        addAndMakeVisible (*ui);
    }

    ~DrifterContent() override
    {
        ui.reset();
        sliderAttachments.clear();
        comboAttachments.clear();
    }

    void resized() override
    {
        // The panel is laid out at 1000 x 330 and scaled, like POSITION_RESIZABLE_UI.
        ui->setBounds (0, 0, drifterWidth, drifterHeight);
        ui->setTransform (juce::AffineTransform::scale (static_cast<float> (getWidth()) / drifterWidth,
                                                        static_cast<float> (getHeight()) / drifterHeight));
    }

private:
    juce::OwnedArray<YumAudio::ThreadSafeSlider> sliders;
    juce::OwnedArray<YumAudio::SliderLabel> labels;
    juce::OwnedArray<juce::ComboBox> comboBoxes;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::SliderAttachment> sliderAttachments;
    juce::OwnedArray<juce::AudioProcessorValueTreeState::ComboBoxAttachment> comboAttachments;
    YumAudio::LoFiDrifter::DrifterControls controls;
    std::unique_ptr<YumAudio::LoFiDrifter::UI> ui;
};
} // namespace

std::unique_ptr<ModuleVisuals> createDrifterVisuals()
{
    // LoFiDrifterProcessor: oscilloscopeProcessor (1, 2); RNBO outputs 2, 3 -> scope inputs 0, 1.
    return std::make_unique<ModuleVisuals> (1, 2, std::vector<int> { 0, 1 });
}

std::unique_ptr<PanelHost> createDrifterPanel (State& state, const ModuleInfo& info, ModuleVisuals& visuals)
{
    // Header with preset menu and logos: top 40 px of 330.
    return std::make_unique<PanelHost> (std::make_unique<DrifterContent> (state, info, visuals),
                                        static_cast<float> (drifterWidth) / drifterHeight,
                                        40.0f / drifterHeight);
}
} // namespace LofiRack::UI
