#pragma once

#include <string>
#include <vector>

namespace cache_visualizer {

struct Command {
    std::string name;
    std::vector<std::string> args;
};

class CommandParser {
public:
    Command parse(const std::string& line) const;
};

} // namespace cache_visualizer
