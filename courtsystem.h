#ifndef COURTSYSTEM_H
#define COURTSYSTEM_H

#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <queue>
#include "case.h"
#include "resource.h"
#include "person.h"

// New Struct for detailed reporting
struct FinancialReport {
    double totalRevenue;
    double totalFees;
    double totalFines;
    double totalBail;
    double potentialFines; // Fines from pending cases
};

class CourtSystem {
public:
    CourtSystem();

    std::string login(const std::string& user, const std::string& pass);
    std::string currentUserRole;

    void registerJudge(const Judge& j);
    void registerAdvocate(const Advocate& a);
    void addNewCase(const Case& c);
    void closeCase(const std::string& id, const std::string& verdict, bool petitionerWon, double fine);
    void adjournCase(const std::string& id, const std::string& newDate, const std::string& reason);

    std::string autoAssignJudge(const std::string& category);
    double calculateBail(const std::string& crimeType, int priority, int evidenceCount);

    void addEvidence(const std::string& caseID, const std::string& item);
    std::vector<std::string> getEvidence(const std::string& caseID);
    void addWitness(const std::string& caseID, const std::string& name, const std::string& type);
    std::vector<std::string> getWitnesses(const std::string& caseID);
    void addHearingRecord(const std::string& caseID, const std::string& date, const std::string& summary);
    std::vector<std::string> getCaseHistory(const std::string& caseID);

    Case assignNextRegularCase();
    Case assignNextUrgentCase();
    Case viewNextRegularCase() const;
    Case viewNextUrgentCase() const;
    bool isRegularQueueEmpty() const;
    bool isUrgentHeapEmpty() const;

    std::string generateCaseID();
    bool checkConflict(const std::string& judgeName, const std::string& date);
    std::vector<Case> getCasesByDate(const std::string& date);
    
    // --- REPLACED SIMPLE TOTALS WITH DETAILED REPORT ---
    FinancialReport getFinancialReport(); 
    std::map<int, int> getCaseCountsForMonth(int month, int year);

    std::vector<Judge> getJudgesByCategory(const std::string& category);
    std::vector<Advocate> getAdvocatesByCategory(const std::string& category);
    std::vector<Advocate> getAllAdvocates() const;
    Person getPersonHistory(const std::string& id);
    std::vector<Case> getAllCases() const;
    Case* findCase(const std::string& id);

private:
    void loadData(); void saveData();
    void addCaseToQueues(const Case& c); void rebalanceQueues();

    std::unordered_map<std::string, Case> m_cases;
    std::vector<Judge> m_judges;
    std::vector<Advocate> m_advocates;
    std::unordered_map<std::string, Person> m_people;
    
    std::map<std::string, std::vector<std::string>> m_evidence;
    std::map<std::string, std::vector<std::string>> m_witnesses;
    std::map<std::string, std::vector<std::string>> m_history;

    std::queue<Case> m_regularQueue;
    std::priority_queue<Case> m_urgentHeap;

    const std::string f_cases = "cases.csv";
    const std::string f_judges = "judges.csv";
    const std::string f_advocates = "advocates.csv";
    const std::string f_people = "people.csv";
    const std::string f_evidence = "evidence.csv";
    const std::string f_witnesses = "witnesses.csv";
    const std::string f_history = "history.csv";
};

#endif // COURTSYSTEM_H