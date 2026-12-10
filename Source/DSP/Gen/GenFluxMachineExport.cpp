// gen~ export of LoFi Flux Machine (Playtime = V1), compiled in its own namespace.
// The export is used unchanged from the yum_GenWrapper submodule.

#include <JuceHeader.h> // genlib_ops.h uses jassertfalse

#define gen_exported gen_fluxmachine
#include "LoFi Series/Flux Machine/gen_exported.cpp"
#undef gen_exported

#define GEN_EXPORT_NAMESPACE gen_fluxmachine
#include "GenExportApiImpl.h"

const LofiRack::Gen::ExportApi& LofiRack::Gen::fluxMachineExport()
{
    static const auto api = makeApi ("Flux Machine");
    return api;
}
