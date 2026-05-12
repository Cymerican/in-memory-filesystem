#include "cse4733/Inode.hpp"

namespace cse4733 {

// Constructor: inode starts unallocated with default values
Inode::Inode()
    : isAllocated(false), fileSize(0), creationTime(0), modificationTime(0) {
    directBlocks.reserve(MAX_DIRECT_BLOCKS);
}

// Mark this inode as in-use and store file info
void Inode::allocate(size_t size, const std::vector<int>& blocks) {
    isAllocated = true;
    fileSize = size;
    creationTime = std::time(nullptr);
    modificationTime = creationTime;
    directBlocks = blocks;
}

// Reset everything when the file is deleted
void Inode::deallocate() {
    isAllocated = false;
    fileSize = 0;
    creationTime = 0;
    modificationTime = 0;
    directBlocks.clear();
}

} // namespace cse4733
