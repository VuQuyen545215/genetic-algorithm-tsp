#ifndef GENETICALGORITHM_H
#define GENETICALGORYTHM_H

#include "src/domain/city.h"
#include <vector>

class genetic{
    private:
        int populationSize = 100;
        double mutationRate = 0.05;
        int generationLength = 200;
        std::vector<City> bestTour;
        int bestLength;
        int bestGen = 0;

    public:
        genetic() = default;
        void setParams(int size, double rate, int generation);
        std::vector<City> geneticExcute(const std::vector<City>& cityList);
        int getBestGen();     
};

#endif