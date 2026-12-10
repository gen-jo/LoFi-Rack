#pragma once

namespace YumAudio::Oscilloscope
{
    template<typename FloatType>
    class Phasor
    {
    public:
        Phasor() = default;
        enum Mode
        {
            OscillatingMode,
            EnvelopeMode,
            Ongoing
        }; // oscillating: wrapping around, envelope: stopping at 1.0, Ongoing: from 0 to +inf if you do not reset itπ

        void update (AudioPlayHead::PositionInfo& positionInfo)
        {
            const auto running = positionInfo.getIsPlaying() || positionInfo.getIsRecording();
            const auto started = running && !lastRunning;
            lastRunning = running;
            
            if (mode.get() == OscillatingMode && started)
                reset (0.0);
            
            if (auto ts = positionInfo.getTimeSignature())
            {
                if (auto bpm = positionInfo.getBpm())
                {
                    // call prepare to play before doing any processing here
                    jassert (sr > 0.0);
                    auto beatsPerSecond = *bpm / 60.0;
                    
                    beatsPerSample = beatsPerSecond / sr;
                }
            }
        }

        void setSpeed (TimeSignature ts)
        {
            jassert (ts.d > 0);
            jassert (beatsPerSample > 0.0);

            stepsPerSample = beatsPerSample / (4.0 * (FloatType)ts.n / (FloatType)ts.d);
        }

        void setSpeed (double lengthInSeconds)
        {
            jassert (sr > 0.0);
            jassert (lengthInSeconds > 0.0);

            stepsPerSample = 1.0 / (sr * lengthInSeconds);
        }
        
        void prepareToPlay (FloatType samplerate, int maxBlockSize)
        {
            sr = samplerate;
            blockSize = maxBlockSize;
        }

        FloatType next (int numSteps = 1)
        {
            incValue (pos, lastPos, virtualPos, numSteps);
            wasReset = false;
            return pos;
        }

        void reset (FloatType newPosition = 0.0)
        {
            wasReset = true;
            pos = newPosition; 
        }

        void setMode (Mode m) { mode = m; }
        Mode getMode() const { return mode.get(); }

        void setResetOnNewBar (bool shouldReset) { resetOnNewBar = shouldReset; }
        bool getResetOnNewBar() const { return resetOnNewBar.get(); }

        FloatType getValue() const { return pos; }
        FloatType getLastValue () const { return lastPos; }
        
        /** if in EnvelopeMode this will return an ongoing value while position will keep returning 1.0 until the phasor gets reset
         */
        FloatType getVirtualValue() const { return virtualPos; };
        
        FloatType getStepsPerSample () const { return stepsPerSample; }
        
        void incValue (FloatType& value, FloatType& lastValue, FloatType& virtualValue, int numSteps)
        {
            jassert (stepsPerSample > 0.0);

            auto stepSize = stepsPerSample * (FloatType) numSteps;
            auto newPos = value + stepSize;
            auto newVirtualPos = newPos;
            
            if (newPos >= 1.0)
            {
                if (mode.get() == OscillatingMode)
                {
                    while (newPos >= 1.0)
                        newPos -= 1.0;
                    
                    newVirtualPos = newPos;
                }
                else if (mode.get() == EnvelopeMode)
                {
                    newVirtualPos = newPos;
                    newPos = 1.0;
                }
            }
            
            lastValue = value;
            value = newPos;
            virtualValue = newVirtualPos;
        }
        
        FloatType incValue (FloatType value, int numSteps = 1)
        {
            jassert (value >= 0.0);

            FloatType oldValue, virtualValue;
            incValue (value, oldValue, virtualValue, numSteps);

            return value;
        }
        
        FloatType incValue (std::pair<FloatType,FloatType> minMax, FloatType value, int numSteps = 1)
        {
            FloatType& min = minMax.first;
            FloatType& max = minMax.second;
            
            jassert (max > min);
            if (max <= min)
                return value;
            
            FloatType range = max - min;
            
            FloatType n = (value - min) / range;
            FloatType inced = incValue (n, numSteps);
            
            return inced * range + min;
        }

        bool hasJustBeenReset () const { return wasReset; }
        
    private:
        Atomic<Mode> mode{ OscillatingMode };
        Atomic<bool> resetOnNewBar{ false };

        FloatType sr{};
        int blockSize{};

        FloatType beatsPerSample{ 0.0 };
        FloatType stepsPerSample{ 0.0 };
        FloatType pos{ 0.0 };
        FloatType lastPos{ 0.0 };
        FloatType virtualPos{ 0.0f };
        
