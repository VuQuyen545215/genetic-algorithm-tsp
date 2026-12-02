#ifndef MUTATE_H
#define MUTATE_H

#include "src/domain/city.h"

#include <vector>

class mutate{
    public:
       static std::vector<City> mutation(const std::vector<City>& child);
};

#endif