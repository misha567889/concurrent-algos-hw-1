#include "quicksort.h"
#include <parlay/parallel.h>

namespace {

constexpr size_t MIN_SIZE = (1 << 16);

struct Pair {
    int first;
    int second;
};

template<class Func>
void parallelFor(int l, int r, Func&& f)
{
    if (r - l < MIN_SIZE) {
        for (int i = l; i < r; i++) {
            f(i);
        }
        return;
    }
    int m = (l + r) / 2;
    parlay::par_do(
        [&]() { parallelFor(l, m, f); },
        [&]() { parallelFor(m, r, f); });
}

// ну раз нельзя использовать стандартную библиотеку...
unsigned myRand()
{
    static thread_local unsigned state = 2286661337;
    constexpr unsigned STEP = 1;
    constexpr unsigned MULTIPLIER = 567889;

    state = (state + STEP) * MULTIPLIER;
    return state;
}

unsigned myRand(int l, int r)
{
    return myRand() % (r - l) + l;
}

Pair parPartition(SizedArray& from, SizedArray& to, int ql, int qr, int x)
{
    int n = qr - ql;
    SizedArray less(4 * n);
    SizedArray greater(4 * n);
    auto build = [&](auto&& self, int v, int l, int r) {
        if (r - l < MIN_SIZE) {
            less[v] = greater[v] = 0;
            for (int i = l; i < r; i++) {
                less[v] += from[i] < x;
                greater[v] += from[i] > x;
            }
            return;
        }
        int m = (l + r) / 2;
        parlay::par_do(
            [&]() { self(self, 2 * v + 1, l, m); },
            [&]() { self(self, 2 * v + 2, m, r); });
        less[v] = less[2 * v + 1] + less[2 * v + 2];
        greater[v] = greater[2 * v + 1] + greater[2 * v + 2];
    };
    build(build, 0, ql, qr);

    int totalLess = less[0];
    int totalGreater = greater[0];
    int totalEqual = (qr - ql) - totalLess - totalGreater;
    auto collect = [&](auto&& self, int v, int l, int r, int haveLess = 0, int haveEqual = 0, int haveGreater = 0) {
        if (r - l < MIN_SIZE) {
            int startLess = ql + haveLess;
            int startEqual = ql + totalLess + haveEqual;
            int startGreater = ql + totalLess + totalEqual + haveGreater;
            for (int i = l; i < r; i++) {
                // спасибо курсу PE101 за эту невероятную оптимизацию
                bool less = from[i] < x;
                bool equal = from[i] == x;
                bool greater = from[i] > x;
                int pos = less
                    ? startLess
                    : equal
                        ? startEqual
                        : startGreater;
                to[pos] = from[i];
                startLess += less;
                startEqual += equal;
                startGreater += greater;
            }
            return;
        }
        int m = (l + r) / 2;
        int tmp1 = less[2 * v + 1];
        int tmp3 = greater[2 * v + 1];
        int tmp2 = (m - l) - tmp1 - tmp3;
        parlay::par_do(
            [&]() { self(self, 2 * v + 1, l, m, haveLess, haveEqual, haveGreater); },
            [&]() { self(self, 2 * v + 2, m, r, haveLess + tmp1, haveEqual + tmp2, haveGreater + tmp3); });
    };
    collect(collect, 0, ql, qr);
    return {totalLess, totalEqual};
}

};

void seqQuicksort(SizedArray& a, int l, int r) {
    auto algo = [&](auto&& self, int l, int r) {
        if (r - l < 1) {
            return;
        }
        int x = a[myRand(l, r)];
        int i = l, j = r;
        while (i <= j) {
            while (a[i] < x) {
                i++;
            }
            while (a[j] > x) {
                j--;
            }
            if (i <= j) {
                std::swap(a[i++], a[j--]);
            }
        }
        self(self, l, j);
        self(self, i, r);
    };
    algo(algo, l, r - 1);
}

void parQuicksort(SizedArray& a, int l, int r)
{
    SizedArray buf(a.size());
    auto algo = [&](auto&& self, SizedArray& from, SizedArray& to, int l, int r) {
        if (r - l < MIN_SIZE) {
            if (&from != &a) {
                parallelFor(l, r, [&](int i) { a[i] = from[i]; });
            }
            seqQuicksort(a, l, r);
            return;
        }
        int x = from[myRand(l, r)];
        auto [less, eq] = parPartition(from, to, l, r, x);
        if (&a != &to) {
            parallelFor(l + less, l + less + eq, [&](int i) { a[i] = to[i]; });
        }
        parlay::par_do(
            [&](){ self(self, to, from, l, l + less); },
            [&](){ self(self, to, from, l + less + eq, r); });
    };
    algo(algo, a, buf, l, r);
}
