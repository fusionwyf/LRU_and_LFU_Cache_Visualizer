# Architecture Notes

The project is organized around a small core library plus a thin executable.

- `ICache` defines the shared contract for LRU and LFU implementations.
- `CommandParser` turns interactive input or trace lines into command objects.
- `TraceRunner` will batch commands from trace files.
- `TerminalRenderer` owns terminal-facing visualization output.
- `Application` wires the modules together for the executable entry point.

This keeps algorithm implementations testable without depending on terminal I/O.
