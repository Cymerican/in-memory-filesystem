#include "cse4733/BlockManager.hpp"
#include "cse4733/InvalidBlockIndexException.hpp"
#include "cse4733/NoFreeBlockAvailableException.hpp"

#include <iostream>

namespace cse4733 {

// Constructor: set up all blocks as free
BlockManager::BlockManager(size_t totalBlocks)
    : blockSize(64), blocks(totalBlocks), freeBlocks(totalBlocks, true) {}

// Find the first free block, mark it used, and return its index
unsigned int BlockManager::allocateBlock() {
    for (unsigned int i = 0; i < freeBlocks.size(); i++) {
        if (freeBlocks[i] == true) {
            freeBlocks[i] = false;
            return i;
        }
    }
    throw NoFreeBlockAvailableException();
}

// Mark a block as free and clear its data
void BlockManager::freeBlock(unsigned int blockIndex) {
    if (blockIndex >= freeBlocks.size()) {
        throw InvalidBlockIndexException(blockIndex);
    }
    freeBlocks[blockIndex] = true;
    blocks[blockIndex] = "";
}

// Allocate multiple blocks at once
// If we run out of space, free what we already allocated and rethrow
std::vector<int> BlockManager::allocateBlocks(size_t numBlocks) {
    std::vector<int> allocated;

    try {
        for (size_t i = 0; i < numBlocks; i++) {
            unsigned int idx = allocateBlock();
            allocated.push_back((int)idx);
        }
    } catch (const NoFreeBlockAvailableException&) {
        try {
            for (int idx : allocated) {
                freeBlock((unsigned int)idx);
            }
        } catch (const InvalidBlockIndexException& e) {
            std::cerr << "Error freeing block: " << e.what() << "\n";
            throw;
        }
        throw;
    }

    return allocated;
}

// Write a string into a block
void BlockManager::writeBlock(unsigned int blockIndex, const std::string& data) {
    if (blockIndex >= blocks.size()) {
        throw InvalidBlockIndexException(blockIndex);
    }
    blocks[blockIndex] = data;
}

// Read the string stored in a block
std::string BlockManager::readBlock(unsigned int blockIndex) const {
    if (blockIndex >= blocks.size()) {
        throw InvalidBlockIndexException(blockIndex);
    }
    return blocks[blockIndex];
}

size_t BlockManager::getBlockSize() const {
    return blockSize;
}

size_t BlockManager::getTotalBlocks() const {
    return blocks.size();
}

// Count how many blocks are still free
size_t BlockManager::getFreeBlockCount() const {
    size_t count = 0;
    for (unsigned int i = 0; i < freeBlocks.size(); i++) {
        if (freeBlocks[i] == true) {
            count++;
        }
    }
    return count;
}

} // namespace cse4733
