#pragma once

#include <string>
#include <utility>
#include <vector>

inline int standardPivot(const std::vector<std::string>& v, int i, int j, int k, long long& cmp) {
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
    if ((isLess(v[i], v[j]) && isLess(v[j], v[k])) || (isLess(v[k], v[j]) && isLess(v[j], v[i]))) {
        return j;
    }
    if ((isLess(v[j], v[i]) && isLess(v[i], v[k])) || (isLess(v[k], v[i]) && isLess(v[i], v[j]))) {
        return i;
    }
    return k;
}

inline std::vector<std::string> standardQuickSort(std::vector<std::string>& mas, long long& cmp) {
    if (mas.size() <= 1) {
        return mas;
    }

    const int pi = standardPivot(mas, 0, mas.size() / 2, mas.size() - 1, cmp);
    std::string p = mas[pi];

    std::vector<std::string> less;
    std::vector<std::string> equal;
    std::vector<std::string> greater;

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

    for (int i = 0; i < mas.size(); ++i) {
        if (isLess(mas[i], p)) {
            less.push_back(mas[i]);
        } else if (isLess(p, mas[i])) {
            greater.push_back(mas[i]);
        } else {
            equal.push_back(mas[i]);
        }
    }

    less = standardQuickSort(less, cmp);
    greater = standardQuickSort(greater, cmp);

    std::vector<std::string> result;
    result.reserve(less.size() + equal.size() + greater.size());
    result.insert(result.end(), less.begin(), less.end());
    result.insert(result.end(), equal.begin(), equal.end());
    result.insert(result.end(), greater.begin(), greater.end());
    return result;
}

inline std::pair<std::vector<std::string>, long long> standardQuickSort(std::vector<std::string> mas) {
    long long cmp = 0;
    return {standardQuickSort(mas, cmp), cmp};
}
