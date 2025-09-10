// 01_parallel_for_race_vs_reduction.cpp — race vs reduction(+:sum) [C++]
#include <iostream>
#include <cstdlib>   // std::getenv, std::strtoll
#include <cstdint>
#include <omp.h>

static long long env_ll(const char* key, long long def) {
    if (const char* s = std::getenv(key)) {
        char* end = nullptr;
        long long v = std::strtoll(s, &end, 10);
        if (end != s) return v;
    }
    return def;
}

int main() {
    const long long N = env_ll("N", 1000000);
    const long long expected = N * (N + 1) / 2;

    std::cout << "== RACE (no reduction): expect WRONG sum\n";
    volatile long long sum = 0;            // shared; volatile does NOT fix data races
    #pragma omp parallel for
    for (long long i = 1; i <= N; ++i) {
        sum += i;                           // data race
    }
    std::cout << "sum=" << sum << "  expected=" << expected << '\n';

    std::cout << "\n== CORRECT using reduction(+:rsum)\n";
    long long rsum = 0;
    #pragma omp parallel for reduction(+:rsum)
    for (long long i = 1; i <= N; ++i) {
        rsum += i;                          // no race
    }
    std::cout << "sum=" << rsum << "  expected=" << expected << '\n';

    return 0;
}

