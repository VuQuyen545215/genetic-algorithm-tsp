#ifndef CROSSOVER_H
#define CROSSOVER_H

#include "src/domain/city.h"
#include "src/domain/TSPProblem.h"

class crossover{
    public:

        crossover() = default;
        
        static std::vector<std::vector<City>> deepCrossover(
            const std::vector<City>& ParentA, 
            const std::vector<City>& ParentB
        );

        static std::vector<std::vector<City>> breadthCrossover(
            const std::vector<City>& ParentA, 
            const std::vector<City>& ParentB
        );

        static std::vector<City> EAX(
            const std::vector<City>& ParentA,
            const std::vector<City>& ParentB
        );

};

#endif