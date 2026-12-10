#pragma once

#include "../../../DSP/PitchDropout/PitchDropoutVisualisationData.h"
#include "PitchDropoutVisualisationModel.h"

#include <JuceHeader.h>

namespace BA::PitchDropout
{
class VisualisationDisplayComponent final : public juce::Component,
                                            private juce::Timer
{
public:
    // LoFi Rack: idPrefix is put in front of each parameter ID (the rack's "pd_").
    VisualisationDisplayComponent (juce::AudioProcessorValueTreeState& valueTreeState,
                                   const juce::String& idPrefix,
                                   const PitchDropoutVisualisationData& visualisationDataToUse);
    ~VisualisationDisplayComponent() override;

    void setBackgroundSnapshot (juce::Image snapshot);
    void paint (juce::Graphics& graphics) override;

private:
    void timerCallback() override;

    void drawTitleText (juce::Graphics& g, juce::Rectangle<float> area);
    void drawMatrixDisplay (juce::Graphics& g, juce::Rectangle<float> area);
    void drawTraceGlow (juce::Graphics& g, juce::Rectangle<float> matrixArea, int columns, int rows, float cellPitchX, float cellPitchY);
    void drawTraceChannel (juce::Graphics& g,
                           juce::Rectangle<float> matrixArea,
                           int columns,
                           int rows,
                           float cellPitchX,
                           float cellPitchY,
                           const std::array<float, PitchDropoutVisualisationData::historySize>& samples,
                           float rowOffset,
                           float alphaScale);

    void drawSpoolArc (juce::Graphics& g,
                       juce::Point<float> centre,
                       float radius,
                       float angle,
                       juce::Colour tint,
                       float level);

    void drawScanlines (juce::Graphics& g, juce::Rectangle<float> area);
    void drawMuffleVignette (juce::Graphics& g, juce::Rectangle<float> area);
    void drawGlitchBands (juce::Graphics& g, juce::Rectangle<float> area);
    void drawFilmGrain (juce::Graphics& g, juce::Rectangle<float> area);

    const PitchDropoutVisualisationData& visualisationData;

    // Parameter pointers (lock-free read from audio thread values)
    std::atomic<float>* muffleParam = nullptr;
    std::atomic<float>* noiseParam = nullptr;
    std::atomic<float>* warbleParam = nullptr;
    std::atomic<float>* widthParam = nullptr;

    // Smoothed parameter values for visual animation
    float smoothedMuffle = 0.0f;
    float smoothedNoise = 0.0f;
    float smoothedWarble = 0.0f;
    float smoothedWidth = 0.0f;
    float effectActivity = 0.0f;

    // Reel animation
    Visualisation::ReelMotion leftReelMotion;
    Visualisation::ReelMotion rightReelMotion;
    double lastReelUpdateTimeMs = 0.0;
    float smoothedLeftLevel = 0.0f;
    float smoothedRightLevel = 0.0f;

    // Trace wobble
    float wobblePhase = 0.0f;

    // Scanline drift
    float scanlinePhase = 0.0f;

    // VHS glitch
    float glitchIntensity = 0.0f;
    float glitchOffset = 0.0f;

    // Film grain / randomness
    juce::Random rng;

    std::array<float, PitchDropoutVisualisationData::historySize> visualLeftSamples {};
    std::array<float, PitchDropoutVisualisationData::historySize> visualRightSamples {};
    int visualSampleCount = PitchDropoutVisualisationData::historySize;
    float traceIntensity = 0.0f;

    // Per-frame modulated values (set at start of paint)
    float paintMuffle = 0.0f;
    float paintNoise = 0.0f;

    // Cached layout metrics (updated in timerCallback)
    juce::Rectangle<float> matrixArea;
    std::unique_ptr<juce::Drawable> tapeBackground;
    std::unique_ptr<juce::Drawable> pitchDropoutLogo;
    juce::Image displayGlass;
    juce::Image backgroundSnapshot;
};
} // namespace BA::PitchDropout
