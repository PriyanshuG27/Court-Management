#include "courtsystem.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <climits>

CourtSystem::CourtSystem() { loadData(); rebalanceQueues(); }

std::string CourtSystem::login(const std::string& user, const std::string& pass) {
    if (user == "admin" && pass == "admin123") return "ADMIN";
    if (user == "judge" && pass == "judge123") return "JUDGE";
    return "";
}

void CourtSystem::adjournCase(const std::string& id, const std::string& newDate, const std::string& reason) {
    if (m_cases.find(id) == m_cases.end()) throw std::runtime_error("Case Not Found");
    m_cases[id].hearingDate = newDate;
    m_cases[id].status = "Adjourned";
    addHearingRecord(id, "TODAY", "Adjourned to " + newDate + ". Reason: " + reason);
    saveData();
}

// --- FIXED BAIL LOGIC ---
double CourtSystem::calculateBail(const std::string& crimeType, int priority, int evidenceCount) {
    double baseBail = 10000.0;
    
    // 1. Severity
    if (crimeType == "Murder" || crimeType == "Terrorism" || crimeType == "Rape") return -1; // Denied
    if (crimeType == "Theft") baseBail = 20000.0;
    else if (crimeType == "Fraud") baseBail = 50000.0;
    else if (crimeType == "Assault") baseBail = 30000.0;
    else if (crimeType == "Drugs") baseBail = 40000.0;
    
    // 2. Flight Risk (Priority)
    if (priority == 1) baseBail *= 2.0; // Emergency/High Profile
    
    // 3. Evidence Weight (More evidence = Higher Bail)
    baseBail += (evidenceCount * 5000.0); 
    
    return baseBail;
}

std::string CourtSystem::autoAssignJudge(const std::string& category) {
    std::string bestJudge = "";
    int minLoad = INT_MAX;
    bool found = false;
    for (const auto& j : m_judges) {
        if (j.category == category && j.casesHandled < minLoad) {
            minLoad = j.casesHandled; bestJudge = j.name; found = true;
        }
    }
    if (!found) return "Unassigned";
    return bestJudge;
}

// Modules
void CourtSystem::addEvidence(const std::string& id, const std::string& item) { m_evidence[id].push_back(item); saveData(); }
std::vector<std::string> CourtSystem::getEvidence(const std::string& id) { return m_evidence[id]; }
void CourtSystem::addWitness(const std::string& id, const std::string& n, const std::string& t) { m_witnesses[id].push_back(n+" ("+t+")"); saveData(); }
std::vector<std::string> CourtSystem::getWitnesses(const std::string& id) { return m_witnesses[id]; }
void CourtSystem::addHearingRecord(const std::string& id, const std::string& d, const std::string& s) { m_history[id].push_back("["+d+"] "+s); saveData(); }
std::vector<std::string> CourtSystem::getCaseHistory(const std::string& id) { return m_history[id]; }

// Queues
void CourtSystem::addCaseToQueues(const Case& c) {
    if (c.status == "Pending" || c.status == "Adjourned") {
        if (c.priority == 4) m_regularQueue.push(c); else m_urgentHeap.push(c);
    }
}
void CourtSystem::rebalanceQueues() {
    while(!m_regularQueue.empty()) m_regularQueue.pop();
    while(!m_urgentHeap.empty()) m_urgentHeap.pop();
    for(const auto& p : m_cases) addCaseToQueues(p.second);
}
Case CourtSystem::assignNextRegularCase() {
    if(m_regularQueue.empty()) throw std::runtime_error("Queue Empty");
    Case c = m_regularQueue.front(); m_regularQueue.pop(); m_cases[c.caseID].status="In Hearing"; saveData(); return c;
}
Case CourtSystem::assignNextUrgentCase() {
    if(m_urgentHeap.empty()) throw std::runtime_error("Heap Empty");
    Case c = m_urgentHeap.top(); m_urgentHeap.pop(); m_cases[c.caseID].status="In Hearing"; saveData(); return c;
}
Case CourtSystem::viewNextRegularCase() const { if(m_regularQueue.empty()) throw std::runtime_error("Empty"); return m_regularQueue.front(); }
Case CourtSystem::viewNextUrgentCase() const { if(m_urgentHeap.empty()) throw std::runtime_error("Empty"); return m_urgentHeap.top(); }
bool CourtSystem::isRegularQueueEmpty() const { return m_regularQueue.empty(); }
bool CourtSystem::isUrgentHeapEmpty() const { return m_urgentHeap.empty(); }

