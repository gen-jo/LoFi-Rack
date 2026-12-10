#pragma once

namespace YumAudio
{

namespace Oscilloscope
{

struct TimeSignature
{
    int n = 4; // numerator
    int d = 4; // denominator
    
    operator String () { return (String)n + "/" + (String)d; }
};

static inline Array<TimeSignature> timeSignatures {
    TimeSignature {1,1},
    TimeSignature {1,2},
    TimeSignature {1,4},
    TimeSignature {1,8},
    TimeSignature {1,16},
    TimeSignature {1,32},
    TimeSignature {1,64}
};

static inline double timeSignatureToTime (TimeSignature ts, double bpm)
{
    if (ts.d <= 0 || bpm <= 0.0)
        return 0.0;
    
    return ts.n * (60.0 / bpm) * (4.0 / ts.d);
}

}; //end namespace Oscilloscope

}; //end namespace YumAudio

