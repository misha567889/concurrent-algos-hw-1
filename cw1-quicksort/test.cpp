#include "quicksort.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>
#include <string>

template<class Func>
bool internalCheck(std::vector<int> a, Func&& f)
{
    SizedArray b(a.size());
    for (int i = 0; i < a.size(); i++) {
        b[i] = a[i];
    }
    f(b, 0, a.size());
    std::sort(a.begin(), a.end());
    bool ok = true;
    for (int i = 0; i < a.size(); i++) {
        ok &= a[i] == b[i];
    }
    return ok;
}

bool check(std::vector<int> a, const std::string& msg)
{
    if (!internalCheck(a, seqQuicksort)) {
        std::cerr << "seq failed test: " << msg << '\n';
        return true;
    }
    if (!internalCheck(a, seqQuicksort)) {
        std::cerr << "seq failed test: " << msg << '\n';
        return true;
    }
    return false;
}

int main()
{
    int total = 0;
    total += check({1}, "size 1");
    total += check({1, 2, 3, 4, 5}, "sorted");
    total += check({5, 4, 3, 2, 1}, "reversed");
    total += check({}, "empty");
    total += check({1, 3, 2}, "just a random one");
    if (total) {
        std::cerr << "FAIL\n";
        return 1;
    }
    std::cerr << "OK\n";
    return 0;
}
