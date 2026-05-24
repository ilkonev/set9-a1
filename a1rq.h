#pragma once

#include "a1q.h"

#include <array>
#include <string>
#include <utility>
#include <vector>

inline std::vector<std::string> msbRadixSortWithQuickSort(std::vector<std::string> mas, int L, long long& cmp) {
    if (mas.size() <= 1) {
        return mas;
    }

    std::vector<std::string> excl;
    std::vector<std::string> ost_mas;

    for (int i = 0; i < mas.size(); ++i) {
        if (mas[i].size() == L) {
            excl.push_back(mas[i]);
        } else {
            ost_mas.push_back(mas[i]);
        }
    }

    if (ost_mas.size() == 0) {
        return excl;
    }

    if (ost_mas.size() < 74) {
        std::vector<std::string> ost_mas_sort = quickSort(ost_mas, L, cmp);
        std::vector<std::string> result;
        result.reserve(excl.size() + ost_mas_sort.size());
        result.insert(result.end(), excl.begin(), excl.end());
        result.insert(result.end(), ost_mas_sort.begin(), ost_mas_sort.end());
        return result;
    }

    constexpr int N = 256;
    std::array<int, N> count = { 0 };

    for (int i = 0; i < ost_mas.size(); ++i) {
        count[ost_mas[i][L]]++;
    }

    std::array<int, N> pos = { 0 };
    pos[0] = 0;
    for (int i = 1; i < N; ++i) {
        pos[i] = pos[i - 1] + count[i - 1];
    }

    std::vector<std::string> out(ost_mas.size());
    std::array<int, N> next = pos;
    for (int i = 0; i < ost_mas.size(); ++i) {
        out[next[ost_mas[i][L]]++] = ost_mas[i];
    }

    std::vector<std::string> result;
    result.reserve(excl.size() + ost_mas.size());
    result.insert(result.end(), excl.begin(), excl.end());

    for (int i = 0; i < N; ++i) {
        const int s = pos[i];
        const int e = (i + 1 < N) ? pos[i + 1] : static_cast<int>(ost_mas.size());
        if (e - s > 0) {
            const std::vector<std::string> equals(out.begin() + s, out.begin() + e);
            std::vector<std::string> equalSort = msbRadixSortWithQuickSort(equals, L + 1, cmp);
            result.insert(result.end(), equalSort.begin(), equalSort.end());
        }
    }

    return result;
}

inline std::pair<std::vector<std::string>, long long> msbRadixSortWithQuickSort(std::vector<std::string> mas) {
    long long cmp = 0;
    return {msbRadixSortWithQuickSort(mas, 0, cmp), cmp};
}
