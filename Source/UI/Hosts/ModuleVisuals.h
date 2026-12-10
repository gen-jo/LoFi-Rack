#pragma once

#include <JuceHeader.h>

#include "../../DSP/Rack/LofiModule.h"

#include <array>
#include <atomic>
#include <vector>

namespace LofiRack::UI
{
/**
    Short, decimated history of a module's display signals for the mini scope on its card.
    Written on the audio thread, read on the message thread, lock-free.
*/
class ScopeHistory
{
public:
    static constexpr int maxSignals = 4;
    static constexpr int size = 256;

    /** Message thread. */
    void prepare (double sampleRate, double secondsShown = 2.5);

    /** Audio thread. Keeps the smallest and largest value of each window. */
    void push (const float* const* signals, int numSignals, int numSamples) noexcept;

    using Points = std::array<float, size>;

    /** Message thread. Writes the history of one signal, oldest first. Returns false if empty. */
    bool read (int signal, Points& minima, Points& maxima) const noexcept;

    int getNumSignals() const noexcept { return numSignalsSeen.load (std::memory_order_relaxed); }

private:
    std::array<std::array<std::atomic<float>, size>, maxSignals> minValues {};
    std::array<std::array<std::atomic<float>, size>, maxSignals> maxValues {};
    std::atomic<int> writePosition { 0 };
    std::atomic<int> numSignalsSeen { 0 };

    int samplesPerPoint = 400;
    int counter = 0;
    std::array<float, maxSignals> windowMin {};
    std::array<float, maxSignals> windowMax {};
    bool windowStarted = false;
};

/**
    Visual sink of one module: feeds the original panel's oscilloscope (with the same channel
    mapping as the original plugin processor) and the card's mini scope.
*/
class ModuleVisuals final : public VisualSink
{
public:
    /** @param scopeInputForSignal  oscilloscope input of each display signal, -1 = not shown */
    ModuleVisuals (int scopeChannels, int scopeOverlaysPerChannel, std::vector<int> scopeInputForSignal);

    YumAudio::Oscilloscope::Processor& getScope() noexcept { return scope; }
    const ScopeHistory& getHistory() const noexcept { return history; }

    void prepare (double sampleRate, int maximumBlockSize) override;
    void push (const float* const* signals, int numSignals, int numSamples, const ProcessContext& context) noexcept override;

private:
    YumAudio::Oscilloscope::Processor scope;
    std::vector<int> scopeInputs;
    int numScopeInputs = 0;
    ScopeHistory history;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ModuleVisuals)
};
} // namespace LofiRack::UI
