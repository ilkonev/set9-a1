#include <iostream>
#include <vector>
#include <string>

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

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<std::string> mas(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> mas[i];
    }

    const std::vector<std::string> result = quickSort(mas, 0);
    for (int i = 0; i < result.size(); ++i) {
        std::cout << result[i] << '\n';
    }
}
