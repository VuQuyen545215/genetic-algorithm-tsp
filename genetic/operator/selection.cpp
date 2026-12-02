#include "selection.h"

#include <random>
#include <omp.h>

std::pair<int, int> selection::selectParents(const std::vector<double>& fitness){
    if(fitness.empty()) return {-1, -1};

    static thread_local std::mt19937 rng(std::random_device{}() + omp_get_thread_num() * 10007);
    int idxA = fitness.size() - 1;
    int idxB = fitness.size() - 1;

    double r = static_cast<double>(rng()) / static_cast<double>(rng.max());
    for (int i = 0; i < fitness.size(); i++) {
        r -= fitness[i];
        if (r <= 0.0) {
            idxA = i;
            break;
        }
    }

    r = static_cast<double>(rng()) / static_cast<double>(rng.max());
    for (int i = 0; i < fitness.size(); i++) {
        r -= fitness[i];
        if (r <= 0.0) {
            idxB = i;
            break;
        }
    }

    return {idxA, idxB};
}