// 10_mergesort_tasks.cpp — task-based parallel mergesort (C++-style)
#include <iostream>
#include <vector>
#include <algorithm>  // std::is_sorted, std::copy
#include <omp.h>
#include <iomanip>

#if __has_include("timer.hpp")
  #include "timer.hpp"
#else
  #include "timer.h"
#endif

static inline void merge(int* a, int l, int m, int r, int* tmp) {
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    }
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];
    std::copy(tmp + l, tmp + r, a + l);  // C++ copy instead of memcpy
}

static void mergesort(int* a, int l, int r, int* tmp, int cutoff) {
    const int n = r - l;
    if (n <= cutoff) {
        // small: insertion sort (cache-friendly)
        for (int i = l + 1; i < r; ++i) {
            int x = a[i], j = i - 1;
            while (j >= l && a[j] > x) { a[j + 1] = a[j]; --j; }
            a[j + 1] = x;
        }
        return;
    }

    const int m = l + n / 2;

    // Create tasks only when it's worth it (avoid tiny tasks)
    #pragma omp task firstprivate(a, l, m, tmp, cutoff) if (n > (cutoff << 1))
    mergesort(a, l, m, tmp, cutoff);

    #pragma omp task firstprivate(a, m, r, tmp, cutoff) if (n > (cutoff << 1))
    mergesort(a, m, r, tmp, cutoff);

    #pragma omp taskwait
    merge(a, l, m, r, tmp);
}

int main() {
    const int N = 1 << 20; // ~1M elements
    std::vector<int> a(N), tmp(N);

    // Deterministic fill (LCG-ish) so every run has the same input pattern
    for (int i = 0; i < N; ++i) {
        a[i] = static_cast<int>((1103515245u * i + 12345u) & 0x7fffffff);
    }

    const int cutoff = 1024; // tune per machine
    double t0 = now_s();

    #pragma omp parallel
    #pragma omp single
    {
        mergesort(a.data(), 0, N, tmp.data(), cutoff);
    }

    double ms = ms_since(t0);
    bool ok = std::is_sorted(a.begin(), a.end());

    std::cout << "sorted=" << (ok ? 1 : 0)
              << " time="  << std::fixed << std::setprecision(1) << ms << " ms"
              << " (N="    << N << ", cutoff=" << cutoff << ")\n";

    return ok ? 0 : 1;
}

