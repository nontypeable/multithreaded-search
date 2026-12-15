#include <iostream>
#include <string>
#include <vector>

std::vector<int> findSubstring(const std::vector<std::string> lines, int left, int right, const std::string target) {
    std::vector<int> occurrences;

    for (int i = left; i < right; i++) {
        if (lines[i].find(target) != std::string::npos) {
            occurrences.push_back(i);
        }
    }
    return occurrences;
}

int main() {
    std::cout << "Hello!" << std::endl;

    return 0;
}
