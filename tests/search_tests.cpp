#include "search.h"

#include <iostream>
#include <string>
#include <vector>

bool check(const std::vector<int>& actual, const std::vector<int>& expected) {
    if (actual == expected) {
        return true;
    }
    std::cerr << "Expected:";
    for (int index : expected) std::cerr << ' ' << index;
    std::cerr << "\nActual:";
    for (int index : actual) std::cerr << ' ' << index;
    std::cerr << '\n';
    return false;
}

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    const std::string name = argv[1];
    bool passed = false;

    if (name == "empty_array") {
        passed = check(findSubstringParallel({}, "a", 4), {});
    } else if (name == "empty_substring") {
        passed = check(findSubstringParallel({"abc", "", "def"}, "", 2), {0, 1, 2});
    } else if (name == "no_matches") {
        passed = check(findSubstringParallel({"abc", "def", "ghi"}, "z", 2), {});
    } else if (name == "all_match") {
        passed = check(findSubstringParallel({"abc", "ba", "a", "cat"}, "a", 3), {0, 1, 2, 3});
    } else if (name == "different_chunks") {
        passed = check(findSubstringParallel({"hit", "no", "no", "hit", "hit", "no", "no", "hit"}, "hit", 4), {0, 3, 4, 7});
    } else if (name == "more_threads_than_lines") {
        passed = check(findSubstringParallel({"hit", "no", "hit"}, "hit", 8), {0, 2});
    } else if (name == "single_thread") {
        passed = check(findSubstringParallel({"no", "hit", "no", "hit"}, "hit", 1), {1, 3});
    } else if (name == "single_line") {
        passed = check(findSubstringParallel({"prefix-target-suffix"}, "target", 4), {0});
    } else if (name == "uneven_chunks") {
        passed = check(findSubstringParallel({"no", "hit", "hit", "no", "hit", "no", "hit"}, "hit", 3), {1, 2, 4, 6});
    } else if (name == "empty_lines") {
        passed = check(findSubstringParallel({"", "a", "", "ba"}, "a", 2), {1, 3});
    } else if (name == "repeated_occurrences") {
        passed = check(findSubstringParallel({"aaaa", "baaa", "none"}, "aa", 2), {0, 1});
    } else if (name == "case_sensitive") {
        passed = check(findSubstringParallel({"Target", "target", "TARGET"}, "target", 2), {1});
    } else if (name == "longer_target") {
        passed = check(findSubstringParallel({"a", "ab", ""}, "abc", 2), {});
    } else if (name == "sequential_range") {
        passed = check(findSubstring({"hit", "no", "hit", "hit"}, 1, 3, "hit"), {2});
    } else if (name == "sequential_equivalence") {
        std::vector<std::string> lines;
        for (int i = 0; i < 101; ++i) {
            lines.push_back(i % 3 == 0 ? "hit" : "miss");
        }
        const auto expected = findSubstring(lines, 0, static_cast<int>(lines.size()), "hit");
        passed = true;
        for (int count : {1, 2, 3, 7, 16}) {
            if (!check(findSubstringParallel(lines, "hit", count), expected)) {
                passed = false;
            }
        }
    } else {
        std::cerr << "Unknown test: " << name << '\n';
        return 2;
    }
    return passed ? 0 : 1;
}