// Core
void CourtSystem::registerJudge(const Judge& j) { m_judges.push_back(j); saveData(); }
void CourtSystem::registerAdvocate(const Advocate& a) { m_advocates.push_back(a); saveData(); }
std::string CourtSystem::generateCaseID() { return std::to_string(200 + m_cases.size()); }
bool CourtSystem::checkConflict(const std::string& judge, const std::string& date) {
    for(const auto& p:m_cases) if(p.second.judge==judge && p.second.hearingDate==date && p.second.status!="Closed") return true;
    return false;
}
void CourtSystem::addNewCase(const Case& c) {
    m_cases[c.caseID] = c;
    addCaseToQueues(c);
    m_people[c.petitionerID] = {c.petitionerID, c.petitionerName, {}, 0};
    m_people[c.petitionerID].caseHistory.push_back(c.caseID + " (Pet)");
    m_people[c.respondentID] = {c.respondentID, c.respondentName, {}, 0};
    m_people[c.respondentID].caseHistory.push_back(c.caseID + " (Res)");
    for(auto& j:m_judges) if(j.name==c.judge) j.casesHandled++;
    addHearingRecord(c.caseID, "TODAY", "Case Filed. First Hearing: " + c.hearingDate);
    saveData();
}
void CourtSystem::closeCase(const std::string& id, const std::string& v, bool pWon, double f) {
    if(m_cases.find(id)==m_cases.end()) throw std::runtime_error("Not Found");
    Case& c = m_cases[id]; c.status="Closed"; c.verdict=v; c.fineAmount=f;
    for(auto& a:m_advocates) if(a.name==c.lawyer) { if(pWon) a.wins++; else a.losses++; }
    if(c.category=="Criminal" && pWon) m_people[c.respondentID].criminalRecordCount++;
    addHearingRecord(id, "TODAY", "Case Closed. Verdict: " + v);
    saveData(); rebalanceQueues();
}

// --- NEW: DETAILED FINANCIAL REPORT ---
FinancialReport CourtSystem::getFinancialReport() {
    FinancialReport fr = {0, 0, 0, 0, 0};
    for(const auto& p : m_cases) {
        fr.totalFees += p.second.courtFee;
        
        if (p.second.category == "Criminal") {
            fr.totalBail += p.second.bailAmount;
        }
        
        if (p.second.status == "Closed") {
            fr.totalFines += p.second.fineAmount;
        } else {
            // Potential revenue logic could go here
        }
    }
    fr.totalRevenue = fr.totalFees + fr.totalFines + fr.totalBail;
    return fr;
}

std::vector<Case> CourtSystem::getCasesByDate(const std::string& d) { std::vector<Case> l; for(auto& p:m_cases) if(p.second.hearingDate==d) l.push_back(p.second); return l; }
std::map<int,int> CourtSystem::getCaseCountsForMonth(int m, int y) {
    std::map<int,int> c; for(auto& p:m_cases) { 
    if(p.second.hearingDate.length()==10 && stoi(p.second.hearingDate.substr(3,2))==m && stoi(p.second.hearingDate.substr(6,4))==y) 
    c[stoi(p.second.hearingDate.substr(0,2))]++; } return c; 
}
std::vector<Judge> CourtSystem::getJudgesByCategory(const std::string& c) { std::vector<Judge> f; for(auto& j:m_judges) if(j.category==c) f.push_back(j); return f; }
std::vector<Advocate> CourtSystem::getAdvocatesByCategory(const std::string& c) { std::vector<Advocate> f; for(auto& a:m_advocates) if(a.category==c) f.push_back(a); return f; }
std::vector<Advocate> CourtSystem::getAllAdvocates() const { return m_advocates; }
std::vector<Case> CourtSystem::getAllCases() const { std::vector<Case> v; for(auto& p:m_cases) v.push_back(p.second); return v; }
Person CourtSystem::getPersonHistory(const std::string& id) { if(m_people.count(id)) return m_people[id]; return {id, "Unknown", {}, 0}; }
Case* CourtSystem::findCase(const std::string& id) { if(m_cases.count(id)) return &m_cases[id]; return nullptr; }

