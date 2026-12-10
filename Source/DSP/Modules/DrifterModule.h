#pragma once

#include "../Rack/LofiModule.h"

#include <memory>

namespace RNBO
{
class CoreObject;
}

namespace LofiRack
{
/** Runs the LoFi Drifter RNBO export unchanged. Host parameters come from the export. */
class DrifterModule final : public LofiModule
{
public:
    explicit DrifterModule (ModuleInfo moduleInfo);
    ~DrifterModule() override;

    void prepare (double sampleRate, int maximumBlockSize) override;
    void reset() override;

    const std::vector<int>& getRnboIndices() const noexcept { return rnboIndices; }

private:
    void processBlock (juce::AudioBuffer<float>& buffer,
                       const ProcessContext& context,
                       const std::vector<float>& values) noexcept override;

    void processChunk (juce::AudioBuffer<float>& buffer, int startSample, int numSamples, const ProcessContext& context) noexcept;
    void sendTransport (const ProcessContext& context) noexcept;

    std::unique_ptr<RNBO::CoreObject> rnbo;
    std::vector<int> rnboIndices;
    std::vector<float> lastSentValues;
    double lastBpm = -1.0;
    int lastIsPlaying = -1;

    int numRnboInputs = 0;
    int numRnboOutputs = 0;
    int maximumChunk = 0;
    std::vector<std::vector<double>> inputStorage;
    std::vector<std::vector<double>> outputStorage;
    std::vector<const double*> inputPointers;
    std::vector<double*> outputPointers;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DrifterModule)
};
} // namespace LofiRack
