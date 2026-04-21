# Ticket Machine System

Client-server ticket vending machine implementation with concurrent access support.

## Features

- Concurrent ticket reservation system
- Automatic timeout handling (60 seconds)
- Greedy coin change algorithm (minimum coins)
- Thread-safe operations
- GTest unit tests

## Building

### Requirements
- CMake 3.15+
- C++17 compiler
- GTest (optional, for tests)

### Build steps

```bash
mkdir build
cd build
cmake ..
make
```

## Running

### Server
```bash
./ticket_server
```

### Client
```bash
./ticket_client
```

### Tests
```bash
./change_tests
# or
ctest
```

## Architecture

- `server/` - Server logic with ticket pool management
- `client/` - Client machine interface
- `common/` - Shared data structures
- `tests/` - Unit tests

## Key Algorithm

The change calculation uses a greedy approach:
1. Sort available coins by value (descending)
2. Use maximum possible of each denomination
3. Verify exact change is possible
4. Return empty vector if change cannot be given

This ensures minimum number of coins is used.

## Examples from spec

All examples from the PDF are covered:
- Example 1: Successful purchase with change
- Example 2: Transaction cancellation
- Example 3: Reservation timeout
- Example 4: Cannot give change scenario