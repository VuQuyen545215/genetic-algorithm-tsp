#ifndef ICITY_REPOSITORY_H
#define ICITY_REPOSITORY_H

#include "src/domain/city.h"
#include <vector>

class ICityRepository {
public:
    virtual ~ICityRepository() = default;
    virtual std::vector<City> getAllCities() const = 0;
};

#endif