// 09_tasks_visualize.cpp — visualize which thread ran which task (ASCII) [C++]
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <omp.h>

struct event_t { int tid, id; double t0, t1; };

static inline void burn(int spins) { for (volatile int k = 0; k < spins; ++k) {} }

int main() {
    // Flush each insertion so timeline renders as tasks complete.
    std::ios::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);

    const int NTASKS = 24;
    double t0 = omp_get_wtime();

    std::vector<event_t> ev;
    ev.reserve(NTASKS);

    #pragma omp parallel
    #pragma omp single
    {
        for (int i = 0; i < NTASKS; ++i) {
            #pragma omp task firstprivate(i, t0)
            {
                const double s = omp_get_wtime();
                burn(40'000 + (i % 6) * 30'000); // variable task cost
                const double e = omp_get_wtime();
                #pragma omp critical
                ev.push_back(event_t{ omp_get_thread_num(), i, s, e });
            }
        }
        #pragma omp taskwait
    }

    if (ev.empty()) {
        std::cout << "No events recorded.\n";
        return 0;
    }

    // Sort by start time, then end time, then id (deterministic)
    std::sort(ev.begin(), ev.end(), [](const event_t& a, const event_t& b){
        if (a.t0 != b.t0) return a.t0 < b.t0;
        if (a.t1 != b.t1) return a.t1 < b.t1;
        return a.id < b.id;
    });

    // Compute timeline range and max thread id
    int max_tid = 0;
    double tmin = ev.front().t0, tmax = ev.front().t1;
    for (const auto& e : ev) {
        if (e.t0 < tmin) tmin = e.t0;
        if (e.t1 > tmax) tmax = e.t1;
        if (e.tid > max_tid) max_tid = e.tid;
    }

    const int W = 70; // columns in the ASCII timeline

    for (int tid = 0; tid <= max_tid; ++tid) {
        std::cout << 'T' << std::setw(2) << std::setfill('0') << tid
                  << std::setfill(' ') << " |";
        for (int col = 0; col < W; ++col) {
            const double g0 = tmin + (tmax - tmin) *  col    / W;
            const double g1 = tmin + (tmax - tmin) * (col+1) / W;
            bool mark = false;
            for (const auto& e : ev) {
                if (e.tid != tid) continue;
                if (!(e.t1 <= g0 || e.t0 >= g1)) { mark = true; break; }
            }
            std::cout.put(mark ? '#' : ' ');
        }
        std::cout << "|\n";
    }

    std::cout << "\nLegend: '#' indicates time slices where this thread executed some task.\n"
              << "Tasks are assigned dynamically; rerun to see different mappings.\n";
    return 0;
}

