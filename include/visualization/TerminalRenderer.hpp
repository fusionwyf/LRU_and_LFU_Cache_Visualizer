#pragma once

#include "cache/ICache.hpp"

#include <ostream>

namespace cache_visualizer {

class TerminalRenderer {
public:
    void render_stats(std::ostream& output, const CacheStats& stats) const;
};

} // namespace cache_visualizer
