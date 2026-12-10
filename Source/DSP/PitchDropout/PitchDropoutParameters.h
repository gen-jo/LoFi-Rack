#pragma once

#include <JuceHeader.h>

#include <atomic>

namespace BA::PitchDropout::Parameters
{
inline const juce::Identifier stateType { "PitchDropoutState" };

namespace Ids
{
inline constexpr auto chance = "chance";
inline constexpr auto amount = "amount";
inline constexpr auto mode = "mode";
inline constexpr auto width = "width";
inline constexpr auto trigger = "trigger";
inline constexpr auto muffle = "muffle";
inline constexpr auto noiseAmount = "noiseAmt";
inline constexpr auto mix = "mix";
inline constexpr auto noiseType = "noiseType";
inline constexpr auto noiseFollow = "noiseFollow";
inline constexpr auto pitchAmount = "pitchAmt";
inline constexpr auto warble = "warble";
} // namespace Ids

struct Values
{
    double chance = 50.0;
    double amount = 50.0;
    int mode = 0;
    double width = 0.0;
    double trigger = 0.0;
    int quantize = 0;
    double muffle = 0.0;
    double noiseAmount = 0.0;
    double mix = 100.0;
    int noiseType = 0;
    double noiseFollow = 100.0;
    double pitchAmount = 100.0;
    double warble = 0.0;
    double warbleLfoMod = 0.0;
};

struct RawPointers
{
    const std::atomic<float>* chance = nullptr;
    const std::atomic<float>* amount = nullptr;
    const std::atomic<float>* mode = nullptr;
    const std::atomic<float>* width = nullptr;
    const std::atomic<float>* trigger = nullptr;
    const std::atomic<float>* muffle = nullptr;
    const std::atomic<float>* noiseAmount = nullptr;
    const std::atomic<float>* mix = nullptr;
    const std::atomic<float>* noiseType = nullptr;
    const std::atomic<float>* noiseFollow = nullptr;
    const std::atomic<float>* pitchAmount = nullptr;
    const std::atomic<float>* warble = nullptr;

    Values read() const noexcept;
};

juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
RawPointers makeRawPointers (juce::AudioProcessorValueTreeState& state) noexcept;

const juce::StringArray& modeChoices();
const juce::StringArray& noiseTypeChoices();
} // namespace BA::PitchDropout::Parameters
