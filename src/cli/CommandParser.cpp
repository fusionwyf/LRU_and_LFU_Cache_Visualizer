#include "cli/CommandParser.hpp"

#include <sstream>

namespace cache_visualizer {

Command CommandParser::parse(const std::string& line) const
{
    std::istringstream input(line);

    Command command;
    input >> command.name;

    std::string arg;
    while (input >> arg) {
        command.args.push_back(arg);
    }

    return command;
}

} // namespace cache_visualizer
