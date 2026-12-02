#ifndef CITY_H
#define CITY_H

struct City{
    int name;
    double x;
    double y;

    bool operator==(const City& other) const {
        return (name == other.name && x == other.x && y == other.y);
    }
};

#endif
