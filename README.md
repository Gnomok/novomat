# Staż Intensywnie Informatyczny 2026 - C++ Game Developer

Recruitment tasks solutions for NOVOMATIC Technologies Poland internship.

## Project Structure

```
.
├── ticket-machine/          # Task 1: Ticket vending machine system
├── blueprint-layout/        # Task 2: Blueprint auto-layout algorithm  
└── log-analyzer/           # Task 3: Advanced log analyzer
```

## Task 1: Ticket Machine System (Client-Server)

Client-server ticket vending machine with concurrent access support.

**Key features:**
- Thread-safe ticket reservation
- Greedy coin change algorithm (minimum coins)
- Automatic timeout handling (60s)
- CMake build system
- GTest unit tests

**Build & run:**
```bash
cd ticket-machine
mkdir build && cd build
cmake ..
make
./ticket_server    # run server
./ticket_client    # run client
./change_tests     # run tests
```

## Task 2: Blueprint Auto Layout

Graph auto-layout algorithm for visual scripting blueprints.

**Key features:**
- BFS-based layer assignment
- GTK visualizer with colored nodes
- JSON input/output
- Handles overlapping nodes
- Unit tests

**Build & run:**
```bash
cd blueprint-layout
mkdir build && cd build
cmake ..
make
./blueprint_visualizer ../example_input.json output.json
./layout_tests
```

**Requirements:** GTK 3.0 for GUI
```bash
sudo apt-get install libgtkmm-3.0-dev  # Ubuntu/Debian
```

## Task 3: Log Analyzer

Fast console application for parsing and querying log files.

**Key features:**
- Parse structured logs
- Filter by: timestamp, level, source, message
- Time range queries
- Substring search
- Interactive CLI
- Comprehensive tests

**Build & run:**
```bash
cd log-analyzer
mkdir build && cd build
cmake ..
make
./log_analyzer ../example_logs.txt
./log_tests
```

## Common Requirements

- CMake 3.15+
- C++17 compiler (GCC 7+, Clang 5+, MSVC 2017+)
- GTest (optional, for tests)

## Testing

Each project includes unit tests:
```bash
cd <project>/build
ctest
```

## Notes

- All projects use CMake for cross-platform compatibility
- Code follows C++17 standard
- Comments in English
- Tested on Linux (Ubuntu 24.04)

## Author

Recruitment tasks for NOVOMATIC Technologies Poland C++ Game Developer internship 2026.