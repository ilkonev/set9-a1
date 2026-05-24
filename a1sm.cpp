#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> merge(const std::vector<std::string>& mas1, const std::vector<std::string>& mas2) {
    int i = 0;
    int j = 0;

    std::vector<std::string> result;

    while (i < mas1.size() and j < mas2.size()) {
        if (mas1[i] < mas2[j]) {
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

std::vector<std::string> mergeSort(std::vector<std::string>& mas, int l, int r) {
    if (l == r) {
        return {mas[l]};
    }

    const int m = (l + r) / 2;
    const std::vector<std::string> left = mergeSort(mas, l, m);
    const std::vector<std::string> right = mergeSort(mas, m + 1, r);
    return merge(left, right);
}

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<std::string> mas(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> mas[i];
    }

    const std::vector<std::string> result = mergeSort(mas, 0, n - 1);

    for (int i = 0; i < result.size(); ++i) {
        std::cout << result[i] << '\n';
    }
}
