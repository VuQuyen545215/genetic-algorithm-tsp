#include "src/data/TsplibCityRepository.h"
#include "src/application/solveTSP.h"
#include "src/domain/TSPProblem.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>

#define GENERATIONLEN 200
#define MUTATIONRATE 0.05

void clearScreen() {
    #ifdef _WIN32
        system("cls");  
    #else
        system("clear"); 
    #endif
}

void run(std::string FileName, int popLen){
    std::ofstream MyFile("output.txt", std::ios::app);
    MyFile << "=== " << FileName << " ===\n";

    std::vector<int> totalDistance;
    std::vector<int> totalGen;
    int sumDis = 0;
    int sumGen = 0;
    TsplibCityRepository repo(FileName);

    for(int i = 1; i <= 10; i++){
        clearScreen();
        std::cout<<"Lan chay thu " << i <<" cua " << FileName;

        solveTSP app(repo);

        std::vector<City> bestTour = app.tspExecute(popLen, MUTATIONRATE, GENERATIONLEN);
        int length = tspproblem::distanceTotal(bestTour);

        MyFile << "Do dai ngan nhat tim duoc lan "<< i <<": " << length << "\n";
        MyFile << "So the he: " << app.bestGeneration() << "\n";

        totalGen.push_back(app.bestGeneration());
        totalDistance.push_back(length);
    }

    for(int i = 0; i < totalDistance.size(); i++){
        sumDis += totalDistance[i];
        sumGen += totalGen[i];
    }
    
    MyFile << "Trung binh do dai: "<< (double)sumDis / totalDistance.size() << std::endl;
    MyFile << "Trung binh the he: " << (double)sumGen / totalGen.size() << std::endl;

    MyFile << "=== " << FileName << " ===\n\n";

    MyFile.close();
}

int main() {
    std::ofstream("output.txt", std::ios::trunc).close();
    
    //5 bộ dưới 100
    // run("TSPLIB/eil51.tsp", 25);

    // run("TSPLIB/berlin52.tsp", 26);

    // run("TSPLIB/eil76.tsp", 38);
    
    // run("TSPLIB/eil101.tsp", 50);

    // run("TSPLIB/kroA100.tsp", 50);

    // // // 5 bộ dưới 200
    //run("TSPLIB/bier127.tsp", 63);

    // run("TSPLIB/ch130.tsp", 65);

    // run("TSPLIB/ch150.tsp", 75);

    //run("TSPLIB/d198.tsp", 100);

    // run("TSPLIB/kroA150.tsp", 75);

    // // // 5 bộ dưới 300
    // run("TSPLIB/kroA200.tsp", 100);

    // run("TSPLIB/kroB200.tsp", 100);

    // run("TSPLIB/pr226.tsp", 113);

    // run("TSPLIB/pr264.tsp", 132);

    // run("TSPLIB/pr299.tsp", 150);

    // // 1 bộ dưới 400
    // run("TSPLIB/lin318.tsp", 156);

    // // 5 bộ dưới 500
    // run("TSPLIB/d493.tsp", 250);

    // run("TSPLIB/d657.tsp", 328);

    // run("TSPLIB/fl417.tsp", 208);

    // run("TSPLIB/pcb442.tsp", 221);

    // run("TSPLIB/p654.tsp", 327);

    //4 bộ trên 1000
    run("TSPLIB/pcb1173.tsp", 580);

    run("TSPLIB/fl1400.tsp", 700);

    run("TSPLIB/fl1577.tsp", 780);

    run("TSPLIB/dsj1000.tsp", 700);

    return 0;
}