// 04_master_masked_single.c — master/masked/single (+ nowait)
#include <stdio.h>
#include <omp.h>

int main(void) {
    printf("== master (deprecated name) / primary thread only, no barrier\n");
    #pragma omp parallel
    {
        #pragma omp master
        printf("master: tid=%d\n", omp_get_thread_num());
        printf("after master: tid=%d\n", omp_get_thread_num());
    }

    printf("\n== masked (OpenMP 5+): primary thread by default\n");
    #pragma omp parallel
    {
        #pragma omp masked
        printf("masked default primary: tid=%d\n", omp_get_thread_num());
        #if defined(_OPENMP) && _OPENMP >= 202011
        #pragma omp masked filter(1)
        printf("masked filter(1): tid=%d\n", omp_get_thread_num());
        #endif
    }

    printf("\n== single: one thread executes; implicit barrier unless nowait\n");
    #pragma omp parallel
    {
        #pragma omp single
        printf("single (with barrier) by tid=%d\n", omp_get_thread_num());
        printf("after single barrier tid=%d\n", omp_get_thread_num());
    }

    printf("\n== single nowait: remove barrier\n");
    #pragma omp parallel
    {
        #pragma omp single nowait
        printf("single nowait by tid=%d\n", omp_get_thread_num());
        printf("after single nowait tid=%d\n", omp_get_thread_num());
    }
    return 0;
}

