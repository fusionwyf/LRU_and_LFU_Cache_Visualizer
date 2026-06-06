#include "cli/CommandParser.hpp"
#include "trace/TraceRunner.hpp"
#include "visualization/TerminalRenderer.hpp"

#include <cassert>
#include <sstream>

int main()
{
    const cache_visualizer::CommandParser parser;
    const auto command = parser.parse("put a 1");
    assert(command.name == "put");
    assert(command.args.size() == 2);
    assert(command.args[0] == "a");
    assert(command.args[1] == "1");

    cache_visualizer::CacheStats stats;
    stats.hits = 1;

    std::ostringstream output;
    const cache_visualizer::TerminalRenderer renderer;
    renderer.render_stats(output, stats);
    assert(output.str().find("hits=1") != std::string::npos);

    const cache_visualizer::TraceRunner runner;
    assert(!runner.can_open("__missing_trace_file__.txt"));

    return 0;
}
