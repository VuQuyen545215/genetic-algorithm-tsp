#include "TSPProblem.h"
#include <cmath>

int tspproblem::distanceFunc(const City& CityA, const City& CityB) {
    double dx = static_cast<double>(CityA.x) - static_cast<double>(CityB.x);
    double dy = static_cast<double>(CityA.y) - static_cast<double>(CityB.y);
    return static_cast<int>(std::round(std::sqrt(dx * dx + dy * dy)));
}

int tspproblem::distanceTotal(const std::vector<City>& Tour) {
    if (Tour.size() < 2) {
        return 0;
    }

    int dis = 0;
    int n = static_cast<int>(Tour.size());
    for (int i = 0; i < n - 1; i++) {
        dis += distanceFunc(Tour[i], Tour[i + 1]);
    }
    dis += distanceFunc(Tour.back(), Tour[0]);

    return dis;
}