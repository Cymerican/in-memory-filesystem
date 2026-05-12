# In-Memory Filesystem — CSE 4733 Operating Systems

An in-memory filesystem implementation in C++ simulating core OS-level storage concepts including inodes, block management, and directory structures. Built using CMake with a modular class design.

---

## Features

- **Filesystem formatting** — initializes the disk and resets all state before use
- **File creation and deletion** — allocates/frees inodes and data blocks dynamically
- **File read and write** — block-level data storage with direct block addressing
- **Inode table** — tracks file metadata including size and allocated block indices
- **Block manager** — manages free/used blocks across the simulated disk
- **Directory** — maintains a mapping of filenames to inode indices
- **Custom exceptions** — handles error cases including:
  - `NoAvailableInodeException`
  - `NoFreeBlockAvailableException`
  - `FileMissingException`
  - `FileAlreadyExistsException`
  - `UnformattedFilesystemException`

---

## Project Structure

```
in-memory-filesystem/
├── CMakeLists.txt
├── src/
│   ├── main.cpp           # Driver with step-by-step filesystem tests
│   ├── FileSystem.cpp     # Core filesystem logic
│   ├── BlockManager.cpp   # Block allocation and freeing
│   ├── Directory.cpp      # Filename-to-inode mapping
│   └── Inode.cpp          # Inode allocation and metadata
└── include/
    └── cse4733/
        ├── FileSystem.hpp
        ├── BlockManager.hpp
        ├── Directory.hpp
        ├── Inode.hpp
        └── [Exception headers]
```

---

## How It Works

1. **Format** — The filesystem must be formatted before use. This initializes the inode table and block manager.
2. **Create** — A new file allocates an inode from the inode table and registers it in the root directory.
3. **Write** — Data is broken into blocks and stored via the block manager. The inode tracks the block indices.
4. **Read** — The inode's block list is traversed to reconstruct the file's data.
5. **Delete** — All blocks are freed, the inode is released, and the directory entry is removed.

---

## How to Build and Run

### Prerequisites
- GCC / G++
- CMake 3.10+

### Build
```bash
mkdir build
cd build
cmake ..
make
```

### Run
```bash
./Lab11
```

---

## Key Concepts Demonstrated

- **Inode-based file systems** — similar to Unix/Linux ext2/ext3 design
- **Block-level storage** — direct block addressing for file data
- **Resource management** — proper allocation and freeing of inodes and blocks
- **Exception-driven error handling** in C++
- **Modular OOP design** with separate classes for each filesystem component

---

## Built With

- C++17
- CMake

---

## Author

**Cyrus** — Computer Science, Mississippi State University  
[GitHub](https://github.com/Cymerican)
