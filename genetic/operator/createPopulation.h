#ifndef CREATEPOPULATION_H
#define CREATEPOPULATION_H

#include "src/domain/city.h"
#include "src/domain/TSPProblem.h"

#include <vector>

class createPopulation{
    private:
        int populationSize = 100;

    public:
        createPopulation() = default;

        void setPopulationSize(int size);
        std::vector<City> createIndividual(const std::vector<City>& listCity);
        std::vector<std::vector<City>> generatePopulation(const std::vector<City>& cityList);
};

#endif