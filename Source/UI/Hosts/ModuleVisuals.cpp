#include "ModuleVisuals.h"

namespace LofiRack::UI
{
void ScopeHistory::prepare (const double sampleRate, const double secondsShown)
{
    samplesPerPoint = juce::jmax (1, juce::roundToInt (sampleRate * secondsShown / size));
    counter = 0;
    windowStarted = false;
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
            const auto index = static_cast<size_t> (signal);
            const auto value = signals[signal][sample];

            if (! windowStarted)
            {
                windowMin[index] = value;
                windowMax[index] = value;
            }
            else
            {
                windowMin[index] = juce::jmin (windowMin[index], value);
                windowMax[index] = juce::jmax (windowMax[index], value);
            }
        }

        windowStarted = true;

        if (++counter < samplesPerPoint)
            continue;

        counter = 0;
        windowStarted = false;
        const auto position = static_cast<size_t> (writePosition.load (std::memory_order_relaxed));

        for (auto signal = 0; signal < count; ++signal)
        {
            const auto index = static_cast<size_t> (signal);
            minValues[index][position].store (windowMin[index], std::memory_order_relaxed);
            maxValues[index][position].store (windowMax[index], std::memory_order_relaxed);
        }

        writePosition.store ((static_cast<int> (position) + 1) % size, std::memory_order_release);
    }
}

bool ScopeHistory::read (const int signal, Points& minima, Points& maxima) const noexcept
{
    if (signal < 0 || signal >= getNumSignals())
        return false;

    const auto start = writePosition.load (std::memory_order_acquire);
    const auto& mins = minValues[static_cast<size_t> (signal)];
    const auto& maxs = maxValues[static_cast<size_t> (signal)];

    for (auto i = 0; i < size; ++i)
    {
        const auto source = static_cast<size_t> ((start + i) % size);
        minima[static_cast<size_t> (i)] = mins[source].load (std::memory_order_relaxed);
        maxima[static_cast<size_t> (i)] = maxs[source].load (std::memory_order_relaxed);
    }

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
