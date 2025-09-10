// 03_scoping.c — shared/private/firstprivate/lastprivate/default(none)/copyprivate
#include <stdio.h>
#include <omp.h>

int main(void) {
    printf("== private & firstprivate & shared\n");
    int shared_sum = 0;
    int x = 42, y = 7;

    #pragma omp parallel private(x) firstprivate(y) shared(shared_sum)
    {
        x = omp_get_thread_num();
        y += 100;
        #pragma omp atomic
        shared_sum += y;
    }
    printf("shared_sum=%d y(outside)=%d x is  %d \n", shared_sum, y, x);

    printf("\n== lastprivate\n");
    int last = -1;
    #pragma omp parallel for lastprivate(last)
    for (int i=0;i<8;i++) last = i;
    printf("last=%d (final loop iteration)\n", last);

    printf("\n== default(none) forces explicit scoping\n");
    #pragma omp parallel default(none) shared(stdout)
    {
        #pragma omp critical
        fprintf(stdout, "tid=%d ok\n", omp_get_thread_num());
    }

    printf("\n== copyprivate (broadcast from single)\n");

// 1) Correct use: broadcast a private variable
#pragma omp parallel
{
    int local = -1;  // private by default (block scope)
    #pragma omp single copyprivate(local)
    {
        local = 1234;
    }
    #pragma omp critical
    printf("thread %d sees local=%d (with copyprivate)\n", omp_get_thread_num(), local);
}

// 2) Contrast: without copyprivate, others keep their own private values
#pragma omp parallel
{
    int local = -1;  // private by default
    #pragma omp single
    {
        local = 5678; // only this thread gets 5678
    }
    #pragma omp critical
    printf("thread %d sees local=%d (NO copyprivate)\n", omp_get_thread_num(), local);
}
 
    return 0;
}

