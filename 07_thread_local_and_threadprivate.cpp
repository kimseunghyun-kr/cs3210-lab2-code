// 07_thread_local_and_threadprivate.cpp — threadprivate + copyin + persistence (C++)
#include <iostream>
#include <omp.h>

// File-scope/static vars can be threadprivate in C++ as well.
static int tp_counter = -1;
#pragma omp threadprivate(tp_counter)

int main() {
    // Flush each insertion so outputs from different threads are visible immediately.
    std::ios::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);

    std::cout << "== threadprivate: per-thread persistent storage across regions\n";

    // Initialize the PRIMARY thread's copy before entering the first parallel region.
    tp_counter = 100;

    // Region 1: copy initial value from primary to every thread, then modify per-thread.
    #pragma omp parallel copyin(tp_counter)
    {
        tp_counter += omp_get_thread_num(); // each thread has its own persistent copy
        #pragma omp critical
        std::cout << "Region 1: tid=" << omp_get_thread_num()
                  << " tp_counter=" << tp_counter << "\n";
    }

    // Region 2: no copyin — each thread sees its OWN persisted value from Region 1.
    #pragma omp parallel
    {
        tp_counter += 10; // persists within the same thread across regions
        #pragma omp critical
        std::cout << "Region 2: tid=" << omp_get_thread_num()
                  << " tp_counter=" << tp_counter << "\n";
    }

    return 0;
}

