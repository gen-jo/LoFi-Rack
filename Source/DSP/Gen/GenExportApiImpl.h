#pragma once

// Included at the end of each gen export translation unit, after the export was included with
// "gen_exported" renamed to GEN_EXPORT_NAMESPACE. Builds the ExportApi table for that export.

#include "GenExportApi.h"

#include <type_traits>

static_assert (std::is_same_v<t_sample, LofiRack::Gen::Sample>, "gen sample type mismatch");
static_assert (std::is_same_v<t_param, LofiRack::Gen::Param>, "gen param type mismatch");

namespace LofiRack::Gen
{
namespace
{
namespace Ns = GEN_EXPORT_NAMESPACE;

inline CommonState* asState (void* state) noexcept { return static_cast<CommonState*> (state); }

inline ExportApi makeApi (const char* exportName)
{
    ExportApi api;
    api.name = exportName;
    api.numInputs = [] { return Ns::num_inputs(); };
    api.numOutputs = [] { return Ns::num_outputs(); };
    api.numParams = [] { return Ns::num_params(); };
    api.create = [] (Param sampleRate, long blockSize) { return Ns::create (sampleRate, blockSize); };
    api.destroy = [] (void* state) { Ns::destroy (asState (state)); };
    api.reset = [] (void* state) { Ns::reset (asState (state)); };
    api.perform = [] (void* state, Sample** inputs, long numIns, Sample** outputs, long numOuts, long numSamples)
    {
        return Ns::perform (asState (state), inputs, numIns, outputs, numOuts, numSamples);
    };
    api.setParameter = [] (void* state, long index, Param value) { Ns::setparameter (asState (state), index, value, nullptr); };
    api.getParameter = [] (void* state, long index)
    {
        Param value {};
        Ns::getparameter (asState (state), index, &value);
        return value;
    };
    api.getParameterName = [] (void* state, long index) { return Ns::getparametername (asState (state), index); };
    api.getParameterMinimum = [] (void* state, long index) { return Ns::getparametermin (asState (state), index); };
    api.getParameterMaximum = [] (void* state, long index) { return Ns::getparametermax (asState (state), index); };
    return api;
}
} // namespace
} // namespace LofiRack::Gen
