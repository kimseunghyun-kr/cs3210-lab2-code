// 11_race_bad.cpp — classic read-modify-write race (C++)
#include <iostream>
#include <omp.h>

static inline void tiny_work() {
    for (volatile int k = 0; k < 100; ++k) {}
}

int main() {
    const long long N = 500'000;
    long long counter = 0;

    #pragma omp parallel for
    for (long long i = 0; i < N; ++i) {
        long long tmp = counter; // racy read
        tiny_work();
        counter = tmp + 1;       // racy write
    }

    std::cout << "counter=" << counter
              << " expected=" << N
              << " (race -> wrong)\n";
    return 0;
}

