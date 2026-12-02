#include "city.h"
#include <cmath>
#include <vector>

#ifndef TSPPROBLEM_H
#define TSPPROBLEM_H

class tspproblem{
    public:
        tspproblem() = default;

        static int distanceFunc(const City& CityA, const City& CityB);
        static int distanceTotal(const std::vector<City>& Tour);
};

#endif