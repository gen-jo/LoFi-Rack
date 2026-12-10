#pragma once

#include "../Gen/GenExportApi.h"
#include "../Rack/LofiModule.h"

namespace LofiRack
{
/**
    Runs one gen~ export unchanged. Host parameters are derived from the export's own
    parameter names, ranges and default values.
*/
class GenModule final : public LofiModule
{
public:
    GenModule (const Gen::ExportApi& exportApi, ModuleInfo moduleInfo);
    ~GenModule() override;

    void prepare (double sampleRate, int maximumBlockSize) override;
    void reset() override;
    void clearAudioMemory() noexcept override;

    /** Index of each host parameter inside the gen~ export. */
    const std::vector<int>& getGenIndices() const noexcept { return genIndices; }

private:
    void processBlock (juce::AudioBuffer<float>& buffer,
                       const ProcessContext& context,
                       const std::vector<float>& values) noexcept override;

    void createState (double sampleRate, int blockSize);
    void destroyState() noexcept;
    void processChunk (juce::AudioBuffer<float>& buffer, int startSample, int numSamples, const ProcessContext& context) noexcept;

    const Gen::ExportApi& api;
    void* state = nullptr;
    double stateSampleRate = 0.0;

    std::vector<int> genIndices;
    std::vector<float> lastSentValues;
    int bpmIndex = -1;
    int isPlayingIndex = -1;
    float lastBpm = -1.0f;
    float lastIsPlaying = -1.0f;

    int numGenInputs = 0;
    int numGenOutputs = 0;
    int maximumChunk = 0;
    std::vector<std::vector<Gen::Sample>> inputStorage;
    std::vector<std::vector<Gen::Sample>> outputStorage;
    std::vector<Gen::Sample*> inputPointers;
    std::vector<Gen::Sample*> outputPointers;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GenModule)
};
} // namespace LofiRack
