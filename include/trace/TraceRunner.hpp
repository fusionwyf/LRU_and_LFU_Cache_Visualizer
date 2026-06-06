#pragma once

#include <filesystem>

namespace cache_visualizer {

class TraceRunner {
public:
    bool can_open(const std::filesystem::path& trace_file) const;
};

} // namespace cache_visualizer
