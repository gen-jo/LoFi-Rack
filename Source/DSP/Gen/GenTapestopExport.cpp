// gen~ export of LoFi Tapestop (Playtime = V1), compiled in its own namespace.
// The export is used unchanged from the yum_GenWrapper submodule.

#include <JuceHeader.h> // genlib_ops.h uses jassertfalse

#define gen_exported gen_tapestop
#include "LoFi Series/Tapestop/gen_exported.cpp"
#undef gen_exported

#define GEN_EXPORT_NAMESPACE gen_tapestop
#include "GenExportApiImpl.h"

const LofiRack::Gen::ExportApi& LofiRack::Gen::tapestopExport()
{
    static const auto api = makeApi ("Tapestop");
    return api;
}
