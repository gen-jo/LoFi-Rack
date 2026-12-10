#pragma once

#include <JuceHeader.h>

#include <memory>
#include <functional>

namespace BA::PitchDropout
{
class PitchDropoutVisualisationData;

class EditorComponent final : public juce::Component
{
public:
    // LoFi Rack: state, ID prefix and visualisation data instead of the plugin processor.
    EditorComponent (juce::AudioProcessorValueTreeState& state,
                     const juce::String& idPrefix,
                     const PitchDropoutVisualisationData& visualisationData);
    ~EditorComponent() override;

    static int defaultWidth() noexcept;
    static int defaultHeight() noexcept;
    static int minimumWidth() noexcept;
    static int minimumHeight() noexcept;
    static int maximumWidth() noexcept;
    static int maximumHeight() noexcept;
    static float aspectRatio() noexcept;

    void paint (juce::Graphics& graphics) override;
    void resized() override;

private:
    class Impl;
    std::unique_ptr<Impl> impl;
};
} // namespace BA::PitchDropout
