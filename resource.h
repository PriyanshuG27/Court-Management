#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>

struct Judge {
    std::string name;
    std::string category; // Civil, Criminal, Family
    int casesHandled = 0;
};

struct Advocate {
    std::string name;
    std::string category; // Civil, Criminal, Family
    int wins = 0;
    int losses = 0;
};

#endif // RESOURCE_H