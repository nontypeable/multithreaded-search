#pragma once

#include <string>
#include <vector>

std::vector<int> findSubstring(const std::vector<std::string>& lines, int left, int right, const std::string& target);

std::vector<int> findSubstringParallel(const std::vector<std::string>& lines, const std::string& target, int threadsCount);
