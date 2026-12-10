#pragma once

#include "../Rack/LofiModule.h"

#include <memory>
#include <vector>

namespace LofiRack
{
/** Creates the five rack modules in slot order (Playtime, Flux Machine, Tapestop, PD2, Drifter). */
std::vector<std::unique_ptr<LofiModule>> createRackModules();
} // namespace LofiRack
