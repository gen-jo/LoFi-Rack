#pragma once

#include <vector>

namespace LofiRack::UI
{
/** Moves the item at position from to position to; the others keep their relative order. */
inline std::vector<int> moveInOrder (std::vector<int> order, int from, int to)
{
    const auto size = static_cast<int> (order.size());

    if (from < 0 || from >= size || to < 0 || to >= size || from == to)
        return order;

    const auto item = order[static_cast<size_t> (from)];
    order.erase (order.begin() + from);
    order.insert (order.begin() + to, item);
    return order;
}
} // namespace LofiRack::UI
