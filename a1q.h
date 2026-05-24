#pragma once

#include <string>
#include <utility>
#include <vector>

inline int pivot(const std::vector<std::string>& v, int L, int i, int j, int k, long long& cmp) {
    auto isLess = [L, &cmp](const std::string& a, const std::string& b) {
        ++cmp;
        if (a[L] != b[L]) {
            return a[L] < b[L];
        }
        const int n = std::min(a.size(), b.size());
        for (int t = 0; t < n; ++t) {
            ++cmp;
            if (a[t] != b[t]) {
                return a[t] < b[t];
            }
        }
        return a.size() < b.size();
    };
    if ((isLess(v[i], v[j]) && isLess(v[j], v[k])) || (isLess(v[k], v[j]) && isLess(v[j], v[i]))) {
        return j;
    }
    if ((isLess(v[j], v[i]) && isLess(v[i], v[k])) || (isLess(v[k], v[i]) && isLess(v[i], v[j]))) {
        return i;
    }
    return k;
}

inline std::vector<std::string> quickSort(std::vector<std::string>& mas, int L, long long& cmp) {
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

    const int pi = pivot(ost_mas, L, 0, ost_mas.size() / 2, ost_mas.size() - 1, cmp);
    std::string p = mas[pi];

    std::vector<std::string> less;
    std::vector<std::string> equal;
    std::vector<std::string> greater;

    for (int i = 0; i < ost_mas.size(); ++i) {
        ++cmp;
        if (ost_mas[i][L] < p[L]) {
            less.push_back(mas[i]);
        } else if (ost_mas[i][L] > p[L]) {
            ++cmp;
            greater.push_back(mas[i]);
        } else {
            equal.push_back(mas[i]);
        }
    }

    less = quickSort(less, L, cmp);
    equal = quickSort(equal, L + 1, cmp);
    greater = quickSort(greater, L, cmp);

    std::vector<std::string> result;
    result.reserve(excl.size() + less.size() + equal.size() + greater.size());
    result.insert(result.end(), excl.begin(), excl.end());
    result.insert(result.end(), less.begin(), less.end());
    result.insert(result.end(), equal.begin(), equal.end());
    result.insert(result.end(), greater.begin(), greater.end());
    return result;
}

inline std::pair<std::vector<std::string>, long long> quickSort(std::vector<std::string> mas) {
    long long cmp = 0;
    return {quickSort(mas, 0, cmp), cmp};
}
