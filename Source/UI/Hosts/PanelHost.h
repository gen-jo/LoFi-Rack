#pragma once

#include <JuceHeader.h>

#include <memory>

namespace LofiRack::UI
{
/**
    Holds one original plugin panel at its own aspect ratio. The top part of the panel (the
    plugin's header with logo and preset bar) is cut off, because the rack has its own header.
*/
class PanelHost final : public juce::Component
{
public:
    /** @param panelAspect  width / height of the complete original panel
        @param headerFraction  part of the panel height that is the plugin header (cut off) */
    PanelHost (std::unique_ptr<juce::Component> panelContent, float panelAspect, float headerFraction)
        : content (std::move (panelContent)),
          aspect (panelAspect),
          header (juce::jlimit (0.0f, 0.5f, headerFraction))
    {
        setOpaque (true);
        addAndMakeVisible (*content);
    }

    /** width / height of the visible part. */
    float getVisibleAspect() const noexcept { return aspect / (1.0f - header); }

    juce::Component& getContent() noexcept { return *content; }

    void paint (juce::Graphics& g) override { g.fillAll (juce::Colours::black); }

    void resized() override
    {
        const auto fullHeight = static_cast<float> (getHeight()) / (1.0f - header);
        content->setBounds (0,
                            -juce::roundToInt (fullHeight * header),
                            getWidth(),
                            juce::roundToInt (fullHeight));
    }

private:
    std::unique_ptr<juce::Component> content;
    float aspect = 1.0f;
    float header = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PanelHost)
};
} // namespace LofiRack::UI
