#include "cse4733/Directory.hpp"
#include "cse4733/FileAlreadyExistsException.hpp"
#include "cse4733/FileMissingException.hpp"

namespace cse4733 {

Directory::Directory() {}

void Directory::addFile(const std::string& filename, int inodeIndex) {
    if (fileExists(filename)) {
        throw FileAlreadyExistsException(filename);
    }
    fileTable[filename] = inodeIndex;
}

void Directory::removeFile(const std::string& filename) {
    if (!fileExists(filename)) {
        throw FileMissingException(filename);
    }
    fileTable.erase(filename);
}

unsigned int Directory::getInodeIndex(const std::string& filename) const {
    if (!fileExists(filename)) {
        throw FileMissingException(filename);
    }
    return fileTable.at(filename);
}

std::vector<std::string> Directory::listFiles() const {
    std::vector<std::string> files;
    for (auto& entry : fileTable) {
        files.push_back(entry.first);
    }
    return files;
}

bool Directory::fileExists(const std::string& filename) const {
    return fileTable.find(filename) != fileTable.end();
}

} // namespace cse4733
