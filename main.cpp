#include <iostream>
#include <vector>
#include <conio.h>
#include <iomanip>
#include <limits>
#include <algorithm>
#include "courtsystem.h"
#include "utils.h"

std::string selectFromList(const std::vector<std::string>& options, const std::string& title) {
    int sel = 0;
    while(true) {
        clearScreen(); showLogo(); printHeader(title);
        std::cout << Color::WHITE << "╔════════════════════════════════════════════════════════════════════════════╗\n";
        for(int i=0; i<options.size(); i++) {
            std::cout << "║ ";
            if(i==sel) std::cout << Color::BG_BLUE << std::left << std::setw(74) << (" > " + options[i]) << Color::RESET;
            else std::cout << std::left << std::setw(74) << ("   " + options[i]);
            std::cout << Color::WHITE << " ║\n";
        }
        std::cout << "╚════════════════════════════════════════════════════════════════════════════╝\n" << Color::RESET;
        int k = _getch();
        if(k==224) { k=_getch(); if(k==72 && sel > 0) sel--; if(k==80 && sel < options.size()-1) sel++; }
        else if(k==13) return options[sel];
    }
}

// --- VIEW DETAILS (Shows Bail & Everything) ---
void viewCaseDetails(CourtSystem& sys, const std::string& id) {
    Case* c = sys.findCase(id);
    if (!c) { printError("Case Not Found!"); pause(); return; }

    clearScreen();
    drawBox("CASE FILE: " + id, Color::CYAN);
    
    std::cout << Color::BOLD << "\n [ BASIC INFORMATION ]" << Color::RESET << "\n";
    std::cout << " Status     : " << ((c->status=="Closed")?Color::RED:Color::GREEN) << c->status << Color::RESET << "\n";
    std::cout << " Category   : " << c->category << "\n";
    std::cout << " Parties    : " << c->petitionerName << " vs " << c->respondentName << "\n";
    std::cout << " Judge      : " << c->judge << "\n";
    std::cout << " Lawyer     : " << c->lawyer << "\n";
    std::cout << " Hearing    : " << c->hearingDate << "\n";

    std::cout << Color::BOLD << "\n [ FINANCIALS (INR) ]" << Color::RESET << "\n";
    std::cout << " Court Fee  : Rs. " << c->courtFee << "\n";
    
    // FIXED: Show Bail only here
    if (c->category == "Criminal") {
        std::cout << " Bail Amt   : " << Color::YELLOW << "Rs. " << c->bailAmount << Color::RESET << "\n";
    }
    if (c->status == "Closed") {
        std::cout << " Verdict    : " << c->verdict << "\n";
        std::cout << " Fine       : Rs. " << c->fineAmount << "\n";
    }

    std::cout << Color::BOLD << "\n [ EVIDENCE LOCKER ]" << Color::RESET << "\n";
    auto ev = sys.getEvidence(id);
    if(ev.empty()) std::cout << " (None)\n";
    for(auto& e : ev) std::cout << " - " << e << "\n";

    std::cout << Color::BOLD << "\n [ WITNESS LIST ]" << Color::RESET << "\n";
    auto wt = sys.getWitnesses(id);
    if(wt.empty()) std::cout << " (None)\n";
    for(auto& w : wt) std::cout << " - " << w << "\n";

    std::cout << Color::BOLD << "\n [ PROCEEDINGS HISTORY ]" << Color::RESET << "\n";
    auto hi = sys.getCaseHistory(id);
    for(auto& h : hi) std::cout << " > " << h << "\n";

    std::cout << "\n";
    pause();
}

void menuViewAll(CourtSystem& sys) {
    while(true) {
        clearScreen(); printHeader("MASTER DATABASE (INDIA REGISTRY)");
        auto cases = sys.getAllCases();
        
        std::sort(cases.begin(), cases.end(), [](const Case& a, const Case& b) {
            try { return std::stoi(a.caseID) < std::stoi(b.caseID); } catch (...) { return a.caseID < b.caseID; }
        });

        std::cout << Color::BG_BLUE << std::left << std::setw(8) << " ID" << std::setw(20) << " PETITIONER" << std::setw(15) << " STATUS" << Color::RESET << "\n";
        for(auto& c : cases) std::cout << " " << std::setw(7) << c.caseID << std::setw(20) << c.petitionerName.substr(0,18) << std::setw(15) << c.status << "\n";
        
        // FIXED: View Search Feature
        std::cout << "\n [S] Search Case Details (View Bail/Evidence)   [X] Back\n > ";
        char ch = _getch();
        if (tolower(ch) == 's') {
            std::cout << "\n Enter Case ID: "; std::string id; std::cin >> id; std::cin.ignore();
            viewCaseDetails(sys, id);
        } else if (tolower(ch) == 'x') {
            return;
        }
    }
}

