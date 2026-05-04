# Array-Based Doubly Linked List

This project is an implementation of an efficient doubly linked list where node management is handled via array indices rather than classic pointers. This approach provides better data locality and simplifies structure serialization.

## Technical Details

* **Indexing**: The `next` and `prev` fields store integers (indices) pointing to adjacent elements within a shared memory block.
* **Graphical Dump**: Automatic generation of visual logs using **Graphviz** for fast debugging of node connections.
* **Integrity Checks**: Built-in verification and error handling system to prevent out-of-bounds access or list structure corruption.
* **Performance**: Insertion and deletion operations execute in $O(1)$ time.

## Visualization (Graphviz Dump)

To analyze the list's state, the program generates `.dot` files which are converted into PNG images. This allows for a clear view of current connections, node values, and the state of free cells.

Example dump:
![Current list state](LOGS.png)

## Build and Run

The project is built using a standard `makefile`.

### Prerequisites
* C++ Compiler (GCC/Clang)
* `make` utility
* Installed [Graphviz](https://graphviz