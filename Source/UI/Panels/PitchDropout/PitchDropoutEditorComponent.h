#pragma once

#include <JuceHeader.h>

#include <memory>
#include <functional>

class PluginProcessor;

namespace BA::PitchDropout
{
class EditorComponent final : public juce::Component
{
public:
    explicit EditorComponent (PluginProcessor& processor);
    ~EditorComponent() override;

    static int defaultWidth() noexcept;
    static int defaultHeight() noexcept;
    static int minimumWidth() noexcept;
    static int minimumHeight() noexcept;
    static int maximumWidth() noexcept;
    static int maximumHeight() noexcept;
    static float aspectRatio() noexcept;

    std::function<void()> onYumLogoClicked;

    void paint (juce::Graphics& graphics) override;
    void resized() override;

private:
    class Impl;
    std::unique_ptr<Impl> impl;
};
} // namespace BA::PitchDropout
