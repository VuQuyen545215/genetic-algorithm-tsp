#ifndef TSPLIB_CITY_REPOSITORY_H
#define TSPLIB_CITY_REPOSITORY_H

#include "src/application/ICityRepository.h"
#include <string>

class TsplibCityRepository : public ICityRepository {
private:
    std::string filePath;
    static City parseCity(const std::string& line);

public:
    explicit TsplibCityRepository(const std::string& path) : filePath(path) {}
    std::vector<City> getAllCities() const override;
};

#endif