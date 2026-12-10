// RNBO 1.3.3 export of LoFi Drifter, used unchanged. It lives in namespace RNBO and is
// compiled in its own translation unit because it defines macros such as trunc().

// RNBO_NO_PATCHERFACTORY is set for the whole target (CMakeLists.txt), so the export
// names its factory LoFiDrifterFactoryFunction instead of GetPatcherFactoryFunction.
#include "LoFiDrifter.cpp"
