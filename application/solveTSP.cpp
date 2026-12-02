#include "solveTSP.h"

#include "src/genetic/geneticAlgorithm.h"

std::vector<City> solveTSP::tspExecute(int popSize, double mutRate, int genLen){
    std::vector<City> cityList = cityRepo.getAllCities();

    genetic ga;

    ga.setParams(popSize, mutRate, genLen);

    std::vector<City> bestTour = ga.geneticExcute(cityList);

    BestGen = ga.getBestGen();

    return bestTour;
}

int solveTSP::bestGeneration(){
    return BestGen;
}