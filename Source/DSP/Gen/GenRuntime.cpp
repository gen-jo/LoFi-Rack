// genlib runtime shared by all gen~ exports. Compiled once.
// (Not named GenLib.cpp: on a case-insensitive disk "genlib.cpp" would include this file.)
// json_parse_ex is renamed by a compile definition (see CMakeLists.txt) because the VST3 SDK
// defines a global function with the same name.

#include <JuceHeader.h> // genlib_ops.h uses jassertfalse

#include "genlib.cpp"
