# Simple Key-Value Database in C

A lightweight, educational key-value database implementation in C featuring hash table storage, CSV persistence, and comprehensive performance monitoring.

## Features

- **In-Memory Hash Table**: Fast key-value operations using djb2 hash function with chaining
- **Persistent Storage**: Data saved to CSV file for persistence across sessions
- **Performance Monitoring**: Detailed timing statistics for all operations
- **Command-Line Interface**: Interactive CLI with simple commands

## Architecture

### Core Components

1. **Hash Table**: Fixed-size array of buckets (100 buckets by default)
2. **Collision Resolution**: Chaining using linked lists
3. **Performance Tracking**: Microsecond-precision timing for all operations
4. **File I/O**: Simple CSV format for data persistence

### Data Structures

```c
// Node for hash table chaining
typedef struct Node {
    char key[MAX_KEY_SIZE];      // Key string (max 256 chars)
    char value[MAX_VALUE_SIZE];  // Value string (max 1024 chars)  
    struct Node* next;           // Next node in chain
} Node;

// Hash map with fixed number of buckets
typedef struct {
    Node* buckets[HASH_SIZE];    // Array of bucket heads
} HashMap;

// Performance statistics tracking
typedef struct {
    double total_time;           // Total time in microseconds
    unsigned long operations;    // Number of operations
} PerformanceStats;
```

## Performance Metrics

The database tracks performance for four operation types:

1. **READ Operations** (GET commands)
2. **WRITE Operations** (SET commands)
3. **FILE SAVE Operations** (persistence writes)
4. **FILE LOAD Operations** (startup data loading)

Each metric includes:
- Total number of operations
- Total time spent (microseconds)
- Average time per operation

## Building and Running

### Prerequisites
- GCC compiler
- Make utility
- POSIX-compliant system (for `gettimeofday`)

### Build
```bash
make
```

### Run
```bash
./kvstore
```

### Clean
```bash
make clean
```

## Usage

### Available Commands

- `set <key> <value>` - Store a key-value pair
- `get <key>` - Retrieve value for a key
- `save` - Manually save database to file
- `stats` - Display performance statistics
- `quit` - Save and exit (shows final stats)

### Example Session

```
Simple Key-Value Database (with performance monitoring)
Commands: set <key> <value>, get <key>, save, stats, quit
> set name Alice
OK
> set age 25
OK
> get name
Alice
> get age
25
> stats

=== PERFORMANCE STATISTICS ===
READ Operations:
  Total operations: 2
  Total time: 15.00 microseconds
  Average time per operation: 7.50 microseconds
WRITE Operations:
  Total operations: 2
  Total time: 25.00 microseconds
  Average time per operation: 12.50 microseconds
===============================
> quit

=== PERFORMANCE STATISTICS ===
READ Operations:
  Total operations: 2
  Total time: 15.00 microseconds
  Average time per operation: 7.50 microseconds
WRITE Operations:
  Total operations: 2
  Total time: 25.00 microseconds
  Average time per operation: 12.50 microseconds
FILE SAVE Operations:
  Total operations: 1
  Total time: 125.00 microseconds
  Average time per operation: 125.00 microseconds
===============================
```

## File Format

Data is stored in `database.csv` with simple comma-separated format:
```
key1,value1
key2,value2
key3,value3
```

## Implementation Details

### Hash Function
Uses the djb2 algorithm (hash * 33 + c) for good distribution and simplicity.

### Collision Handling
Implements chaining with linked lists. New nodes are inserted at the head for O(1) insertion.

### Memory Management
- Proper allocation/deallocation of hash map and nodes
- String bounds checking to prevent buffer overflows
- Cleanup on program exit

### Performance Timing
- Uses `gettimeofday()` for microsecond precision
- Measures end-to-end operation time including hash computation and traversal
- Separate tracking for in-memory vs file operations

## Limitations (Current Implementation)

1. **Fixed Hash Table Size**: 100 buckets, no dynamic resizing
2. **String-Only Values**: No support for different data types
3. **No Concurrency**: Single-threaded operations only
4. **Simple File Format**: CSV format, not optimized for large datasets
5. **Memory Usage**: All data kept in memory, no LRU eviction
6. **No Transactions**: No ACID properties or rollback capability

## Learning Objectives

This implementation serves as a foundation for understanding:

- Hash table data structures and algorithms
- File I/O and persistence mechanisms
- Performance measurement and optimization
- Memory management in C
- Command-line interface development

## Future Enhancements (Optimization Phase)

Planned improvements for performance optimization:

1. **Dynamic Resizing**: Automatic hash table growth/shrink
2. **Better Hash Functions**: Compare performance of different algorithms
3. **Binary Storage**: More efficient file formats (B-trees, LSM trees)
4. **Memory Pool**: Custom memory allocation for better performance
5. **Bloom Filters**: Fast negative lookups
6. **Compression**: Value compression for storage efficiency
7. **Threading**: Concurrent read/write operations
8. **Caching**: LRU cache with configurable size limits

## Version History

- **v1.0 (Initial Phase)**: Basic hash table with CSV persistence and performance monitoring

## License

This project is for educational purposes. Feel free to use and modify for learning.