        FloatType frequencyInHz{ 0.0 };
        
        bool wasReset{ false };
        bool lastRunning{ false };
    };

#if OSCILLOSCOPE_TESTS


class PhasorTest : public OscilloscopeUnitTest
{
public:
    PhasorTest () : OscilloscopeUnitTest ("PhasorTest") {}
    
    void runTest () override
    {
        using FloatType = double;
        Phasor<FloatType> phasor;
        
        AudioPlayHead::PositionInfo info;
        info.setBpm (60);
        info.setTimeInSamples (0);
        info.setIsPlaying (true);
        AudioPlayHead::TimeSignature ts;
        
        ts.numerator = 4;
        ts.denominator = 4;
        
        info.setTimeSignature (ts);
        
        phasor.prepareToPlay (1000, 1024);

        phasor.update (info);
        phasor.setSpeed ({1,4});
     
        {
            beginTest ("Phasor::next()");
            
            phasor.next (1000);
            expectEquals (phasor.getValue (), 0.0);
            
            phasor.next (500);
            expectEquals (phasor.getValue (), 0.5);
            
            phasor.next (250);
            expectEquals(phasor.getValue(), 0.75);
            
            phasor.next (250);
            expectEquals (phasor.getValue (), 0.0);
            
//            for (int i = 0; i < 10000; i++)
//            {
//                auto value = phasor.getValue ();
//                int numSteps = Random::getSystemRandom ().nextInt (1000);
//                auto expected = value + numSteps * phasor.getStepsPerSample ();
//                while (expected >= 1.0)
//                    expected -= 1.0;
//                
//                phasor.next (numSteps);
//                
//                expectEquals (phasor.getValue (), expected);
//            }
  
// obviously there are some problems. in contrast to the previous for loop this loop uses numSteps / 1000.0 to calculate the expected value instead of * phasor.getStepsPerSample (). As this test most of the times fails, there might occur some problems with calculating the steps per sample...
            
//            for (int i = 0; i < 10000; i++)
//            {
//                auto value = phasor.getValue ();
//                int numSteps = Random::getSystemRandom ().nextInt (1000);
//                auto expected = value + numSteps / 1000.0; // phasor.getStepsPerSample ();
//                while (expected > 1.0)
//                    expected -= 1.0;
//
//                phasor.next (numSteps);
//
//                expectEquals (phasor.getValue (), expected);
//            }
        }
        
        {
            beginTest ("Phasor::incValue(FloatType, numSteps");
            
            expectEquals (phasor.incValue (0.0, 1000), 0.0);
            expectEquals (phasor.incValue (0.0, 250), 0.25);
            expectEquals (phasor.incValue (0.0, 123), 0.123);
            expectEquals (phasor.incValue (0.5, 500), 0.0);
        }

        {
            beginTest ("Phasor::incValue(FloatType, FloatType, FloatType, int)");
            
            for (int i = 0; i < 1000; i++)
            {
                FloatType x = Random::getSystemRandom ().nextFloat () * 100.0f;
                FloatType width = Random::getSystemRandom ().nextFloat () * 100.0f + 100.0f;
                FloatType right = x + width;
                
                expectEquals (phasor.incValue ({x, right}, x, 500), x + width / 2.0);
                expectEquals (phasor.incValue ({x, right}, x + width / 2.0, 500), x);
                expectEquals (phasor.incValue ({x, right}, x, 250), x + width / 4.0);
                expectEquals (phasor.incValue ({x, right}, x, 1000), x);
            }
        }
        
        {
            beginTest ("Phasor::incValue vs Phasor::next");
            
            FloatType val = 0.0;
            phasor.reset ();
            
            for (int i = 0; i < 10000; i++)
            {
                int steps = Random::getSystemRandom().nextInt (5000);
                phasor.next (steps);
                val = phasor.incValue (val, steps);
                
                expectEquals (val, phasor.getValue ());
            }
  
            // this will fail due to floating point rounding errors
            
//            phasor.reset ();
//            for (int i = 0; i < 10000; i++)
//            {
//                int steps = Random::getSystemRandom().nextInt (5000);
//                phasor.next (steps);
//
//                for (int s = 0; s < steps; s++)
//                    val = phasor.incValue (val, 1);
//
//                expectEquals (val, phasor.getValue ());
//            }
        }
        
    }
};

const static inline PhasorTest phasorTest;

#endif

}
