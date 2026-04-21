# Log Analyzer

Fast console application for parsing, analyzing and filtering system log files.

## Features

- Parse structured log files
- Filter by timestamp, level, source, message
- Time range queries
- Substring search in messages
- Combine multiple filters
- Interactive CLI mode
- Unit tests with GTest

## Log Format

```
[TIMESTAMP] [LOG_LEVEL] [SOURCE] Message
```

Example:
```
[2023-10-25T10:00:00] [INFO] [AuthService] User logged in successfully
[2023-10-25T10:05:12] [ERROR] [Database] Connection timeout
```

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

### Interactive mode:
```bash
./log_analyzer example_logs.txt
```

### Available commands:

- `all` - Show all log entries
- `level ERROR` - Filter by log level
- `source AuthService` - Filter by source
- `message Transaction` - Search for text in message
- `combined` - Combine multiple filters (interactive prompts)
- `quit` - Exit

### Examples from spec:

**Example 1: Filter by source**
```
> source AuthService
Found 2 entries:
[2023-10-25T10:00:00] [INFO] [AuthService] User logged in successfully
[2023-10-25T10:15:30] [WARN] [AuthService] Multiple failed login attempts
```

**Example 2: Combined filter (level + time range)**
```
> combined
  Level: ERROR
  Source: 
  Message: 
  Time from: 2023-10-25T10:00:00
  Time to: 2023-10-25T10:10:00

Found 1 entries:
[2023-10-25T10:05:12] [ERROR] [Database] Connection timeout
```

**Example 3: Partial message match**
```
> message Transaction
Found 2 entries:
[2023-10-25T10:20:00] [ERROR] [Payment] Transaction rejected: insufficient funds
[2023-10-25T10:25:00] [INFO] [Payment] Transaction 12345 processed
```

## Implementation Details

### Architecture

- `LogParser` - Reads and parses log files
- `QueryEngine` - Filters entries based on criteria
- `LogEntry` - Data structure for log entries

### Query Engine

Uses simple linear scan with O(n) complexity for queries.
For each query:
1. Iterate through all entries
2. Apply each filter criterion
3. Return matches

### Filtering

- **Timestamp**: Converted to epoch time for fast comparison
- **Level/Source**: Exact string match
- **Message**: Substring search using std::string::find()

### Time Complexity

- Parse: O(n) where n = number of lines
- Query: O(n * m) where m = number of filters (typically small)

### Possible Improvements

For large log files:
- Index by timestamp (binary search for time ranges)
- Hash index by source/level
- Trie for message prefix search
- Bloom filter for quick negative lookups

Current implementation prioritizes simplicity and correctness.

## Testing

```bash
./log_tests
# or
ctest
```

Tests cover:
- Log line parsing
- Invalid formats
- Filter combinations
- Edge cases

## File Structure

```
log-analyzer/
├── CMakeLists.txt
├── README.md
├── example_logs.txt
├── include/
│   ├── log_entry.h
│   ├── log_parser.h
│   └── query_engine.h
├── src/
│   ├── log_entry.cpp
│   ├── log_parser.cpp
│   ├── query_engine.cpp
│   └── main.cpp
└── tests/
    ├── test_parser.cpp
    └── test_query.cpp
```