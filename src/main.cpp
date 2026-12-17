#include "loader.h"
#include "search.h"

#include <iostream>
#include <string>
#include <thread>
#include <vector>

int main(int argc, char** argv) {
    std::string path = (argc > 1) ? argv[1] : "data/words.txt";
    std::string target = (argc > 2) ? argv[2] : "target";

    int threadsCount = static_cast<int>(std::thread::hardware_concurrency());
    if (threadsCount <= 0) {
        threadsCount = 4;
    }
    if (argc > 3) {
        threadsCount = std::stoi(argv[3]);
    }
    if (threadsCount <= 0) {
        threadsCount = 1;
    }

    std::vector<std::string> lines;
    if (!loadLines(path, lines)) {
        std::cerr << "cannot open file: " << path << std::endl;
        return 1;
    }

    std::vector<int> result = findSubstringParallel(lines, target, threadsCount);

    for (std::size_t i = 0; i < result.size(); ++i) {
        std::cout << "  line " << result[i] << ": " << lines[result[i]] << "\n";
    }

    return 0;
}
