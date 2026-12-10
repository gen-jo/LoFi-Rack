#include "ModuleVisuals.h"

#include <cmath>

namespace LofiRack::UI
{
void ScopeHistory::prepare (const double sampleRate, const double secondsShown)
{
    samplesPerPoint = juce::jmax (1, juce::roundToInt (sampleRate * secondsShown / size));
    counter = 0;
    windowValue.fill (0.0f);
}

void ScopeHistory::push (const float* const* signals, const int numSignals, const int numSamples) noexcept
{
    const auto count = juce::jmin (numSignals, maxSignals);

    if (count > numSignalsSeen.load (std::memory_order_relaxed))
        numSignalsSeen.store (count, std::memory_order_relaxed);

    for (auto sample = 0; sample < numSamples; ++sample)
    {
        for (auto signal = 0; signal < count; ++signal)
        {
            const auto value = signals[signal][sample];

            if (std::abs (value) >= std::abs (windowValue[static_cast<size_t> (signal)]))
                windowValue[static_cast<size_t> (signal)] = value;
        }

        if (++counter < samplesPerPoint)
            continue;

        counter = 0;
        const auto position = writePosition.load (std::memory_order_relaxed);

        for (auto signal = 0; signal < count; ++signal)
        {
            values[static_cast<size_t> (signal)][static_cast<size_t> (position)].store (windowValue[static_cast<size_t> (signal)],
                                                                                         std::memory_order_relaxed);
            windowValue[static_cast<size_t> (signal)] = 0.0f;
        }

        writePosition.store ((position + 1) % size, std::memory_order_release);
    }
}

bool ScopeHistory::read (const int signal, std::array<float, size>& destination) const noexcept
{
    if (signal < 0 || signal >= getNumSignals())
        return false;

    const auto start = writePosition.load (std::memory_order_acquire);
    const auto& source = values[static_cast<size_t> (signal)];

    for (auto i = 0; i < size; ++i)
        destination[static_cast<size_t> (i)] = source[static_cast<size_t> ((start + i) % size)].load (std::memory_order_relaxed);

    return true;
}

ModuleVisuals::ModuleVisuals (const int scopeChannels, const int scopeOverlaysPerChannel, std::vector<int> scopeInputForSignal)
    : scope (scopeChannels, scopeOverlaysPerChannel),
      scopeInputs (std::move (scopeInputForSignal))
{
    for (const auto input : scopeInputs)
        numScopeInputs = juce::jmax (numScopeInputs, input + 1);
}

void ModuleVisuals::prepare (const double sampleRate, const int maximumBlockSize)
{
    scope.prepareToPlay (sampleRate, maximumBlockSize);
    history.prepare (sampleRate);
}

void ModuleVisuals::push (const float* const* signals,
                          const int numSignals,
                          const int numSamples,
                          const ProcessContext& context) noexcept
{
    if (numScopeInputs > 0)
    {
        // Same calls as the original plugin processors (beginMonoInput / feedMonoData / pushMonoInput).
        scope.beginMonoInput (numScopeInputs, numSamples);

        for (auto signal = 0; signal < juce::jmin (numSignals, static_cast<int> (scopeInputs.size())); ++signal)
            if (scopeInputs[static_cast<size_t> (signal)] >= 0)
                scope.feedMonoData (signals[signal], scopeInputs[static_cast<size_t> (signal)], numSamples);

        scope.pushMonoInput (const_cast<juce::AudioPlayHead*> (context.playHead));
    }

    history.push (signals, numSignals, numSamples);
}
} // namespace LofiRack::UI
