#pragma once

#include "Widgets.h"

#include <memory>

namespace LofiRack::UI
{
/** The global AGE and MAGNITUDE sliders under the chain. */
class MacroStrip final : public juce::Component
{
public:
    explicit MacroStrip (juce::AudioProcessorValueTreeState& state);
    ~MacroStrip() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    struct Macro
    {
        juce::String label;
        std::unique_ptr<ParamWidget> slider;
        juce::Rectangle<int> labelArea, valueArea;
    };

    std::array<Macro, 2> macros;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MacroStrip)
};
} // namespace LofiRack::UI
