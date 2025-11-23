#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <vector>

struct Person {
    std::string id;   // NEW: The Key
    std::string name;
    std::vector<std::string> caseHistory; 
    int criminalRecordCount = 0; 
};

#endif // PERSON_H