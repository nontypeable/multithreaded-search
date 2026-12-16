#include "loader.h"

#include <fstream>

bool loadLines(const std::string& path, std::vector<std::string>& lines) {
    std::ifstream in(path);
    if (!in) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }

    return true;
}