// --- FIXED: DETAILED FINANCIALS ---
void menuFinances(CourtSystem& sys) {
    clearScreen(); printHeader("FINANCIAL ANALYTICS (INR)");
    FinancialReport fr = sys.getFinancialReport();
    
    drawBox("REVENUE STREAMS", Color::YELLOW);
    std::cout << "\n";
    
    int maxVal = (fr.totalRevenue == 0) ? 100 : fr.totalRevenue;
    
    drawBarChart("Court Fees", fr.totalFees, maxVal, Color::BLUE);
    drawBarChart("Collected Fines", fr.totalFines, maxVal, Color::RED);
    drawBarChart("Bail Deposits", fr.totalBail, maxVal, Color::YELLOW); // Added Bail
    drawBarChart("Total Revenue", fr.totalRevenue, maxVal, Color::GREEN);
    
    std::cout << "\n DETAILS:\n";
    std::cout << "  Fees Collected : Rs. " << std::fixed << std::setprecision(2) << fr.totalFees << "\n";
    std::cout << "  Fines Collected: Rs. " << fr.totalFines << "\n";
    std::cout << "  Bail Held      : Rs. " << fr.totalBail << "\n";
    pause();
}

void menuAddCase(CourtSystem& sys) {
    Case c; c.caseID = sys.generateCaseID();
    std::vector<std::string> cats = {"Criminal", "Civil", "Family", "Constitutional"};
    c.category = selectFromList(cats, "NEW CASE: CATEGORY");
    clearScreen(); printHeader("CASE FILE: PARTIES");
    drawBox("NEW ID: " + c.caseID, Color::MAGENTA);
    std::cout << " Petitioner: "; std::getline(std::cin, c.petitionerName);
    std::cout << " Pet ID (Aadhar): "; std::getline(std::cin, c.petitionerID);
    std::cout << " Respondent: "; std::getline(std::cin, c.respondentName);
    std::cout << " Res ID (Aadhar): "; std::getline(std::cin, c.respondentID);
    
    std::cout << " Priority (1-4): "; std::cin >> c.priority;
    std::cout << " Fee (Rs): "; std::cin >> c.courtFee;
    std::cin.ignore();

    // --- FIXED: EVIDENCE & WITNESS DURING FILING ---
    std::vector<std::string> tempEvidence;
    while(true) {
        std::cout << "\n Add Evidence Item (ENTER to finish): "; std::string e; std::getline(std::cin, e);
        if(e.empty()) break; tempEvidence.push_back("Exhibit: " + e);
    }
    
    // --- FIXED: BAIL CALCULATION ---
    if (c.category == "Criminal") {
        std::cout << "\n Crime Type (Theft/Fraud/Assault/Murder): "; std::string crime; std::getline(std::cin, crime);
        c.bailAmount = sys.calculateBail(crime, c.priority, tempEvidence.size());
        if(c.bailAmount > 0) drawBox("BAIL SET: Rs. " + std::to_string((int)c.bailAmount), Color::YELLOW);
        else drawBox("BAIL DENIED", Color::RED);
    }

    // JUDGE SELECTION (AUTO/MANUAL)
    std::cout << "\n [1] Auto-Assign Judge  [2] Manual Select\n > ";
    int jc; std::cin >> jc; std::cin.ignore();
    if(jc==1) { 
        c.judge = sys.autoAssignJudge(c.category); 
        printSuccess("Assigned: "+c.judge); Sleep(800); 
    } else {
        auto jList = sys.getJudgesByCategory(c.category);
        std::vector<std::string> jN; for(auto& j:jList) jN.push_back(j.name);
        c.judge = selectFromList(jN, "SELECT JUDGE");
    }

    auto aList = sys.getAdvocatesByCategory(c.category);
    std::vector<std::string> aN; for(auto& a:aList) aN.push_back(a.name);
    c.lawyer = selectFromList(aN, "SELECT ADVOCATE");

    while(true) {
        clearScreen(); std::cout << " Judge: " << c.judge << "\n Enter Date (DD-MM-YYYY): "; std::getline(std::cin, c.hearingDate);
        if(sys.checkConflict(c.judge, c.hearingDate)) { printError("JUDGE BUSY!"); pause(); } else break;
    }

    sys.addNewCase(c); 
    for(auto& e : tempEvidence) sys.addEvidence(c.caseID, e); // Save Evidence
    printSuccess("FILED"); drawBox("ID: " + c.caseID, Color::BG_GREEN); pause();
}

