#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "ProductConfig.h"
#include "DSP/Modules/ModuleFactory.h"
#include "DSP/Rack/RackParameters.h"

namespace
{
const juce::Identifier rackStateType { "LofiRackState" };
const juce::Identifier orderProperty { "order" };

juce::String orderToString (const LofiRack::RackEngine::Order& order)
{
    juce::StringArray items;

    for (const auto index : order)
        items.add (juce::String (index));

    return items.joinIntoString (",");
}

LofiRack::RackEngine::Order orderFromString (const juce::String& text)
{
    LofiRack::RackEngine::Order order;

    for (const auto& item : juce::StringArray::fromTokens (text, ",", {}))
        order.push_back (item.getIntValue());

    return order;
}
} // namespace

PluginProcessor::PluginProcessor()
#if ! JucePlugin_IsMidiEffect
    : AudioProcessor (BusesProperties()
 #if ! JucePlugin_IsSynth
                        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
 #endif
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
#endif
      rackEngine (LofiRack::createRackModules()),
      valueTreeState (*this, nullptr, "Parameters", LofiRack::RackParameters::createLayout (rackEngine.getModuleInfos()))
{
    rackEngine.bindParameters (valueTreeState);
}

PluginProcessor::~PluginProcessor() = default;

const juce::String PluginProcessor::getName() const
{
    return ProductConfig::productName();
}

bool PluginProcessor::acceptsMidi() const
{
    return false;
}

bool PluginProcessor::producesMidi() const
{
    return false;
}

bool PluginProcessor::isMidiEffect() const
{
    return false;
}

double PluginProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PluginProcessor::getNumPrograms()
{
    return 1;
}

int PluginProcessor::getCurrentProgram()
{
    return 0;
}

void PluginProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String PluginProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void PluginProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

void PluginProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    rackEngine.prepare (sampleRate, samplesPerBlock, getTotalNumOutputChannels());
}

void PluginProcessor::releaseResources()
{
    rackEngine.reset();
}

bool PluginProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
    {
        return false;
    }

 #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
 #endif

    return true;
}

const juce::AudioPlayHead* PluginProcessor::getCustomPlayhead() const noexcept
{
#if JucePlugin_Build_Standalone
    return standaloneTransport.getPlayHead (AudioProcessor::getPlayHead());
#else
    return AudioProcessor::getPlayHead();
#endif
}

void PluginProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;

#if JucePlugin_Build_Standalone
    standaloneTransport.processAudioBlock (buffer,
                                           AudioProcessor::getPlayHead(),
                                           getSampleRate());

 #if USE_AUDIO_FILE_PLAYER
    audioFilePlayer.processBlock (buffer, getSampleRate());
 #endif
#endif

    const auto totalNumInputChannels = getTotalNumInputChannels();
    const auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto channel = totalNumInputChannels; channel < totalNumOutputChannels; ++channel)
        buffer.clear (channel, 0, buffer.getNumSamples());

    rackEngine.process (buffer, getCustomPlayhead());
}

bool PluginProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new PluginEditor (*this);
}

void PluginProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    juce::ValueTree state ("PluginState");
    state.addChild (valueTreeState.copyState(), -1, nullptr);

    juce::ValueTree rackState (rackStateType);
    rackState.setProperty (orderProperty, orderToString (rackEngine.getOrder()), nullptr);
    state.addChild (rackState, -1, nullptr);

#if JucePlugin_Build_Standalone
    state.addChild (standaloneTransport.createState(), -1, nullptr);
#endif

    if (const auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void PluginProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    const auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml == nullptr)
        return;

    const auto state = juce::ValueTree::fromXml (*xml);
    if (! state.isValid())
        return;

    if (const auto parameterState = state.getChildWithName (valueTreeState.state.getType()); parameterState.isValid())
        valueTreeState.replaceState (parameterState);

    if (const auto rackState = state.getChildWithName (rackStateType); rackState.isValid())
        rackEngine.setOrder (orderFromString (rackState.getProperty (orderProperty).toString()));

#if JucePlugin_Build_Standalone
    if (const auto transportState = state.getChildWithName (BA::StandaloneTransport::Controller::stateType());
        transportState.isValid())
    {
        standaloneTransport.restoreState (transportState);
    }
#endif
}

#if JucePlugin_Build_Standalone
BA::StandaloneTransport::Controller& PluginProcessor::standaloneTransportController() noexcept
{
    return standaloneTransport;
}

const BA::StandaloneTransport::Controller& PluginProcessor::standaloneTransportController() const noexcept
{
    return standaloneTransport;
}

 #if USE_AUDIO_FILE_PLAYER
BA::AudioFilePlayer::Controller& PluginProcessor::audioFilePlayerController() noexcept
{
    return audioFilePlayer;
}

const BA::AudioFilePlayer::Controller& PluginProcessor::audioFilePlayerController() const noexcept
{
    return audioFilePlayer;
}
 #endif
#endif

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}
