#include <iostream>
#include <string>
#include <vector>
#include <array>

int pivot(const std::vector<std::string>& v, int L, int i, int j, int k) {
    auto isLess = [L](const std::string& a, const std::string& b) {
        char ca = a[L];
        char cb = b[L];
        if (ca != cb) return ca < cb;
        return a < b;
    };
    if ((isLess(v[i], v[j]) && isLess(v[j], v[k])) || (isLess(v[k], v[j]) && isLess(v[j], v[i]))) {
        return j;
    }
    if ((isLess(v[j], v[i]) && isLess(v[i], v[k])) || (isLess(v[k], v[i]) && isLess(v[i], v[j]))) {
        return i;
    }
    return k;
}

std::vector<std::string> quickSort(std::vector<std::string>& mas, int L) {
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

    const int pi = pivot(ost_mas, L, 0, ost_mas.size() / 2, ost_mas.size() - 1);
    std::string p = mas[pi];

    std::vector<std::string> less;
    std::vector<std::string> equal;
    std::vector<std::string> greater;

    for (int i = 0; i < ost_mas.size(); ++i) {
        if (ost_mas[i][L] < p[L]) {
            less.push_back(mas[i]);
        } else if (ost_mas[i][L] > p[L]) {
            greater.push_back(mas[i]);
        } else {
            equal.push_back(mas[i]);
        }
    }

    less = quickSort(less, L);
    equal = quickSort(equal, L + 1);
    greater = quickSort(greater, L);

    std::vector<std::string> result;
    result.reserve(excl.size() + less.size() + equal.size() + greater.size());
    result.insert(result.end(), excl.begin(), excl.end());
    result.insert(result.end(), less.begin(), less.end());
    result.insert(result.end(), equal.begin(), equal.end());
    result.insert(result.end(), greater.begin(), greater.end());
    return result;
}

std::vector<std::string> msbRadixSort(std::vector<std::string> mas, int L) {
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
        std::vector<std::string> ost_mas_sort = quickSort(ost_mas, L);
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
            std::vector<std::string> equalSort = msbRadixSort(equals, L + 1);
            result.insert(result.end(), equalSort.begin(), equalSort.end());
        }
    }

    return result;
}

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<std::string> mas(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> mas[i];
    }

    std::vector<std::string> result = msbRadixSort(mas, 0);
    for (int i = 0; i < result.size(); ++i) {
        std::cout << result[i] << '\n';
    }
}
