#pragma once

#include "RackPresets.h"
#include "Widgets.h"

#include <memory>

namespace LofiRack::UI
{
/** Logo, preset bar and the "LoFi Rack" lettering. */
class RackHeader final : public juce::Component,
                         private juce::Timer
{
public:
    static constexpr int height = 52;

    explicit RackHeader (RackPresets& presets);
    ~RackHeader() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent& event) override;

private:
    void timerCallback() override;
    void showPresetMenu();
    void savePresetAs();
    void exportPreset();
    void importPreset();

    RackPresets& presets;
    juce::Image logo;
    juce::Rectangle<int> logoArea, barArea, nameArea, brandArea;
    std::unique_ptr<PressButton> exportButton, importButton, previousButton, nextButton;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::String shownName;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RackHeader)
};
} // namespace LofiRack::UI