void menuCloseCase(CourtSystem& sys) {
    std::vector<Case> all = sys.getAllCases();
    std::vector<std::string> open;
    for(auto& c : all) if(c.status.find("Closed") == std::string::npos) open.push_back(c.caseID + " | " + c.petitionerName);
    if(open.empty()) { printError("No Active Cases"); pause(); return; }
    open.push_back("CANCEL");
    std::string sel = selectFromList(open, "SELECT CASE TO CONCLUDE");
    if(sel=="CANCEL") return;
    std::string id = sel.substr(0, sel.find(" |"));
    clearScreen(); printHeader("DELIVER VERDICT: " + id);
    std::cout << " Verdict: "; std::string v; std::getline(std::cin, v);
    std::cout << " Petitioner Won? (1=Yes 0=No): "; int w; std::cin >> w;
    double f=0; if(w==1) { std::cout << " Fine Amount (Rs): "; std::cin>>f; }
    std::cin.ignore();
    typewriterPrint("Recording Verdict...", 30);
    showGavelAnimation();
    sys.closeCase(id, v, w==1, f); printSuccess("Case Closed."); pause();
}

// --- FIXED: SORTED ADVOCATE STATS ---
void menuAdvocateStats(CourtSystem& sys) {
    clearScreen(); printHeader("ADVOCATE RANKINGS (WIN %)");
    auto advs = sys.getAllAdvocates();
    
    // Sort Descending
    std::sort(advs.begin(), advs.end(), [](const Advocate& a, const Advocate& b) {
        double rA = (a.wins+a.losses==0)?0:(double)a.wins/(a.wins+a.losses);
        double rB = (b.wins+b.losses==0)?0:(double)b.wins/(b.wins+b.losses);
        return rA > rB;
    });

    for(auto& a : advs) {
        int t = a.wins + a.losses; if(t==0) continue;
        int rate = (a.wins * 100) / t;
        std::cout << Color::BOLD << " " << std::left << std::setw(20) << a.name << Color::RESET << " Win Rate: " << rate << "%\n";
        drawBarChart("Wins", a.wins, t, Color::GREEN);
        drawBarChart("Losses", a.losses, t, Color::RED);
        std::cout << "\n";
    }
    pause();
}

