#include "Helpers.h"


namespace YumAudio::Oscilloscope::Helpers
{
#if OSCILLOSCOPE_TESTS
    void HelpersTest::runTest ()
    {
        beginTest ("sampleToY");
        
        const juce::Rectangle<int> area { 10, 10, 100, 100 };
        expectEquals (sampleToY(1.0f, area), 10.f);
        expectEquals (sampleToY(0.5f, area), 35.f);
        expectEquals (sampleToY(0.0f, area), 60.f);
        expectEquals (sampleToY(-0.5f, area), 85.f);
        expectEquals (sampleToY(-1.0f, area), 110.0f);
    }
#endif
};

