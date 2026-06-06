#include "visualization/TerminalRenderer.hpp"

namespace cache_visualizer {

void TerminalRenderer::render_stats(std::ostream& output, const CacheStats& stats) const
{
    output << "hits=" << stats.hits
           << " misses=" << stats.misses
           << " puts=" << stats.puts
           << " evictions=" << stats.evictions
           << " expired=" << stats.expired;
}

} // namespace cache_visualizer
