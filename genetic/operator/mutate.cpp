#include "mutate.h"

#include <algorithm>
#include <array>
#include <omp.h>
#include <random>

std::vector<City> mutate::mutation(const std::vector<City>& child) {
    int N = static_cast<int>(child.size());

    static thread_local std::mt19937 rng(std::random_device{}() + omp_get_thread_num() * 10007);
    std::uniform_int_distribution<int> dist(1, N - 1);

    // Chọn 3 điểm cắt phân biệt
    int p1 = dist(rng);
    int p2 = dist(rng);

    while (p2 == p1)
        p2 = dist(rng);

    int p3 = dist(rng);

    while (p3 == p1 || p3 == p2)
        p3 = dist(rng);

    std::array<int, 3> cuts = {p1, p2, p3};
    std::sort(cuts.begin(), cuts.end());
    p1 = cuts[0];
    p2 = cuts[1];
    p3 = cuts[2];

    // Ghép lại theo thứ tự A -> D -> C -> B
    std::vector<City> mutated;

    mutated.reserve(N);
    mutated.insert(mutated.end(), child.begin(), child.begin() + p1);      // A
    mutated.insert(mutated.end(), child.begin() + p3, child.end());        // D
    mutated.insert(mutated.end(), child.begin() + p2, child.begin() + p3); // C
    mutated.insert(mutated.end(), child.begin() + p1, child.begin() + p2); // B

    return mutated;
}