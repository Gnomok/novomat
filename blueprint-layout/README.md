# Blueprint Auto Layout System

Automatic graph layout algorithm for visual scripting blueprints.

## Problem

AI generates blueprint graphs with all nodes at (0,0) - completely unreadable.
This tool spreads them out intelligently.

## Solution

Layered graph layout algorithm:
1. Assign nodes to layers using BFS from root nodes
2. Position nodes within each layer vertically
3. Calculate final coordinates with proper spacing

## Features

- Automatic node positioning
- No overlapping nodes
- Clear visual hierarchy
- GTK-based visualizer
- JSON input/output
- Unit tests

## Building

### Requirements
- CMake 3.15+
- C++17 compiler
- GTK 3.0 (for visualizer)
- GTest (for tests)

### Install GTK on Ubuntu/Debian:
```bash
sudo apt-get install libgtkmm-3.0-dev
```

### Build:
```bash
mkdir build
cd build
cmake ..
make
```

## Usage

```bash
# Run with example
./blueprint_visualizer ../example_input.json output.json

# Or just convert
./blueprint_visualizer input.json output.json
```

## Input Format

```json
{
  "nodes": [
    { "id": 1, "name": "Event BeginPlay", "x": 0, "y": 0 },
    { "id": 2, "name": "Branch", "x": 0, "y": 0 }
  ],
  "edges": [
    { "from": 1, "to": 2 }
  ]
}
```

All nodes can have x=0, y=0 - algorithm fixes it.

## Output

Same format but with calculated x,y coordinates.

## Algorithm Details

**Layer Assignment (BFS):**
- Start from nodes with no parents (root nodes)
- Each node gets layer = max(parent layers) + 1
- This creates a left-to-right flow

**Positioning:**
- Nodes in same layer stack vertically
- Configurable horizontal/vertical spacing
- Coordinates calculated from layer + position

**Time Complexity:** O(V + E) where V = nodes, E = edges

## Testing

```bash
./layout_tests
# or
ctest
```

## GUI

Opens automatically after processing. Shows:
- Green boxes for Event nodes
- Orange diamonds for Branch nodes  
- Blue boxes for other nodes
- Arrows showing connections

## Notes

- JSON parser is basic - for demo only
- In production use nlohmann/json or similar
- Layout algorithm could be improved with:
  - Edge crossing minimization
  - Better node ordering within layers
  - Curved edges for better readability