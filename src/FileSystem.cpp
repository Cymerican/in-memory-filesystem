#include <iostream>

#include "cse4733/FileSystem.hpp"
#include "cse4733/FileAlreadyExistsException.hpp"
#include "cse4733/FileMissingException.hpp"
#include "cse4733/NoAvailableInodeException.hpp"
#include "cse4733/UnformattedFilesystemException.hpp"

namespace cse4733
{

    FileSystem::FileSystem(size_t diskSize, size_t blockSize)
        : diskSize(diskSize), blockSize(blockSize),
          blockManager(diskSize / blockSize),
          inodeTable(diskSize / (blockSize * 10))
    {
    }

    FileSystem::~FileSystem() {}

    bool FileSystem::createFile(const std::string& filename)
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        try {
            unsigned int inodeIndex = allocateInode();
            inodeTable[inodeIndex].allocate(0, std::vector<int>());
            rootDirectory.addFile(filename, inodeIndex);
            return true;
        } catch (const NoAvailableInodeException&) {
            return false;
        } catch (const FileAlreadyExistsException&) {
            return false;
        }
    }

    bool FileSystem::deleteFile(const std::string& filename)
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        try {
            int inodeIndex = findInode(filename);
            Inode& inode = inodeTable[inodeIndex];
            for (int i = 0; i < (int)inode.directBlocks.size(); i++) {
                blockManager.freeBlock((unsigned int)inode.directBlocks[i]);
            }
            releaseInode(inodeIndex);
            rootDirectory.removeFile(filename);
            return true;
        } catch (const FileMissingException&) {
            return false;
        }
    }

    bool FileSystem::writeFile(const std::string& filename, const std::string& data)
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        int inodeIndex = findInode(filename);
        Inode& inode = inodeTable[inodeIndex];
        for (int i = 0; i < (int)inode.directBlocks.size(); i++) {
            blockManager.freeBlock((unsigned int)inode.directBlocks[i]);
        }
        inode.directBlocks.clear();
        std::vector<int> newBlocks = writeDataToBlocks(data);
        inode.allocate(data.size(), newBlocks);
        return true;
    }

    std::string FileSystem::readFile(const std::string& filename)
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        try {
            int inodeIndex = findInode(filename);
            Inode& inode = inodeTable[inodeIndex];
            std::string data = readDataFromBlocks(inode.directBlocks);
            if (data.size() > inode.fileSize) {
                data.resize(inode.fileSize);
            }
            return data;
        } catch (const FileMissingException&) {
            return "";
        }
    }

    std::vector<std::string> FileSystem::listFiles()
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        return rootDirectory.listFiles();
    }

    bool FileSystem::format()
    {
        for (int i = 0; i < (int)inodeTable.size(); i++) {
            inodeTable[i].deallocate();
        }
        rootDirectory = Directory();
        size_t totalBlocks = diskSize / blockSize;
        blockManager = BlockManager(totalBlocks);
        isFormatted = true;
        return true;
    }

    int FileSystem::findInode(const std::string& filename)
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        return rootDirectory.getInodeIndex(filename);
    }

    unsigned int FileSystem::allocateInode()
    {
        if (!isFormatted) {
            throw UnformattedFilesystemException();
        }
        for (unsigned int i = 0; i < inodeTable.size(); i++) {
            if (inodeTable[i].isAllocated == false) {
                return i;
            }
        }
        throw NoAvailableInodeException();
    }

    void FileSystem::releaseInode(int inodeIndex)
    {
        if (inodeIndex >= 0 && (size_t)inodeIndex < inodeTable.size()) {
            inodeTable[inodeIndex].deallocate();
        }
    }

    std::vector<int> FileSystem::writeDataToBlocks(const std::string& data)
    {
        std::vector<int> blockIndexes;
        size_t bSize = blockManager.getBlockSize();
        size_t numBlocks = 0;
        if (data.size() > 0) {
            numBlocks = (data.size() + bSize - 1) / bSize;
        }
        for (size_t i = 0; i < numBlocks; i++) {
            try {
                unsigned int blockIdx = blockManager.allocateBlock();
                blockIndexes.push_back((int)blockIdx);
                size_t offset = i * bSize;
                size_t len = bSize;
                if (offset + len > data.size()) {
                    len = data.size() - offset;
                }
                blockManager.writeBlock(blockIdx, data.substr(offset, len));
            } catch (...) {
                for (int idx : blockIndexes) {
                    blockManager.freeBlock((unsigned int)idx);
                }
                return std::vector<int>();
            }
        }
        return blockIndexes;
    }

    std::string FileSystem::readDataFromBlocks(const std::vector<int>& blockIndexes)
    {
        std::string data = "";
        for (int i = 0; i < (int)blockIndexes.size(); i++) {
            data += blockManager.readBlock((unsigned int)blockIndexes[i]);
        }
        return data;
    }

    size_t FileSystem::getFreeBlockCount() const
    {
        return blockManager.getFreeBlockCount();
    }

    size_t FileSystem::getTotalBlockCount() const
    {
        return blockManager.getTotalBlocks();
    }

} // namespace cse4733
