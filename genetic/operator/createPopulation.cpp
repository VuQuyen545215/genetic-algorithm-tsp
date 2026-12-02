#include "createPopulation.h"

#include <random>
#include <utility>
#include <omp.h>
#include <cmath>
#include <algorithm>

namespace{
    struct Candidate{ 
        int unvisitedIdx;
        int dist;
    };  

    void fitnessCalculateNearestNeighbor(std::vector<double>& fitness){
        double sum = 0;
        int n = fitness.size();

        for(int i = 0; i < n; i++)
            fitness[i] = 1 / (pow(fitness[i], 3) + 1);

        for(int i = 0; i < n; i++)
            sum += fitness[i];

        for(int i = 0; i < n; i++)
            fitness[i] = fitness[i] / sum;
    }
}

void createPopulation::setPopulationSize(int size){
    this->populationSize = size;
}

std::vector<City> createPopulation::createIndividual(const std::vector<City>& cityList){
    std::vector<City> tour;
    int N = static_cast<int>(cityList.size());
    
    if(N == 0)
        return tour;

    static thread_local std::mt19937 rng(std::random_device{}() + omp_get_thread_num() * 10007);
    std::vector<City> unvisited = cityList;
    int k = std::max(1, static_cast<int>(0.3 * N));
    std::vector<Candidate> distance;
    std::vector<double> fitness;
    int startIdx = rng() % N;
    City currCity = unvisited[startIdx];

    tour.reserve(N);
    tour.push_back(currCity);

    distance.reserve(N);
    fitness.reserve(k);

    unvisited[startIdx] = unvisited.back();
    unvisited.pop_back();

    while (!unvisited.empty()){
        distance.clear();
        fitness.clear();

        //Tính distance từ currCity đến các City còn lại
        for(int i = 0; i < unvisited.size(); i++){
            int dis = tspproblem::distanceFunc(currCity, unvisited[i]);
            distance.push_back({i, dis});
        }

        // Lưu lại những thằng tốt nhất vào fitness
        if (unvisited.size() < k){
            std::sort(distance.begin(), distance.end(), [](const Candidate& A, const Candidate& B){
                return A.dist < B.dist;
            });

            for(int i = 0; i < unvisited.size(); i++)
                fitness.push_back(distance[i].dist);
        }

        else{ 
            std::partial_sort(distance.begin(), distance.begin() + k, distance.end(), [](const Candidate& A, const Candidate& B){
                return A.dist < B.dist;
            });

            for(int i = 0; i < k; i++)
                fitness.push_back(distance[i].dist);
        }

        fitnessCalculateNearestNeighbor(fitness);

        //Chọn ngẫu nhiên thành phố tiếp theo dựa trên fitness
        double r = static_cast<double>(rng()) / static_cast<double>(rng.max());
        int chosen = distance[0].unvisitedIdx;

        for(int i = 0; i < fitness.size(); i++){
            r -= fitness[i];
            
            if(r <= 0){
                chosen = distance[i].unvisitedIdx;
                break;
            }
        }

        currCity = unvisited[chosen];
        tour.push_back(currCity);
        unvisited[chosen] = unvisited.back();
        unvisited.pop_back();
    }

    return tour;
}

//Cài đặt theo k nearest neighbor: Với mỗi thành phố trên tour, random chọn một thành phố gần nhất.
std::vector<std::vector<City>> createPopulation::generatePopulation(const std::vector<City>& cityList){
    std::vector<std::vector<City>> population(populationSize);

    #pragma omp parallel for schedule(static)
    for(int i = 0; i < populationSize; i++){
        population[i] = createIndividual(cityList);
    }

    return population;
}
