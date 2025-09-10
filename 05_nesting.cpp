// 05_nesting.c — nested teams: often serialized unless enabled
#include <stdio.h>
#include <omp.h>

int main(void) {
    printf("== default: inner parallel often serialized (team size 1)\n");
    omp_set_max_active_levels(1);

    #pragma omp parallel num_threads(3)
    {
        int outer = omp_get_thread_num();
        int inner_team = -1;
        #pragma omp parallel
        {
            #pragma omp single
            inner_team = omp_get_num_threads();
        }
        #pragma omp critical
        printf("outer %d -> inner team size %d\n", outer, inner_team);
    }

    printf("\n== enable nesting (OMP_MAX_ACTIVE_LEVELS=2)\n");
    omp_set_max_active_levels(2);
    #pragma omp parallel num_threads(3)
    {
        int outer = omp_get_thread_num();
        #pragma omp parallel num_threads(2)
        {
            #pragma omp single
            printf("outer %d -> inner team size %d\n", outer, omp_get_num_threads());
        }
    }
    return 0;
}

