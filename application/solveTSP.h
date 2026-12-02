#ifndef SOLVETSP_H
#define SOLVETSP_H

#include "src/domain/city.h"
#include "ICityRepository.h"

#include <vector>

class solveTSP {
    private:
        const ICityRepository& cityRepo;
        int BestGen = 0;

    public:
        explicit solveTSP(const ICityRepository& repo) : cityRepo(repo) {};
        std::vector<City> tspExecute(int popSize, double mutRate, int genLen);
        int bestGeneration();
};

#endif