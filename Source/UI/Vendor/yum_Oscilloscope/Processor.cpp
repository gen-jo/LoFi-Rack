#include "Processor.h"

namespace YumAudio
{
namespace Oscilloscope
{
    Processor::Processor (int numChannels, int numOverlaysPerChannel): Processor (nullptr, numChannels, numOverlaysPerChannel) {}

    Processor::Processor (AudioProcessor* p, int numChannels, int numOverlaysPerChannel)
        : audioProcessor (p), channelInfo (*this, numChannels, numOverlaysPerChannel)
    {
        if (audioProcessor)
            audioProcessor->addListener (this);
    }

    Processor::~Processor()
    {
        if (audioProcessor)
            audioProcessor->removeListener (this);
    }

    void Processor::setNumChannels (int numChannels)
    {
        getChannelInfo().setNumChannels (numChannels);
        getChannelInfo().clear();

        if (onChannelSetupChanged)
            onChannelSetupChanged();
    }

    void Processor::setNumOverlaysPerChannel (int numOverlays)
    {
        getChannelInfo().setNumOverlaysPerChannel (numOverlays);
        getChannelInfo().clear();

        if (onChannelSetupChanged)
            onChannelSetupChanged();
    }

    void Processor::pushBuffer (const float*const * d, int numChannels, int numSamples, AudioPlayHead* playHead)
    {
        getChannelInfo().pushBuffer (d, numChannels, numSamples, playHead);
    }

    void Processor::pushBuffer (const AudioBuffer<float>& buffer, AudioPlayHead* playHead)
    {
        pushBuffer (buffer.getArrayOfReadPointers(), buffer.getNumChannels(), buffer.getNumSamples(), playHead);
    }

    void Processor::beginMonoInput (int numChannels, int numSamples, bool shouldCopyData)
    {
        // the expected number of channels should match the total number of overlays in this display. be sure, you've called
        // prepareToPlay!
//        jassert (numChannels == inputData.size());

        if (numChannels == inputData.size())
        {
            startedMonoInput = true;
            copyData = shouldCopyData;
            numMonoChannels = numChannels;
            numMonoSamples = numSamples;
        }
    }

    void Processor::feedMonoData (const float* data, int channelIndex, int numSamples)
    {
        // be sure to call startMonoInput before calling this end pushMonoInput after you've feeded all data
        //    jassert (startedMonoInput);

        // be sure to feed the same number of samples you proposed when calling beginMonoInput or some unexpected things will
        // happen
//        jassert (numSamples == numMonoSamples);

        if (startedMonoInput)
        {
            if (isPositiveAndBelow (channelIndex, inputData.size()))
            {
                if (copyData)
                {
                    inputBuffer.copyFrom (channelIndex, 0, data, numSamples, 1.0f);
                }
                else
                {
                    inputData.getReference (channelIndex) = const_cast<float*> (data);
                }
            }
            else
            {
                // channelindex is out of range
                // jassertfalse;
            }
        }
    }

    void Processor::pushMonoInput (AudioPlayHead* playHead)
    {
        // be sure to call startMonoInput and feed some data using feedMonoData before calling this.
//        jassert (startedMonoInput);
        if (startedMonoInput)
        {
            AudioBuffer<float> processingBuffer (copyData ? inputBuffer.getArrayOfWritePointers() : inputData.getRawDataPointer(), numMonoChannels, numMonoSamples);
            process (processingBuffer, playHead);
            startedMonoInput = false;
        }
    }

    void Processor::resetAtSample (int sampleIndex)
    {
        jassert (sampleIndex < samplesPerBlock.get());
        getChannelInfo().resetAtSample(sampleIndex);
    }

    void Processor::process (AudioBuffer<float>& buffer, AudioPlayHead* playHead)
    {
        /** a buffer with transient data has to have an extra channel with transient data for each channel ... */
        //    jassert (buffer.getNumChannels() % getTotalNumLayers() == 0);

        #if SimulateSignal
            for (int i = 0; i < buffer.getNumChannels(); ++i)
            {
                for (int s = 0; s < buffer.getNumSamples(); ++s)
                {
                    buffer.setSample (i, s, jmap (simulationRandom.nextFloat(), 0.f, 1.f, -1.f, 1.f));
                }
            }
        #endif

        if (playHead)
        {
            bool playing = positionInfo.isPlaying;
            playHead->getCurrentPosition (positionInfo);

            currentBpm.set (positionInfo.bpm);

            if (!playing && positionInfo.isPlaying)
            {
                // start phasor/ reset phasor or something
            }
            else if (playing && !positionInfo.isPlaying)
            {
                // trigger stop
            }
        }

        pushBuffer (buffer, playHead);
    }

    void Processor::prepareToPlay (double sampleRate, int numSamplesPerBlock)
    {
        this->sampleRate = sampleRate;
        this->samplesPerBlock = numSamplesPerBlock;

        getChannelInfo().prepareToPlay (sampleRate, numSamplesPerBlock);
        int totalNumOverlays = getChannelInfo().totalNumLayers;

        inputData.resize (totalNumOverlays);
        inputData.fill (nullptr);
        inputBuffer.setSize (totalNumOverlays, numSamplesPerBlock);
        inputBuffer.clear();
    }

    void Processor::audioProcessorChanged (AudioProcessor* processor, const ChangeDetails& details) {}

} // end namespace Oscilloscope
} // end namespace YumAudio
