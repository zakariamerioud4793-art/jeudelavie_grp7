#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <optional>
#include "../core/Grid.h"

class FileManager {
public:
    static std::optional<core::Grid> loadGridFromFile(const std::string& path);
    static bool saveGridToFile(const std::string& path, const core::Grid& grid);
};

#endif // FILEMANAGER_H