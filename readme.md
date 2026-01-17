# 🧠 Mini Heap Allocator (from Scratch in C)

This repository contains a **minimal, educational heap allocator** written in C.
The goal of this project is not performance or completeness, but **deep understanding** of how memory allocation works under the hood.

This is built step by step from raw byte-addressable memory, deliberately avoiding libc `malloc`/`free`, so every pointer movement and byte offset is explicit and visible.

The project is intended as a learning playground for:

* Low-level C programming
* Pointer arithmetic
* Memory layout and alignment
* Heap internals
* Preparation for exploit development and binary exploitation

---

## ✨ What This Project Is

* A **toy allocator** implemented on top of a static byte array
* A way to understand how `malloc` and `free` *actually* work
* A controlled environment to reason about heap corruption, fragmentation, and metadata

This allocator is intentionally **dumb** at first. Complexity is added gradually.

---

## 🧱 Heap Model

* A fixed-size heap stored in a global byte array
* Memory is **byte-addressable**
* Each allocation is preceded by a metadata header (`block_t`)

```
+--------------------+
| block_t header     |
| size               |
| free flag          |
+--------------------+
| user memory        |
| (block->size)      |
+--------------------+
```

The allocator returns a pointer to **user memory**, not the header.

---

## 🧩 Current Implementation

### Heap Initialization

* A single large free block is created at startup
* Metadata lives *inside* the heap itself

### Custom `malloc`

* Checks if the first block is free
* Marks it allocated
* Returns a pointer past the header

### Custom `free`

* Converts user pointer back to its block header
* Marks the block as free

---

## 📌 Current Features

* Static heap allocation
* Explicit block metadata
* Custom `malloc` and `free`
* Byte-accurate pointer arithmetic
* Header-to-user and user-to-header conversion

---

## 🚧 Planned Features

These will be implemented incrementally:

* Block walking (support multiple allocations)
* Block splitting
* Coalescing adjacent free blocks
* Alignment handling
* Heap visualization / debugging helpers
* Intentional bugs for exploitation practice

---

## 🛠️ Build & Run

Compile with warnings enabled (recommended):

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 allocator.c -o allocator
```

Run:

```bash
./allocator
```

Optional (very recommended for learning):

```bash
gcc -Wall -Wextra -fsanitize=address -g allocator.c -o allocator
```

---


