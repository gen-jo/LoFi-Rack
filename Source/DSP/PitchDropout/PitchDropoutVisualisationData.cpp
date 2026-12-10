#include "PitchDropoutVisualisationData.h"

#include <algorithm>

namespace BA::PitchDropout
{
static_assert (std::atomic<float>::is_always_lock_free,
               "The visualisation history must remain lock-free on the audio thread");

void PitchDropoutVisualisationData::prepare() noexcept
{
    reset();
}

void PitchDropoutVisualisationData::reset() noexcept
{
    for (auto& sample : leftHistory)
        sample.store (0.0f, std::memory_order_relaxed);

    for (auto& sample : rightHistory)
        sample.store (0.0f, std::memory_order_relaxed);

    sequence = 0;
    decimationCounter = 0;
    decimationPeakLeft = 0.0f;
    decimationPeakRight = 0.0f;
    blockPeakLeft = 0.0f;
    blockPeakRight = 0.0f;

    publishedSequence.store (0, std::memory_order_relaxed);
    publishedLevels[0].store (0.0f, std::memory_order_relaxed);
    publishedLevels[1].store (0.0f, std::memory_order_relaxed);
}

void PitchDropoutVisualisationData::beginBlock() noexcept
{
    blockPeakLeft = 0.0f;
    blockPeakRight = 0.0f;
}

void PitchDropoutVisualisationData::pushSample (const float leftDropoutDepth,
                                                const float rightDropoutDepth) noexcept
{
    const auto leftDepth = std::clamp (leftDropoutDepth, 0.0f, 1.0f);
    const auto rightDepth = std::clamp (rightDropoutDepth, 0.0f, 1.0f);

    blockPeakLeft = std::max (blockPeakLeft, leftDepth);
    blockPeakRight = std::max (blockPeakRight, rightDepth);
    decimationPeakLeft = std::max (decimationPeakLeft, leftDepth);
    decimationPeakRight = std::max (decimationPeakRight, rightDepth);

    if (++decimationCounter >= decimation)
        publishDecimatedSample();
}

void PitchDropoutVisualisationData::endBlock() noexcept
{
    publishedLevels[0].store (blockPeakLeft, std::memory_order_relaxed);
    publishedLevels[1].store (blockPeakRight, std::memory_order_relaxed);
}

std::array<float, 2> PitchDropoutVisualisationData::levels() const noexcept
{
    return { publishedLevels[0].load (std::memory_order_relaxed),
             publishedLevels[1].load (std::memory_order_relaxed) };
}

PitchDropoutVisualisationData::Snapshot PitchDropoutVisualisationData::snapshot() const noexcept
{
    Snapshot result;

    for (auto attempt = 0; attempt < 4; ++attempt)
    {
        const auto sequenceBeforeCopy = publishedSequence.load (std::memory_order_acquire);
        const auto availableSamples = static_cast<int> (std::min<std::uint64_t> (sequenceBeforeCopy, historySize));
        const auto firstSample = sequenceBeforeCopy >= historySize
                                     ? static_cast<int> (sequenceBeforeCopy % historySize)
                                     : 0;

        if (availableSamples == 0)
        {
            result.numSamples = 2;
        }
        else if (availableSamples == 1)
        {
            const auto left = leftHistory[static_cast<std::size_t> (firstSample)].load (std::memory_order_relaxed);
            const auto right = rightHistory[static_cast<std::size_t> (firstSample)].load (std::memory_order_relaxed);
            result.left[0] = left;
            result.left[1] = left;
            result.right[0] = right;
            result.right[1] = right;
            result.numSamples = 2;
        }
        else
        {
            for (auto sample = 0; sample < availableSamples; ++sample)
            {
                const auto sourceIndex = (firstSample + sample) % historySize;
                result.left[static_cast<std::size_t> (sample)] =
                    leftHistory[static_cast<std::size_t> (sourceIndex)].load (std::memory_order_relaxed);
                result.right[static_cast<std::size_t> (sample)] =
                    rightHistory[static_cast<std::size_t> (sourceIndex)].load (std::memory_order_relaxed);
            }

            result.numSamples = availableSamples;
        }

        if (publishedSequence.load (std::memory_order_acquire) == sequenceBeforeCopy)
            break;
    }

    return result;
}

void PitchDropoutVisualisationData::publishDecimatedSample() noexcept
{
    const auto writePosition = static_cast<std::size_t> (sequence % historySize);
    leftHistory[writePosition].store (decimationPeakLeft, std::memory_order_relaxed);
    rightHistory[writePosition].store (decimationPeakRight, std::memory_order_relaxed);

    ++sequence;
    publishedSequence.store (sequence, std::memory_order_release);

    decimationCounter = 0;
    decimationPeakLeft = 0.0f;
    decimationPeakRight = 0.0f;
}
} // namespace BA::PitchDropout
