#ifndef CASE_H
#define CASE_H

#include <string>

struct Case {
    std::string caseID;
    std::string petitionerName;
    std::string petitionerID;
    std::string respondentName;
    std::string respondentID;
    std::string category; 
    int priority;
    std::string hearingDate;
    std::string judge;
    std::string lawyer;
    std::string status;
    std::string verdict;

    // Financials
    double courtFee;
    double fineAmount;
    double bailAmount; // <--- NEW FIELD

    Case() : priority(4), status("Pending"), courtFee(0), fineAmount(0), bailAmount(0) {}
    
    bool operator<(const Case& other) const { return priority > other.priority; }
};

#endif // CASE_H