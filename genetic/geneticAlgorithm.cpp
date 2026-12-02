#include "geneticAlgorithm.h"
#include "operator/createPopulation.h"
#include "operator/crossover.h"
#include "operator/mutate.h"
#include "operator/selection.h"
#include "src/domain/TSPProblem.h"

#include <omp.h>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <random>
#include <fstream>

namespace{
    struct Candidate{
        std::vector<City> individual;
        double fit;
    };

    void fitnessCalculate(std::vector<double>& fitness){
        double sum = 0;
        int n = fitness.size();

        for(int i = 0; i < n; i++)
            fitness[i] = 1 / (pow(fitness[i], 2) + 1);

        for(int i = 0; i < n; i++)
            sum += fitness[i];

        for(int i = 0; i < n; i++)
            fitness[i] = fitness[i] / sum;
    }
}

void genetic::setParams(int size, double rate, int generation){
    this->populationSize = size;
    this->mutationRate = rate;
    this->generationLength = generation;
}

int genetic::getBestGen(){
    return bestGen;
}

std::vector<City> genetic::geneticExcute(const std::vector<City>& cityList){
    std::vector<City> globalBest = cityList;
    std::vector<std::vector<City>> currPopulation(populationSize);
    std::vector<std::vector<City>> nextPopulation(populationSize);
    std::vector<double> fitness(populationSize);
    std::vector<Candidate> individualAndFitness(populationSize);
    int count = 0;

    // Tạo quần thể ban đầu
    createPopulation create;
    create.setPopulationSize(populationSize);
    currPopulation = create.generatePopulation(cityList);

    //Thực hiện genetic
    for(int i = 0; i < generationLength; i++){
        // Tính fitness cho selection
        #pragma omp parallel for schedule(static)
        for(int j = 0; j < populationSize; j++)
            fitness[j] = tspproblem::distanceTotal(currPopulation[j]);

        fitnessCalculate(fitness);

        // Gán cho mảng individualAndFitness để sắp xếp
        for(int j = 0; j < populationSize; j++){
            individualAndFitness[j].fit = fitness[j];
            individualAndFitness[j].individual = std::move(currPopulation[j]);
        }

        std::sort(individualAndFitness.begin(), individualAndFitness.end(), [](const Candidate& A, const Candidate& B){
            return A.fit > B.fit;
        });

        for(int j = 0; j < populationSize; j++){
            currPopulation[j] = std::move(individualAndFitness[j].individual);
            fitness[j] = individualAndFitness[j].fit;
        }

        // Lưu lại thằng tốt nhất
        if (tspproblem::distanceTotal(globalBest) > tspproblem::distanceTotal(currPopulation[0])){
            globalBest = currPopulation[0];
            bestGen = i;
            count = 0;
        }
        else
            count++;

        // Dừng lại sớm nếu trùng lặp
        if(count > 9){
            return globalBest;
        }

        // In ra thằng tốt nhất hiện tại và thằng tốt nhất toàn cục
        std::cout<<std::endl<<"The he thu: "<<i<<std::endl;

        std::cout<<"Ca the tot nhat quan the: "<<tspproblem::distanceTotal(currPopulation[0])<<std::endl;

        std::cout<<"Ca the tot nhat toan cuc: "<<tspproblem::distanceTotal(globalBest)<<std::endl;

        // Đoạn này đang thử việc lưu lại thằng tốt nhất
        nextPopulation[0] = globalBest;

        // Chọn bố mẹ -> Lai ghép -> Cho vào quần thể mới
        #pragma omp parallel for schedule(dynamic)
        for(int j = 1; j < populationSize; j++){
            static thread_local std::mt19937 rng(std::random_device{}() + + omp_get_thread_num() * 10007);

            std::pair<int, int> Parents;
            std::vector<std::vector<City>> childs;
            double r = static_cast<double>(rng()) / static_cast<double>(rng.max());

            // Chọn bố mẹ
            Parents = selection::selectParents(fitness);

            // Lai ghép
            childs = crossover::deepCrossover(currPopulation[Parents.first], currPopulation[Parents.second]);

            // Đột biến
            if(mutationRate > r)
                childs[0] = mutate::mutation(childs[0]);

            // Cho vào quần thể mới
            nextPopulation[j] = std::move(childs[0]);
        }

        std::swap(currPopulation, nextPopulation);
    }

    bestGen = generationLength;
    return globalBest;
}

