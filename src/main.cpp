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
        int left = t * chunk;
        for (auto& x : found[t]) {
            result.push_back(x);
        }
    }
    return result;
}

int main() {
    std::vector<std::string> lines = {"aa", "aaaa", "aaaaaa", "bb", "12", "asdf", "sdfg"};
    std::vector<int> result = findSubstringParallel(lines, "aa", 3);
    for (auto& i : result) {
        std::cout << i << std::endl;
    }

    return 0;
}
