#pragma once

#include "ScopeView.h"
#include "Widgets.h"

#include <memory>

namespace LofiRack::UI
{
/**
    One module of the simple view: power switch, name, grip to move it in the chain, a small
    display and the module's main controls, in the look of the original plugin.
*/
class ModuleCard : public juce::Component
{
public:
    static constexpr int cardWidth = 212;
    static constexpr int cardHeight = 432;
    static constexpr int topHeight = 42;

    struct Sources
    {
        const ScopeHistory* history = nullptr;
        const BA::PitchDropout::PitchDropoutVisualisationData* pitchDropout = nullptr;
    };

    ModuleCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& state, Sources sources);
    ~ModuleCard() override;

    ModuleId getModuleId() const noexcept { return info.id; }
    const ModuleInfo& getInfo() const noexcept { return info; }
    bool isPoweredOn() const noexcept;

    void refreshScope() { scope.refresh(); }
    void setHovered (bool hovered);

    std::function<void()> onOpen;
    std::function<void (const juce::MouseEvent&)> onGripDown;
    std::function<void (const juce::MouseEvent&)> onGripDrag;
    std::function<void (const juce::MouseEvent&)> onGripUp;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent& event) override;

protected:
    juce::RangedAudioParameter& parameter (const juce::String& key);

    ParamWidget& addWidget (const juce::String& key, ParamWidget::Gesture gesture, ParamWidget::Painter painter);
    PressButton& addPress (PressButton::Painter painter);

    virtual void paintBackground (juce::Graphics& g, juce::Rectangle<float> card) = 0;
    virtual void paintName (juce::Graphics& g, juce::Rectangle<float> area) = 0;

    /** Fixed labels in body coordinates. */
    virtual void paintBodyDecor (juce::Graphics&) {}

    /** controls: area under the display; secondary: strip at the bottom. Body coordinates. */
    virtual void layoutBody (juce::Rectangle<int> controls, juce::Rectangle<int> secondary) = 0;

    virtual int scopeTopMargin() const { return 0; }
    virtual int secondaryHeight() const { return 62; }

    /** Repaints the fixed labels of the body (for values drawn there). */
    void repaintBody();

    /** Fills the card area with a CSS radial-gradient (ellipse at cx cy, colour 0 -> transparent stop). */
    static void radialGlow (juce::Graphics& g, juce::Rectangle<float> area, float cx, float cy, juce::Colour colour, float stop);

    juce::AudioProcessorValueTreeState& state;

private:
    class Body;
    class Grip;
    class Desaturate;

    void updatePower();

    const ModuleInfo& info;
    std::unique_ptr<Desaturate> desaturate;
    std::unique_ptr<Body> body;
    ScopeView scope;
    std::unique_ptr<Grip> grip;
    std::unique_ptr<ParamWidget> power;
    std::unique_ptr<PressButton> expand;
    juce::OwnedArray<juce::Component> controls;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModuleCard)
};

std::unique_ptr<ModuleCard> createModuleCard (const ModuleInfo& info, juce::AudioProcessorValueTreeState& state, ModuleCard::Sources sources);
} // namespace LofiRack::UI
