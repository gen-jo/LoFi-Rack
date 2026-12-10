#pragma once

namespace YumAudio::Oscilloscope::Helpers
{
    static inline const float sampleToY (float sampleValue, const Rectangle<int>& area)
    {
        return (-sampleValue / 2.0f + 0.5f) * (float)area.getHeight () + (float)area.getY ();
    }

#if OSCILLOSCOPE_TESTS
class HelpersTest : public OscilloscopeUnitTest
{
public:
    HelpersTest () : OscilloscopeUnitTest ("HelpersTest")
    {
        
    }
    
    void runTest () override;
};

const static inline HelpersTest helpersTest;
#endif
};
