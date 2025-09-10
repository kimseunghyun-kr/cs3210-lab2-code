// 00_parallel_basics.cpp — #pragma omp parallel, critical block, and ordered loop (C++)
#include <iostream>
#include <omp.h>

int main() {
    // Make std::cout flush after each insertion so interleaving is visible without sleeps.
    std::ios::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);

    // 1) Plain parallel region: no ordering guarantees → fragments may interleave.
    std::cout << "== omp parallel: order is not guaranteed\n";
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int nt  = omp_get_num_threads();
        // Many small fragments to make interleaving obvious.
        std::cout << "BEGIN[" << tid << "/" << nt << "] "
                  << "A " << "B " << "C " << "D " << "E "
                  << "| END[" << tid << "]\n";
    }

    // 2) Same prints but wrapped in ONE critical block → serialized (order still arbitrary).
    std::cout << "-- Serialize prints with a single critical block\n";
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int nt  = omp_get_num_threads();
        #pragma omp critical
        {
            // Everything inside braces is mutually exclusive.
            std::cout << "BEGIN[" << tid << "/" << nt << "] "
                      << "A " << "B " << "C " << "D " << "E "
                      << "| END[" << tid << "]\n";
        }
    }

    // 3) Worksharing loop with ordered: guarantees iteration print order (0..N-1).
    std::cout << "== parallel for + ordered (guaranteed iteration order)\n";
    #pragma omp parallel for ordered schedule(static)
    for (int i = 0; i < 16; ++i) {
        #pragma omp ordered
        std::cout << i << ' ';
    }
    std::cout << '\n';

    return 0;
}

