// gen~ export of LoFi Playtime (Playtime = V1), compiled in its own namespace.
// The export is used unchanged from the yum_GenWrapper submodule.

#include <JuceHeader.h> // genlib_ops.h uses jassertfalse

#define gen_exported gen_playtime
#include "LoFi Series/Playtime/gen_exported.cpp"
#undef gen_exported

#define GEN_EXPORT_NAMESPACE gen_playtime
#include "GenExportApiImpl.h"

const LofiRack::Gen::ExportApi& LofiRack::Gen::playtimeExport()
{
    static const auto api = makeApi ("Playtime");
    return api;
}
