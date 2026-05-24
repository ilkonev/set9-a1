#pragma once

#include <algorithm>
#include <random>
#include <string>
#include <vector>

class StringGenerator {
public:
    static constexpr int maxSize = 3000;
    static constexpr int minLen = 10;
    static constexpr int maxLen = 200;

    explicit StringGenerator() : rnd_(std::random_device{}()) {}

    std::vector<std::string> generateRandom(int size) {
        ensureRandom();
        return {random_.begin(), random_.begin() + size};
    }

    std::vector<std::string> generateReverseSorted(int size) {
        ensureReverse();
        return {reverse_.begin(), reverse_.begin() + size};
    }

    std::vector<std::string> generateNearlySorted(int size) {
        ensureNearlySorted();
        return {nearly_.begin(), nearly_.begin() + size};
    }

private:
    std::mt19937 rnd_;
    std::vector<std::string> random_;
    std::vector<std::string> reverse_;
    std::vector<std::string> nearly_;

    std::string makeRandomString() {
        std::uniform_int_distribution<int> lenDist(minLen, maxLen);
        std::uniform_int_distribution<int> charDist(0, 73);

        const int len = lenDist(rnd_);
        std::string s(len, 'a');
        for (int i = 0; i < len; ++i) {
            s[i] = alphabet[charDist(rnd_)];
        }
        return s;
    }

    void ensureRandom() {
        if (!random_.empty()) {
            return;
        }
        random_.resize(maxSize);
        for (int i = 0; i < maxSize; ++i) {
            random_[i] = makeRandomString();
        }
    }

    void ensureReverse() {
        if (!reverse_.empty()) {
            return;
        }
        ensureRandom();
        reverse_ = random_;
        std::sort(reverse_.begin(), reverse_.end());
        std::reverse(reverse_.begin(), reverse_.end());
    }

    void ensureNearlySorted() {
        if (!nearly_.empty()) {
            return;
        }
        ensureRandom();
        nearly_ = random_;
        std::sort(nearly_.begin(), nearly_.end());
        std::uniform_int_distribution<int> indexDist(0, maxSize - 1);
        for (int i = 0; i < maxSize / 50; ++i) {
            std::swap(nearly_[indexDist(rnd_)], nearly_[indexDist(rnd_)]);
        }
    }

     static constexpr char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-";
};