// --- EXISTING FUNCTIONS ---
void menuSessionController(CourtSystem& sys) {
    while(true) {
        clearScreen(); printHeader("COURT SESSION");
        std::string nextU="---", nextR="---";
        if (!sys.isUrgentHeapEmpty()) { Case c=sys.viewNextUrgentCase(); nextU=c.caseID+" (P"+std::to_string(c.priority)+")"; }
        if (!sys.isRegularQueueEmpty()) { Case c=sys.viewNextRegularCase(); nextR=c.caseID; }
        drawQueues(sys.isUrgentHeapEmpty()?0:5, nextU, sys.isRegularQueueEmpty()?0:5, nextR);
        std::cout << " [1] Call Urgent [2] Call Regular [0] Back\n > ";
        int c = _getch()-'0';
        try { if(c==1) { sys.assignNextUrgentCase(); printSuccess("Called Urgent"); Sleep(500); } else if(c==2) { sys.assignNextRegularCase(); printSuccess("Called Regular"); Sleep(500); } else if(c==0) return; } catch(...) {}
    }
}
void menuDocket(CourtSystem& sys) {
    clearScreen(); printHeader("CALENDAR");
    std::cout << "Month: "; int m; std::cin>>m; std::cout<<"Year: "; int y; std::cin>>y; std::cin.ignore();
    auto counts = sys.getCaseCountsForMonth(m, y); drawCalendar(m, y, counts);
    std::cout << "\nDate (0 exit): "; int d; std::cin>>d;
    if(d!=0) {
        std::stringstream ss; ss<<std::setw(2)<<std::setfill('0')<<d<<"-"<<std::setw(2)<<std::setfill('0')<<m<<"-"<<y;
        auto list = sys.getCasesByDate(ss.str());
        clearScreen(); printHeader(ss.str());
        for(auto& c:list) { drawBox(c.caseID + " | " + c.status, Color::CYAN); std::cout<<c.petitionerName<<" vs "<<c.respondentName<<"\n"; }
        pause();
    }
}
void menuManageCaseFile(CourtSystem& sys) {
    clearScreen(); printHeader("CASE FILE MANAGER");
    std::cout << "Enter Case ID: "; std::string id; std::getline(std::cin, id);
    Case* c = sys.findCase(id);
    if (!c) { printError("Not Found"); pause(); return; }
    while(true) {
        clearScreen(); drawBox("CASE: " + id + " (" + c->status + ")", Color::CYAN);
        std::cout << " 1. Evidence Locker\n 2. Witness List\n 3. Case History\n 4. UPDATE HEARING (Adjourn)\n 5. Back\n > ";
        int ch; std::cin >> ch; std::cin.ignore();
        if(ch==1) {
            auto l=sys.getEvidence(id); for(auto& e:l) std::cout<<" - "<<e<<"\n";
            std::cout<<"\nAdd Exhibit (ENTER skip): "; std::string i; std::getline(std::cin, i);
            if(!i.empty()) sys.addEvidence(id, "Exhibit: "+i);
        } else if(ch==2) {
            auto l=sys.getWitnesses(id); for(auto& w:l) std::cout<<" - "<<w<<"\n";
            std::cout<<"\nAdd Witness: "; std::string n; std::getline(std::cin, n);
            if(!n.empty()) { std::cout<<"Type: "; std::string t; std::getline(std::cin,t); sys.addWitness(id, n, t); }
        } else if(ch==3) {
            auto l=sys.getCaseHistory(id); for(auto& h:l) std::cout<<h<<"\n"; pause();
        } else if(ch==4) {
            std::cout << " New Date: "; std::string d; std::getline(std::cin, d);
            std::cout << " Reason: "; std::string r; std::getline(std::cin, r);
            if(sys.checkConflict(c->judge, d)) { printError("Busy!"); pause(); }
            else { sys.adjournCase(id, d, r); printSuccess("Adjourned."); pause(); }
        } else break;
    }
}
void menuAddResource(CourtSystem& sys) {
    clearScreen(); printHeader("REGISTER NEW RESOURCE");
    std::cout << " [1] Judge\n [2] Advocate\n > "; int t; std::cin >> t; std::cin.ignore();
    std::cout << " Full Name: "; std::string n; std::getline(std::cin, n);
    std::vector<std::string> cats = {"Criminal", "Civil", "Family"};
    std::string cat = selectFromList(cats, "SELECT SPECIALIZATION");
    if(t==1) sys.registerJudge({n, cat, 0}); else sys.registerAdvocate({n, cat, 0, 0});
    printSuccess("Resource Added."); pause();
}
void menuPersonHistory(CourtSystem& sys) {
    clearScreen(); printHeader("BACKGROUND CHECK");
    std::cout << " Enter ID: "; std::string id; std::getline(std::cin, id);
    Person p = sys.getPersonHistory(id);
    drawBox(p.name + (p.criminalRecordCount>0?" [CRIMINAL]":" [CLEAN]"), (p.criminalRecordCount>0?Color::RED:Color::GREEN));
    for(auto& h:p.caseHistory) std::cout<<"> "<<h<<"\n"; pause();
}
bool runLogin(CourtSystem& sys) {
    clearScreen(); showLogo();
    std::cout << "\n User: "; std::string u; std::getline(std::cin, u);
    std::cout << " Pass: "; std::string p = inputPassword();
    sys.currentUserRole = sys.login(u, p);
    if(!sys.currentUserRole.empty()) { typewriterPrint("Authenticating...", 20); return true; }
    printError("Denied"); Sleep(800); return false;
}

int main() {
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif
    matrixRain();
    CourtSystem sys;
    while(!runLogin(sys)) {}
    std::vector<std::string> menu;
    if(sys.currentUserRole == "ADMIN") {
        menu = {"1. Register Resource", "2. Court Session", "3. File New Case", "4. Close Case", "5. View Docket", "6. Manage Case File", "7. Financial Reports", "8. Advocate Stats", "9. Background Check", "10. View All Cases", "11. Exit"};
    } else { menu = {"1. Exit"}; }
    while(true) {
        std::string c = selectFromList(menu, "MAIN DASHBOARD (" + sys.currentUserRole + ")");
        if(c[0]=='1' && c[1]=='.') menuAddResource(sys);
        else if(c[0]=='2') menuSessionController(sys);
        else if(c[0]=='3') menuAddCase(sys);
        else if(c[0]=='4') menuCloseCase(sys);
        else if(c[0]=='5') menuDocket(sys);
        else if(c[0]=='6') menuManageCaseFile(sys);
        else if(c[0]=='7') menuFinances(sys);
        else if(c[0]=='8') menuAdvocateStats(sys);
        else if(c[0]=='9') menuPersonHistory(sys);
        else if(c[0]=='1' && c[1]=='0') menuViewAll(sys);
        else return 0;
    }
}