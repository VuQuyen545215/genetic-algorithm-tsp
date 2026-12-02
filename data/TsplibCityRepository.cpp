#include "TsplibCityRepository.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

City TsplibCityRepository::parseCity(const std::string& line) {
    City city{};
    std::stringstream ss(line);
    
    ss >> city.name >> city.x >> city.y;
    return city;
}

std::vector<City> TsplibCityRepository::getAllCities() const {
    std::ifstream myFile(filePath);

    if (!myFile.is_open()) {
        throw std::runtime_error("Khong the mo file: " + filePath);
    }

    std::string line;
    std::vector<City> tour;

    while (std::getline(myFile, line)) {
        if (line.find("NODE_COORD_SECTION") != std::string::npos) {
            break;
        }
    }

    while (std::getline(myFile, line)) {
        if (line.find("EOF") != std::string::npos) {
            break;
        }

        std::stringstream ss(line);
        City city{};

        if (ss >> city.name >> city.x >> city.y) {
            tour.push_back(city);
        }
    }

    return tour;
}