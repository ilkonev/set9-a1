#pragma once

#include <string>
#include <utility>
#include <vector>

inline std::pair<char, int> lcpCompare(std::string const& s1, std::string const& s2, int k, long long& cmp) {
    int i = k;
    const int min_len_s = std::min(s1.length(), s2.length());
    while (i < min_len_s and s1[i] == s2[i]) {
        ++cmp;
        ++i;
    }

    const int len_s1 = s1.length();
    const int len_s2 = s2.length();
    if (i == min_len_s) {
        if (len_s1 == len_s2) {
            return {'=', i};
        }
        if (len_s1 < len_s2) {
            return {'<', i};
        }
        return {'>', i};
    } else {
        ++cmp;
        if (s1[i] < s2[i]) {
            return {'<', i};
        }
        return {'>', i};
    }
}

inline std::vector<std::pair<std::string, int>> merge(const std::vector<std::pair<std::string, int>>& mas1,
    const std::vector<std::pair<std::string, int>>& mas2, long long& cmp) {
    int i = 0;
    int j = 0;

    std::vector<std::pair<std::string, int>> result;

    std::vector<std::pair<std::string, int>> mas1_copy = mas1;
    std::vector<std::pair<std::string, int>> mas2_copy = mas2;
    while (i < mas1.size() and j < mas2.size()) {

        if (mas1_copy[i].second > mas2_copy[j].second) {
            result.push_back(mas1_copy[i]);
            ++i;
        } else if (mas1_copy[i].second < mas2_copy[j].second) {
            result.push_back(mas2_copy[j]);
            ++j;
        } else {
            const std::pair<char, int> lcp =
                lcpCompare(mas1_copy[i].first, mas2_copy[j].first, mas1_copy[i].second, cmp);

            if (lcp.first == '<') {
                result.push_back(mas1_copy[i]);
                ++i;
                mas2_copy[j].second = lcp.second;
            } else if (lcp.first == '>') {
                result.push_back(mas2_copy[j]);
                ++j;
                mas1_copy[i].second = lcp.second;
            } else {
                result.push_back(mas1_copy[i]);
                ++i;
                mas2_copy[j].second = lcp.second;
            }
        }
    }

    while (i < mas1.size()) {
        result.push_back(mas1_copy[i]);
        ++i;
    }

    while (j < mas2.size()) {
        result.push_back(mas2_copy[j]);
        ++j;
    }
    return result;
}

inline std::vector<std::pair<std::string, int>> mergeSort(std::vector<std::string>& mas, int l, int r, long long& cmp) {
    if (l == r) {
        return {{mas[l], 0}};
    }

    const int m = (l + r) / 2;
    const std::vector<std::pair<std::string, int>> left = mergeSort(mas, l, m, cmp);
    const std::vector<std::pair<std::string, int>> right = mergeSort(mas, m + 1, r, cmp);
    return merge(left, right, cmp);
}

inline std::pair<std::vector<std::string>, long long> mergeSort(std::vector<std::string> mas) {
    long long cmp = 0;
    if (mas.empty()) {
        return {mas, cmp};
    }
    std::vector<std::pair<std::string, int>> sorted = mergeSort(mas, 0, mas.size() - 1, cmp);
    std::vector<std::string> result(sorted.size());
    for (int i = 0; i < sorted.size(); ++i) {
        result[i] = sorted[i].first;
    }
    return {result, cmp};
}
