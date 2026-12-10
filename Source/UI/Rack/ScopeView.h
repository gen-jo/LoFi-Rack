#pragma once

#include "../Hosts/ModuleVisuals.h"

#include "../../DSP/PitchDropout/PitchDropoutVisualisationData.h"

namespace LofiRack::UI
{
/** The small display on a module card, drawn in the plugin's own display style. */
class ScopeView final : public juce::Component
{
public:
    /** history: gen~ / RNBO modules; pitchDropout: Pitch Dropout. */
    ScopeView (ModuleId id, const ScopeHistory* history, const BA::PitchDropout::PitchDropoutVisualisationData* pitchDropout);

    /** Outer rings around the screen (CSS box-shadow spread), part of this component's bounds. */
    static constexpr int ringSize = 6;

    /** Reads new data and repaints. Message thread, called by a shared timer. */
    void refresh();

    void setPoweredOn (bool on);

    void paint (juce::Graphics& g) override;

private:
    struct Trace
    {
        ScopeHistory::Points minima {};
        ScopeHistory::Points maxima {};
        float low = 0.0f;
        float high = 0.0f;
        bool valid = false;
    };

    juce::Rectangle<float> getScreenArea() const;
    void drawRings (juce::Graphics& g, juce::Rectangle<float> screen) const;
    void drawTrace (juce::Graphics& g, juce::Rectangle<float> screen, const Trace& trace, float top, float bottom, juce::Colour colour, float width) const;
    void drawPitchDropout (juce::Graphics& g, juce::Rectangle<float> screen) const;
    void drawGlare (juce::Graphics& g, juce::Rectangle<float> screen) const;

    ModuleId id;
    const ScopeHistory* history = nullptr;
    const BA::PitchDropout::PitchDropoutVisualisationData* pitchDropout = nullptr;
    std::array<Trace, ScopeHistory::maxSignals> traces;
    BA::PitchDropout::PitchDropoutVisualisationData::Snapshot pitchDropoutSnapshot;
    bool poweredOn = true;
};
} // namespace LofiRack::UI
