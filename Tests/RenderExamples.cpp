#include "RackTestHelpers.h"

#include <catch2/catch_test_macros.hpp>

using namespace LofiRackTests;

namespace
{
juce::AudioBuffer<float> loadLooped (const juce::File& file, double seconds, double& sampleRate)
{
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
    REQUIRE (reader != nullptr);

    sampleRate = reader->sampleRate;
    juce::AudioBuffer<float> source (2, static_cast<int> (reader->lengthInSamples));
    reader->read (&source, 0, source.getNumSamples(), 0, true, true);

    juce::AudioBuffer<float> looped (2, static_cast<int> (seconds * sampleRate));

    for (auto start = 0; start < looped.getNumSamples(); start += source.getNumSamples())
    {
        const auto count = juce::jmin (source.getNumSamples(), looped.getNumSamples() - start);

        for (auto channel = 0; channel < 2; ++channel)
            looped.copyFrom (channel, start, source, channel, 0, count);
    }

    return looped;
}

void writeWav (const juce::File& file, const juce::AudioBuffer<float>& buffer, double sampleRate)
{
    file.deleteFile();
    juce::WavAudioFormat wav;
    std::unique_ptr<juce::AudioFormatWriter> writer (wav.createWriterFor (new juce::FileOutputStream (file), sampleRate, 2, 24, {}, 0));
    REQUIRE (writer != nullptr);
    writer->writeFromAudioSampleBuffer (buffer, 0, buffer.getNumSamples());
}

using Setup = std::function<void (RackHost&)>;
using Automation = std::function<void (RackHost&, double seconds)>;

void render (const juce::String& name, const juce::AudioBuffer<float>& input, double sampleRate, const Setup& setup,
             const Automation& automation = {})
{
    RackHost host;
    setup (host);
    constexpr int blockSize = 512;
    host.prepareToPlay (sampleRate, blockSize);

    juce::AudioBuffer<float> output (input);
    juce::MidiBuffer midi;

    for (auto start = 0; start < output.getNumSamples(); start += blockSize)
    {
        const auto count = juce::jmin (blockSize, output.getNumSamples() - start);

        if (automation)
            automation (host, start / sampleRate);

        juce::AudioBuffer<float> block (output.getArrayOfWritePointers(), 2, start, count);
        host.processBlock (block, midi);
    }

    REQUIRE (allFinite (output));
    const auto folder = juce::File (LOFI_RACK_TESTS_DIR).getParentDirectory().getChildFile ("Out/Renders");
    folder.createDirectory();
    writeWav (folder.getChildFile (name + ".wav"), output, sampleRate);
}

void solo (RackHost& host, LofiRack::ModuleId id)
{
    host.setAllSlots (false);
    host.setParameter (LofiRack::powerParameterId (host.engine.getModule (static_cast<int> (id)).getInfo()), 1.0f);
}
} // namespace

// Writes listening examples to Out/Renders (not part of the normal test run).
TEST_CASE ("Render listening examples", "[.render]")
{
    const juce::ScopedJuceInitialiser_GUI juceInitialiser;

    double sampleRate = 44100.0;
    const auto input = loadLooped (juce::File (LOFI_RACK_TESTS_DIR).getParentDirectory()
                                       .getChildFile ("Resources/Audio Test Files/drumLoop.aif"),
                                   10.0, sampleRate);

    render ("00 dry", input, sampleRate, [] (RackHost& host) { host.setAllSlots (false); });
    render ("01 rack defaults", input, sampleRate, [] (RackHost&) {});
    render ("02 rack age 50", input, sampleRate, [] (RackHost& host) { host.setParameter (LofiRack::RackParameters::ageId, 50.0f); });
    render ("03 rack magnitude 50", input, sampleRate, [] (RackHost& host) { host.setParameter (LofiRack::RackParameters::magnitudeId, 50.0f); });
    render ("10 playtime solo", input, sampleRate, [] (RackHost& host) { solo (host, LofiRack::ModuleId::playtime); });
    render ("11 flux machine solo", input, sampleRate, [] (RackHost& host) { solo (host, LofiRack::ModuleId::fluxMachine); });
    render ("12 tapestop solo (stop at 3 s, start at 6 s)", input, sampleRate,
            [] (RackHost& host) { solo (host, LofiRack::ModuleId::tapestop); },
            [] (RackHost& host, double seconds)
            {
                // Same as the plugin's Stop / Start buttons: press = choose direction + trigger on,
                // release = trigger off.
                const auto pressed = (seconds >= 3.0 && seconds < 3.1) || (seconds >= 6.0 && seconds < 6.1);
                host.setParameter ("ts_playback", seconds >= 3.0 && seconds < 6.0 ? 1.0f : 0.0f);
                host.setParameter ("ts_trigger", pressed ? 1.0f : 0.0f);
            });
    render ("13 pitch dropout solo", input, sampleRate, [] (RackHost& host) { solo (host, LofiRack::ModuleId::pitchDropout); });
    render ("14 drifter solo", input, sampleRate, [] (RackHost& host) { solo (host, LofiRack::ModuleId::drifter); });
}