// --- I/O ---
void CourtSystem::saveData() {
    std::ofstream cOut(f_cases); for(auto& p:m_cases) cOut<<p.second.caseID<<"|"<<p.second.petitionerName<<"|"<<p.second.petitionerID<<"|"<<p.second.respondentName<<"|"<<p.second.respondentID<<"|"<<p.second.category<<"|"<<p.second.priority<<"|"<<p.second.hearingDate<<"|"<<p.second.judge<<"|"<<p.second.lawyer<<"|"<<p.second.status<<"|"<<p.second.verdict<<"|"<<p.second.courtFee<<"|"<<p.second.fineAmount<<"|"<<p.second.bailAmount<<"\n";
    std::ofstream jOut(f_judges); for(auto& j:m_judges) jOut<<j.name<<"|"<<j.category<<"|"<<j.casesHandled<<"\n";
    std::ofstream aOut(f_advocates); for(auto& a:m_advocates) aOut<<a.name<<"|"<<a.category<<"|"<<a.wins<<"|"<<a.losses<<"\n";
    std::ofstream pOut(f_people); for(auto& p:m_people) { pOut<<p.second.id<<"|"<<p.second.name<<"|"<<p.second.criminalRecordCount; for(auto& h:p.second.caseHistory) pOut<<"|"<<h; pOut<<"\n"; }
    std::ofstream eOut(f_evidence); for(auto& p:m_evidence) { eOut<<p.first; for(auto& i:p.second) eOut<<"|"<<i; eOut<<"\n"; }
    std::ofstream wOut(f_witnesses); for(auto& p:m_witnesses) { wOut<<p.first; for(auto& i:p.second) wOut<<"|"<<i; wOut<<"\n"; }
    std::ofstream hOut(f_history); for(auto& p:m_history) { hOut<<p.first; for(auto& i:p.second) hOut<<"|"<<i; hOut<<"\n"; }
}
void CourtSystem::loadData() {
    std::string l, t;
    std::ifstream cI(f_cases); while(getline(cI,l)){ std::stringstream s(l); Case c; getline(s,c.caseID,'|'); getline(s,c.petitionerName,'|'); getline(s,c.petitionerID,'|'); getline(s,c.respondentName,'|'); getline(s,c.respondentID,'|'); getline(s,c.category,'|'); getline(s,t,'|'); if(!t.empty())c.priority=stoi(t); getline(s,c.hearingDate,'|'); getline(s,c.judge,'|'); getline(s,c.lawyer,'|'); getline(s,c.status,'|'); getline(s,c.verdict,'|'); getline(s,t,'|'); if(!t.empty())c.courtFee=stod(t); getline(s,t,'|'); if(!t.empty())c.fineAmount=stod(t); getline(s,t,'|'); if(!t.empty())c.bailAmount=stod(t); m_cases[c.caseID]=c; }
    std::ifstream jI(f_judges); while(getline(jI,l)){ std::stringstream s(l); Judge j; getline(s,j.name,'|'); getline(s,j.category,'|'); getline(s,t,'|'); if(!t.empty())j.casesHandled=stoi(t); m_judges.push_back(j); }
    std::ifstream aI(f_advocates); while(getline(aI,l)){ std::stringstream s(l); Advocate a; getline(s,a.name,'|'); getline(s,a.category,'|'); getline(s,t,'|'); if(!t.empty())a.wins=stoi(t); getline(s,t,'|'); if(!t.empty())a.losses=stoi(t); m_advocates.push_back(a); }
    std::ifstream pI(f_people); while(getline(pI,l)){ std::stringstream s(l); std::string id; getline(s,id,'|'); Person p; p.id=id; getline(s,p.name,'|'); getline(s,t,'|'); if(!t.empty())p.criminalRecordCount=stoi(t); while(getline(s,t,'|'))p.caseHistory.push_back(t); m_people[id]=p; }
    std::ifstream eI(f_evidence); while(getline(eI,l)){ std::stringstream s(l); std::string id; getline(s,id,'|'); while(getline(s,t,'|')) m_evidence[id].push_back(t); }
    std::ifstream wI(f_witnesses); while(getline(wI,l)){ std::stringstream s(l); std::string id; getline(s,id,'|'); while(getline(s,t,'|')) m_witnesses[id].push_back(t); }
    std::ifstream hI(f_history); while(getline(hI,l)){ std::stringstream s(l); std::string id; getline(s,id,'|'); while(getline(s,t,'|')) m_history[id].push_back(t); }
}