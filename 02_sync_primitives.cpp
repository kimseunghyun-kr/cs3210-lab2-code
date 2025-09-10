// 02_sync_primitives.cpp — barrier, critical, atomic, ordered, locks (C++)
#include <iostream>
#include <iomanip>
#include <omp.h>

#if __has_include("timer.hpp")
  #include "timer.hpp"
#else
  #include "timer.h"
#endif

int main() {
    // Flush each insertion so interleaving is visible without sleeps.
    std::ios::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);

    std::cout << "== barrier groups ==\n";
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        std::cout << "group A: tid " << tid << std::endl;
        #pragma omp barrier
        std::cout << "group B: tid " << tid << std::endl;
    }

    std::cout << "\n== critical vs atomic for increments ==\n";
    const long long N = 4'000'000LL;

    long long x = 0;
    double t0 = now_s();
    #pragma omp parallel for
    for (long long i = 0; i < N; ++i) {
        #pragma omp critical
        ++x;
    }
    std::cout << "critical: x=" << x
              << " time=" << std::fixed << std::setprecision(1) << ms_since(t0) << " ms\n";

    x = 0; t0 = now_s();
    #pragma omp parallel for
    for (long long i = 0; i < N; ++i) {
        #pragma omp atomic
        ++x;
    }
    std::cout << "atomic:   x=" << x
              << " time=" << std::fixed << std::setprecision(1) << ms_since(t0)
              << " ms (typically faster)\n" << std::endl;;

    std::cout << "\n== ordered: keep print order even in parallel for ==\n";
    #pragma omp parallel for ordered schedule(static)
    for (int i = 0; i < 12; ++i) {
        // tiny dummy work
        for (volatile int k = 0; k < 50'000; ++k) {}
        #pragma omp ordered
        std::cout << i << ' ';
    }
    std::cout << "\n";

    std::cout << "\n== locks: usually slower than reduction/atomic\n";
    omp_lock_t lk; omp_init_lock(&lk);
    x = 0; t0 = now_s();
    #pragma omp parallel for
    for (long long i = 0; i < N; ++i) {
        omp_set_lock(&lk);
        ++x;
        omp_unset_lock(&lk);
    }
    std::cout << "lock:     x=" << x
              << " time=" << std::fixed << std::setprecision(1) << ms_since(t0)
              << " ms (heaviest)\n"<< std::endl;
    omp_destroy_lock(&lk);

    return 0;
}

