#include <iostream>
#include <string>
#include <vector>

std::pair<char, int> lcpCompare(std::string const& s1, std::string const& s2, int k) {
    int i = k;
    const int min_len_s = std::min(s1.length(), s2.length());
    while (i < min_len_s and s1[i] == s2[i]) {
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
        if (s1[i] < s2[i]) {
            return {'<', i};
        }
        return {'>', i};
    }
}

std::vector<std::pair<std::string, int>> merge(const std::vector<std::pair<std::string, int>>& mas1,
    const std::vector<std::pair<std::string, int>>& mas2) {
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
            const std::pair<char, int> lcp = lcpCompare(mas1_copy[i].first, mas2_copy[j].first, mas1_copy[i].second);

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


std::vector<std::pair<std::string, int>> mergeSort(std::vector<std::string>& mas, int l, int r) {
    if (l == r) {
        return {{mas[l], 0}};
    }

    const int m = (l + r) / 2;
    const std::vector<std::pair<std::string, int>> left = mergeSort(mas, l, m);
    const std::vector<std::pair<std::string, int>> right = mergeSort(mas, m + 1, r);
    return merge(left, right);
}

int main() {
    int n = 0;
    std::cin >> n;

    std::vector<std::string> mas(n);

    for (int i = 0; i < n; ++i) {
        std::cin >> mas[i];
    }

    std::vector<std::pair<std::string, int>> result = mergeSort(mas, 0, n - 1);

    for (int i = 0; i < result.size(); ++i) {
        std::cout << result[i].first << '\n';
    }
}
