#include "loader.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

std::vector<int> findSubstring(const std::vector<std::string>& lines, int left, int right, const std::string& target) {
    std::vector<int> occurrences;

    for (int i = left; i < right; i++) {
        if (lines[i].find(target) != std::string::npos) {
            occurrences.push_back(i);
        }
    }
    return occurrences;
}

std::vector<int> findSubstringParallel(const std::vector<std::string>& lines, const std::string& target, int threadsCount) {
    int lines_count = lines.size();
    const int chunk = (lines_count + threadsCount - 1) / threadsCount;

    std::vector<std::vector<int>> found(threadsCount);
    std::vector<std::thread> threads;

    for (int t = 0; t < threadsCount; ++t) {
        int left = t * chunk;
        int right = std::min(lines_count, left + chunk);

        threads.emplace_back([&, t, left, right] {
            found[t] = findSubstring(lines, left, right, target);
        });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    std::vector<int> result;
    for (int t = 0; t < threadsCount; ++t) {
        for (auto& x : found[t]) {
            result.push_back(x);
        }
    }
    return result;
}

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
