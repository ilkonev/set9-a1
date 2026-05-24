#include <iostream>
#include <vector>
#include <string>

int pivot(const std::vector<std::string>& v, int i, int j, int k) {
    auto isLess = [](const std::string& a, const std::string& b) {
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

std::vector<std::string> quickSort(std::vector<std::string>& mas) {
    if (mas.size() <= 1) {
        return mas;
    }

    const int pi = pivot(mas, 0, mas.size() / 2, mas.size() - 1);
    std::string p = mas[pi];

    std::vector<std::string> less;
    std::vector<std::string> equal;
    std::vector<std::string> greater;

    for (int i = 0; i < mas.size(); ++i) {
        if (mas[i] < p) {
            less.push_back(mas[i]);
        } else if (mas[i] > p) {
            greater.push_back(mas[i]);
        } else {
            equal.push_back(mas[i]);
        }
    }

    less = quickSort(less);
    greater = quickSort(greater);

    std::vector<std::string> result;
    result.reserve(less.size() + equal.size() + greater.size());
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

    const std::vector<std::string> result = quickSort(mas);
    for (int i = 0; i < result.size(); ++i) {
        std::cout << result[i] << '\n';
    }
}
