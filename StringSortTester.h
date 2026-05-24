#pragma once

#include "StringGenerator.h"
#include "a1m.h"
#include "a1q.h"
#include "a1r.h"
#include "a1rq.h"
#include "a1sm.h"
#include "a1sq.h"

#include <chrono>
#include <fstream>
#include <string>
#include <vector>

class StringSortTester {
public:
    static constexpr int minSize = 100;
    static constexpr int maxSize = 3000;
    static constexpr int step = 100;
    static constexpr int repeat = 5;

    struct Measure {
        long long comparisons = 0;
        double timeMs = 0;
    };

    Measure testStandardQuick(const std::vector<std::string>& data) {
        return measure(data, standardQuickSort);
    }

    Measure testStandardMerge(const std::vector<std::string>& data) {
        return measure(data, standardMergeSort);
    }

    Measure testStringQuick(const std::vector<std::string>& data) {
        return measure(data, quickSort);
    }

    Measure testStringMerge(const std::vector<std::string>& data) {
        return measure(data, mergeSort);
    }

    Measure testMsbRadix(const std::vector<std::string>& data) {
        return measure(data, msbRadixSort);
    }

    Measure testMsbRadixQuick(const std::vector<std::string>& data) {
        return measure(data, msbRadixSortWithQuickSort);
    }

    void runAll() {
        StringGenerator gen;
        const std::string& comparisonsFile = "comparisons.csv";
        const std::string& timeFile = "time.csv";
        std::ofstream cmpOut(comparisonsFile);
        std::ofstream timeOut(timeFile);

        cmpOut << "algorithm,data_type,size,comparisons\n";
        timeOut << "algorithm,data_type,size,time_ms\n";

        for (int size = minSize; size <= maxSize; size += step) {
            const std::vector<std::string> random = gen.generateRandom(size);
            const std::vector<std::string> reverse = gen.generateReverseSorted(size);
            const std::vector<std::string> nearly = gen.generateNearlySorted(size);

            writeOne(cmpOut, timeOut, "quick_std", "random", size, testStandardQuick(random));
            writeOne(cmpOut, timeOut, "quick_std", "reverse", size, testStandardQuick(reverse));
            writeOne(cmpOut, timeOut, "quick_std", "nearly", size, testStandardQuick(nearly));

            writeOne(cmpOut, timeOut, "merge_std", "random", size, testStandardMerge(random));
            writeOne(cmpOut, timeOut, "merge_std", "reverse", size, testStandardMerge(reverse));
            writeOne(cmpOut, timeOut, "merge_std", "nearly", size, testStandardMerge(nearly));

            writeOne(cmpOut, timeOut, "quick_str", "random", size, testStringQuick(random));
            writeOne(cmpOut, timeOut, "quick_str", "reverse", size, testStringQuick(reverse));
            writeOne(cmpOut, timeOut, "quick_str", "nearly", size, testStringQuick(nearly));

            writeOne(cmpOut, timeOut, "merge_str", "random", size, testStringMerge(random));
            writeOne(cmpOut, timeOut, "merge_str", "reverse", size, testStringMerge(reverse));
            writeOne(cmpOut, timeOut, "merge_str", "nearly", size, testStringMerge(nearly));

            writeOne(cmpOut, timeOut, "radix", "random", size, testMsbRadix(random));
            writeOne(cmpOut, timeOut, "radix", "reverse", size, testMsbRadix(reverse));
            writeOne(cmpOut, timeOut, "radix", "nearly", size, testMsbRadix(nearly));

            writeOne(cmpOut, timeOut, "radix_quick", "random", size, testMsbRadixQuick(random));
            writeOne(cmpOut, timeOut, "radix_quick", "reverse", size, testMsbRadixQuick(reverse));
            writeOne(cmpOut, timeOut, "radix_quick", "nearly", size, testMsbRadixQuick(nearly));
        }
    }

private:
    using SortFn = std::pair<std::vector<std::string>, long long> (*)(std::vector<std::string>);

    static Measure measure(const std::vector<std::string>& data, SortFn sort) {
        Measure res;
        using clock = std::chrono::high_resolution_clock;

        for (int t = 0; t < repeat; ++t) {
            std::vector<std::string> mas = data;
            const auto start = clock::now();
            const std::pair<std::vector<std::string>, long long> sorted = sort(mas);
            const auto end = clock::now();

            res.comparisons += sorted.second;
            res.timeMs += std::chrono::duration<double, std::milli>(end - start).count();
            (void)sorted;
        }

        res.comparisons /= repeat;
        res.timeMs /= repeat;
        return res;
    }

    static void writeOne(std::ofstream& cmpOut, std::ofstream& timeOut, const std::string& algo,
        const std::string& dataType, int size, const Measure& m) {
        cmpOut << algo << ',' << dataType << ',' << size << ',' << m.comparisons << '\n';
        timeOut << algo << ',' << dataType << ',' << size << ',' << m.timeMs << '\n';
    }
};
