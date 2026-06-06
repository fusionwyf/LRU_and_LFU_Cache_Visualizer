#include "trace/TraceRunner.hpp"

#include <fstream>

namespace cache_visualizer {

bool TraceRunner::can_open(const std::filesystem::path& trace_file) const
{
    std::ifstream input(trace_file);
    return input.good();
}

} // namespace cache_visualizer
