// 06_schedule_and_stride.cpp — static/dynamic/guided, chunking, and stride effects (C++)
#include <iostream>
#include <iomanip>
#include <vector>
#include <numeric>   // std::iota
#include <cstdint>   // std::int64_t
#include <omp.h>

#if __has_include("timer.hpp")
  #include "timer.hpp"
#else
  #include "timer.h"
#endif

static inline void burn(int spins) {
    for (volatile int k = 0; k < spins; ++k) { /* busy */ }
}

int main() {
    const int N = 600;

    // ---- Scheduling demo on an imbalanced loop ----
    std::cout << "== schedule(static) on imbalanced loop\n";
    double t = now_s();
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < N; ++i) {
        burn(10000 + 150 * i); // later iterations heavier
    }
    std::cout << "static:  " << std::fixed << std::setprecision(1)
              << ms_since(t) << " ms\n";

    std::cout << "== schedule(dynamic,4)\n";
    t = now_s();
    #pragma omp parallel for schedule(dynamic,4)
    for (int i = 0; i < N; ++i) {
        burn(10000 + 150 * i);
    }
    std::cout << "dynamic: " << std::fixed << std::setprecision(1)
              << ms_since(t) << " ms (often better load balance)\n";

    std::cout << "== schedule(guided,8)\n";
    t = now_s();
    #pragma omp parallel for schedule(guided,8)
    for (int i = 0; i < N; ++i) {
        burn(10000 + 150 * i);
    }
    std::cout << "guided:  " << std::fixed << std::setprecision(1)
              << ms_since(t) << " ms\n";

    // ---- Stride demo (C++): constant work, vary only the access pattern ----
    std::cout << "\n== Stride access with constant work (parallel)\n";

    // Use a power-of-two size so we can wrap indices with a fast bitmask.
    constexpr std::size_t M = 1u << 24; // 16,777,216 ints (~64 MiB)
    std::vector<int> a(M);
    std::iota(a.begin(), a.end(), 0);

    auto is_pow2 = [](std::size_t x){ return x && ((x & (x - 1)) == 0); };
    if (!is_pow2(a.size())) {
        std::cerr << "Array size must be a power of two for bitmask wrap.\n";
        return 1;
    }
    const std::size_t mask = M - 1;

    // Benchmark one stride. Always do exactly M loads; only the pattern changes.
    auto run_stride = [&](int stride) {
        long long sum = 0;
        double t0 = now_s();
        #pragma omp parallel for reduction(+:sum) schedule(static)
        for (std::int64_t i = 0; i < static_cast<std::int64_t>(M); ++i) {
            std::size_t idx = (static_cast<std::size_t>(i) *
                               static_cast<std::size_t>(stride)) & mask;
            sum += a[idx];
        }
        double ms = ms_since(t0);
        std::cout << "stride=" << std::setw(4) << stride
                  << "  time=" << std::fixed << std::setprecision(1) << ms << " ms"
                  << "  sum="  << sum << '\n';
    };

    // Try a few informative strides
    // 1: contiguous (best locality)
    // 16: ~one int per 64B cache line (poor spatial reuse)
    // 64: large jump, can cause cache set conflicts on many systems
    // 65/77: break power-of-two patterns; often reduces conflict misses
    for (int s : {1, 2, 4, 16, 64, 65, 77}) {
        run_stride(s);
    }

    return 0;
}

