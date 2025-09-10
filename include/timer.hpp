// include/timer.h
#ifndef OMP_DEMOS_TIMER_H
#define OMP_DEMOS_TIMER_H
#include <omp.h>
static inline double now_s(void) { return omp_get_wtime(); }
static inline double ms_since(double t0) { return (now_s() - t0) * 1000.0; }
#endif

