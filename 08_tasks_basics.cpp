// 08_tasks_basics.cpp — creating tasks, taskwait, simple DAG (C++)
#include <iostream>
#include <iomanip>
#include <omp.h>

#if __has_include("timer.hpp")
  #include "timer.hpp"
#else
  #include "timer.h"
#endif

static inline void work(int spins) { for (volatile int k = 0; k < spins; ++k) {} }

int main() {
    std::ios::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);

    std::cout << "== tasks: create N tasks from a single region\n";
    const int N = 12;
    double t0 = now_s();

    #pragma omp parallel
    #pragma omp single
    {
        for (int i = 0; i < N; ++i) {
            #pragma omp task firstprivate(i)
            {
                work(50'000 + 20'000 * i); // variable task cost
                #pragma omp critical
                std::cout << "task " << std::setw(2) << i
                          << " done by tid " << omp_get_thread_num() << "\n";
            }
        }
        #pragma omp taskwait
        std::cout << "-- all tasks done\n";
    }

    std::cout << "elapsed: " << std::fixed << std::setprecision(1)
              << ms_since(t0) << " ms\n";
    return 0;
}

