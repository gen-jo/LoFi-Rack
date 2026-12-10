#pragma once

// Function table for one gen~ export. Every export is compiled in its own translation unit
// with its own namespace (gen_playtime, gen_fluxmachine, gen_tapestop), so three exports can
// live in one binary. This header does not include genlib, so it is safe to include anywhere.

namespace LofiRack::Gen
{
#if defined (GENLIB_USE_FLOAT32)
using Sample = float;
using Param = float;
#else
using Sample = double;
using Param = double;
#endif

struct ExportApi
{
    const char* name = "";

    int (*numInputs)() = nullptr;
    int (*numOutputs)() = nullptr;
    int (*numParams)() = nullptr;

    void* (*create) (Param sampleRate, long blockSize) = nullptr;
    void (*destroy) (void* state) = nullptr;
    void (*reset) (void* state) = nullptr;

    int (*perform) (void* state, Sample** inputs, long numInputs, Sample** outputs, long numOutputs, long numSamples) = nullptr;

    void (*setParameter) (void* state, long index, Param value) = nullptr;
    Param (*getParameter) (void* state, long index) = nullptr;
    const char* (*getParameterName) (void* state, long index) = nullptr;
    Param (*getParameterMinimum) (void* state, long index) = nullptr;
    Param (*getParameterMaximum) (void* state, long index) = nullptr;
};

const ExportApi& playtimeExport();
const ExportApi& fluxMachineExport();
const ExportApi& tapestopExport();
} // namespace LofiRack::Gen
