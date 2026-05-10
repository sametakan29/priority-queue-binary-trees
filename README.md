# Priority Queue with Binary Trees — Assignment

This project is a C++ data structures assignment that implements a system for managing binary trees organized in priority-based queues. The program reads tree data from a file, constructs binary trees, and runs a multi-round simulation where trees are distributed across multiple queues following a zigzag pattern.

- **Course:** Fall 2025

## Contents

```
priority-queue-binary-trees/
├── include/
│   ├── Agac.hpp        # Binary tree data structure
│   ├── Kuyruk.hpp      # Priority queue implementation
│   ├── List.hpp        # Linked list of queues
│   └── Dosya.hpp       # File I/O operations
├── src/
│   ├── Agac.cpp        # Tree implementation
│   ├── Kuyruk.cpp      # Queue implementation
│   ├── List.cpp        # List implementation
│   ├── Dosya.cpp       # File operations
│   └── Main.cpp        # Application entry point
├── bin/                # Compiled binaries
├── lib/                # Library files
├── doc/                # Documentation
├── makefile            # Build configuration
└── Data.txt            # Input data file
```

## Requirements

- GCC/G++ compiler with C++11 or later
- Make utility

## Build & Run

```bash
make
```

Or manually:

```bash
g++ -std=c++11 -o bin/Main src/Main.cpp src/Agac.cpp src/Kuyruk.cpp src/List.cpp src/Dosya.cpp
```

Then run:

```bash
./bin/Main
```

## Usage

On startup, the program reads `Data.txt` and constructs binary trees organized into priority queues by tree height. You will be prompted to enter the number of simulation turns.

Each turn distributes trees across circular queues in a zigzag pattern — odd operations use FIFO extraction, even operations select the highest-priority tree by height.

The input file `Data.txt` contains space-separated integers, one tree per line:

```
486 960 287
328 353 258 720
920 458 92
```

## Notes

- This is an educational example and kept intentionally simple.
- Maximum 6 trees per queue.
- Ensure `Data.txt` is in the same directory as the executable.

## Author

Abdülsamet Akan

## License

[MIT](https://opensource.org/licenses/MIT)