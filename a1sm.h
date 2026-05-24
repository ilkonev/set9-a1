#pragma once

#include <string>
#include <utility>
#include <vector>

inline std::vector<std::string> standardMerge(const std::vector<std::string>& mas1, const std::vector<std::string>& mas2,
    long long& cmp) {
    int i = 0;
    int j = 0;

    std::vector<std::string> result;

    auto isLess = [&cmp](const std::string& a, const std::string& b) {
        const int n = std::min(a.size(), b.size());
        for (int t = 0; t < n; ++t) {
            ++cmp;
            if (a[t] != b[t]) {
                return a[t] < b[t];
            }
        }
        return a.size() < b.size();
    };

    while (i < mas1.size() and j < mas2.size()) {
        if (isLess(mas1[i], mas2[j])) {
            result.push_back(mas1[i]);
            ++i;
        } else {
            result.push_back(mas2[j]);
            ++j;
        }
    }

    while (i < mas1.size()) {
        result.push_back(mas1[i]);
        ++i;
    }

    while (j < mas2.size()) {
        result.push_back(mas2[j]);
        ++j;
    }
    return result;
}

inline std::vector<std::string> standardMergeSort(std::vector<std::string>& mas, int l, int r, long long& cmp) {
    if (l == r) {
        return {mas[l]};
    }

    const int m = (l + r) / 2;
    const std::vector<std::string> left = standardMergeSort(mas, l, m, cmp);
    const std::vector<std::string> right = standardMergeSort(mas, m + 1, r, cmp);
    return standardMerge(left, right, cmp);
}

inline std::pair<std::vector<std::string>, long long> standardMergeSort(std::vector<std::string> mas) {
    long long cmp = 0;
    if (mas.empty()) {
        return {mas, cmp};
    }
    return {standardMergeSort(mas, 0, mas.size() - 1, cmp), cmp};
}
