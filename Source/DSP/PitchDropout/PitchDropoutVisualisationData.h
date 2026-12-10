#pragma once

#include <array>
#include <atomic>
#include <cstdint>

namespace BA::PitchDropout
{
class PitchDropoutVisualisationData final
{
public:
    static constexpr int historySize = 640;
    static constexpr int decimation = 8;

    struct Snapshot
    {
        std::array<float, historySize> left {};
        std::array<float, historySize> right {};
        int numSamples = 2;
    };

    void prepare() noexcept;
    void reset() noexcept;

    void beginBlock() noexcept;
    void pushSample (float leftDropoutDepth, float rightDropoutDepth) noexcept;
    void endBlock() noexcept;

    std::array<float, 2> levels() const noexcept;
    Snapshot snapshot() const noexcept;

private:
    void publishDecimatedSample() noexcept;

    std::array<std::atomic<float>, historySize> leftHistory {};
    std::array<std::atomic<float>, historySize> rightHistory {};
    std::atomic<std::uint64_t> publishedSequence { 0 };
    std::array<std::atomic<float>, 2> publishedLevels { 0.0f, 0.0f };

    std::uint64_t sequence = 0;
    int decimationCounter = 0;
    float decimationPeakLeft = 0.0f;
    float decimationPeakRight = 0.0f;
    float blockPeakLeft = 0.0f;
    float blockPeakRight = 0.0f;
};
} // namespace BA::PitchDropout
