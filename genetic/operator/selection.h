#ifndef SELECTION_H
#define SELECTION_H

#include "src/domain/city.h"

#include <utility>
#include <vector>

class selection{
    public:
        //Chọn ra hai cha mẹ
        selection() = default;
        static std::pair<int, int> selectParents(const std::vector<double>& fitness);
};

#endif