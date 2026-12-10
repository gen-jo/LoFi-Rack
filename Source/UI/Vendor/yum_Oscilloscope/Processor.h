#pragma once

namespace YumAudio
{
namespace Oscilloscope
{
    // ====================================================================
    // ====================================================================
    class Processor: public AudioProcessorListener
    {
    public:
        Processor (int numChannels = 2, int numOverlaysPerChannel = 2);
        Processor (AudioProcessor* p, int numChannels = 2, int numOverlaysPerChannel = 2);
        ~Processor();

#if OSCILLOSCOPE_TESTS

        OscilloscopeTestRunner oscilloscopeTestRunner;
        
#endif
        /** sets the number of channels. a channel can have multiple overlays, to set the number of
         overlays use setNumOverlaysPerChannel.

         Be sure to call prepareToPlay AFTER this.
         */
        void setNumChannels (int numChannels);
        int getNumChannels() const { return channelInfo.getNumChannels(); }

        /** sets the number of overlays per channel.

         Be sure to call prepareToPlay AFTER this.
         */
        void setNumOverlaysPerChannel (int numOverlays);
        int getNumOverlaysPerChannel() const { return channelInfo.getNumOverlaysPerChannel(); }

        /** prepares this display and all it's channels. if you change the number of channels this will be called for you ...
         */
        void prepareToPlay (double sampleRate, int numSamplesPerBlock);

        /** writes a buffer to the corresponding ChannelInfo objects
         */
        void pushBuffer (const AudioBuffer<float>& bufferToPush, AudioPlayHead* playHead = nullptr);

        /** writes audio data to the corresponding ChannelInfo objects
         */
        void pushBuffer (const float*const * channelData, int numChannels, int numSamples, AudioPlayHead* playHead = nullptr);

        /** if you need to input all channels individual you can use beginMonoInput to start a mono input block, feedMonoData to
         add individual channels and pushMonoInput afterwards to push the collected data.
         @arg numChannels – the number of channels the processing expects berfore you call pushMonoInput
         @arg numSamples – the number of samples each call to feedMonoData expects
         @arg copyData – if this is true (by default) the data will be copied into a buffer and managed for you until you call
         pushMonoInput. If it's false be sure to manage the lifetime of your channel data yourself.
         */
        void beginMonoInput (int numChannels, int numSamples, bool copyData = true);

        /** push one channel of audio data. if channelIndex + 1 matches the total number of overlays of this display, the
         * collected data will be forwared and written to the input queue. the data will not be copied before you call
         * pushMonoInput so make sure not to delete it earlier.
         */
        void feedMonoData (const float* data, int channelIndex, int numSamples);

        /** if you need to input all channels individual you can use beginMonoInput to start a mono input block, feedMonoData to
         add individual channels and pushMonoInput afterwards to push the collected data

         @see beginMonoInput, feedMonoData
         */
        void pushMonoInput (AudioPlayHead* playHead = nullptr);

        /** call this before pushBuffer, pushMonoInput or anything else to tell the processor to reset on the passed sample index.
         * sampleIndex must be >= -1 (do not reset) and < size of next buffer */
        void resetAtSample (int sampleIndex);
        
        /**
         Writes audio to the internal queue.

         @param buffer A buffer with audio and if needed transient channels which have to be ordered alternating...
         @param numTransientChannels the number of transient channels. If you pass a buffer with four channels and set
         numTransientChannels to 2 this method will expect audio data on chan 0, transients for chan 0 on chan 1, audio data on
         channel 2 and transient data for channel 2 on channel 3...
         @param playhead if a playhead is provided this can be used to reset the buffer
         */
        void process (AudioBuffer<float>& buffer, AudioPlayHead* playHead = nullptr);

        ChannelInfo& getChannelInfo() { return channelInfo; }

        Atomic<float> currentBpm{ 120.f };

        int getTotalNumLayers() { return getChannelInfo().totalNumLayers; }

        // Receives a callback when a parameter is changed. More...
        void audioProcessorParameterChanged (AudioProcessor* processor, int parameterIndex, float newValue) override {}

        // Called to indicate that something else in the plugin has changed, like its program, number of parameters, etc. More...
        void audioProcessorChanged (AudioProcessor* processor, const ChangeDetails& details) override;

        CriticalSection& getLock () { return getChannelInfo().getLock(); }
 

    private:
        AudioProcessor* audioProcessor;

        std::function<void()> onChannelSetupChanged;

        AudioBuffer<float> inputBuffer;
        Array<float*> inputData;

        int numMonoChannels;
        int numMonoSamples;
        bool startedMonoInput = false;
        bool copyData = false;

        ChannelInfo channelInfo;

        AudioPlayHead::CurrentPositionInfo positionInfo;

        Atomic<double> sampleRate {};
        Atomic<int> samplesPerBlock {};

        int resetAtSampleIndex{ -1 };
        
        #if SimulateSignal
            Random simulationRandom;
        #endif

        JUCE_DECLARE_WEAK_REFERENCEABLE (Processor)
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Processor)

    }; // end class Processor

} // end namespace Oscilloscope
} // end namespace YumAudio
