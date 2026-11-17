#include "quicksort.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

constexpr int SIZE = 100'000'000;

// returns nullopt on fail
template<class Func>
std::optional<double> calcTime(int seed, Func&& f)
{
    std::mt19937 rnd(seed);
    SizedArray a(SIZE);
    std::vector<int> b(SIZE);
    std::uniform_int_distribution<> distr(-0x80000000, 0x7fffffff);
    // std::uniform_int_distribution<> distr(-100, 100);
    std::cout << "generating\n";
    for (int i = 0; i < SIZE; i++) {
        a[i] = distr(rnd);
        b[i] = a[i];
    }

    std::cout << "sorting\n";
    auto start = std::chrono::high_resolution_clock::now();
    f(a, 0, a.size());
    auto end = std::chrono::high_resolution_clock::now();
    std::sort(b.begin(), b.end());

    std::cout << "comparing\n";
    for (int i = 0; i < SIZE; i++) {
        if (a[i] != b[i]) {
            std::cerr << "bad at " << i << '\n';
            return std::nullopt;
        }
    }
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

double calcSortTime(int seed)
{
    std::mt19937 rnd(seed);
    std::vector<int> b(SIZE);
    std::uniform_int_distribution<> distr(-0x80000000, 0x7fffffff);
    std::cout << "generating\n";
    for (int i = 0; i < SIZE; i++) {
        b[i] = distr(rnd);
    }
    std::cout << "sorting\n";
    auto start = std::chrono::high_resolution_clock::now();
    std::sort(b.begin(), b.end());
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

const std::array<int, 5> SEEDS{0, 228, 666, 1337, 567889};

int main()
{
    double totalSeqTime = 0;
    double totalParTime = 0;
    double totalSortTime = 0;
    for (auto seed : SEEDS) {
        auto t = calcTime(seed, seqQuicksort);
        if (!t) {
            std::cerr << "sequential failed at seed " << seed << '\n';
            return 1;
        }
        std::cerr << "seq seed " << seed << ": " << *t << '\n';
        totalSeqTime += *t;

        t = calcTime(seed, parQuicksort);
        if (!t) {
            std::cerr << "parallel failed at seed " << seed << '\n';
            return 2;
        }
        std::cerr << "par seed " << seed << ": " << *t << '\n';
        totalParTime += *t;

        double ttt = calcSortTime(seed);
        std::cerr << "sort seed " << seed << ": " << ttt << '\n';
        totalSortTime += ttt;
    }
    std::cout << std::setprecision(3) << std::fixed;
    std::cout << "avg seq: " << totalSeqTime / SEEDS.size() << '\n';
    std::cout << "avg par: " << totalParTime / SEEDS.size() << '\n';
    std::cout << "avg sort: " << totalSortTime / SEEDS.size() << '\n';
}
