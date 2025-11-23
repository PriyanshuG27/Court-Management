#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <conio.h> 
#include <windows.h> 
#include <thread>
#include <map>

namespace Color {
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string WHITE   = "\033[37m";
    const std::string BOLD    = "\033[1m";
    const std::string RESET   = "\033[0m";
    const std::string BG_BLUE = "\033[44m";
    const std::string BG_RED  = "\033[41m";
    const std::string BG_GREEN= "\033[42m";
    const std::string BG_GREY = "\033[100m";
}

void clearScreen() { system("cls"); }

void pause() {
    std::cout << Color::MAGENTA << "\n [Press any key to continue...]" << Color::RESET;
    _getch();
}

// --- FIXED: Renamed to match main.cpp call ---
void typewriterPrint(const std::string& text, int speed = 15) {
    for(char c : text) {
        std::cout << c;
        if(c == '\n') Sleep(speed * 2);
        else Sleep(speed);
    }
    std::cout << "\n";
}

void matrixRain() {
    clearScreen();
    std::cout << Color::GREEN;
    for(int i=0; i<30; i++) {
        for(int j=0; j<80; j++) {
            if(rand()%20>18) std::cout << (char)(rand()%94+33);
            else std::cout << " ";
        }
        std::cout << "\n";
        Sleep(20);
    }
    std::cout << Color::RESET;
    clearScreen();
}

std::string inputPassword() {
    std::string pass = ""; char ch;
    while ((ch = _getch()) != 13) { if (ch == 8) { if (!pass.empty()) { std::cout << "\b \b"; pass.pop_back(); } } else { pass += ch; std::cout << "*"; } }
    std::cout << "\n"; return pass;
}

void showLogo() {
    std::cout << Color::CYAN << Color::BOLD;
    std::cout << R"(
   _____ ____  _    _ _____ _______   __  __          _   _ 
  / ____/ __ \| |  | |  __ \__   __| |  \/  |   /\   | \ | |
 | |   | |  | | |  | | |__) | | |    | \  / |  /  \  |  \| |
 | |   | |  | | |  | |  _  /  | |    | |\/| | / /\ \ | . ` |
 | |___| |__| | |__| | | \ \  | |    | |  | |/ ____ \| |\  |
  \_____\____/ \____/|_|  \_\ |_|    |_|  |_/_/    \_\_| \_|
    )" << Color::RESET << "\n";
    std::cout << "      LEGAL PRACTICE MANAGEMENT SYSTEM v9.0\n\n";
}

void printHeader(const std::string& title) {
    std::cout << "\n" << Color::BG_BLUE << Color::WHITE << Color::BOLD 
              << "  " << std::left << std::setw(76) << title << Color::RESET << "\n\n";
}

void printSuccess(const std::string& msg) { std::cout << Color::GREEN << " [✔] " << msg << Color::RESET << "\n"; }
void printError(const std::string& msg) { std::cout << Color::RED << " [✘] " << msg << Color::RESET << "\n"; }

void showProgressBar(const std::string& task) {
    std::cout << Color::YELLOW << " " << task << "\n" << Color::RESET;
    std::cout << " ╔══════════════════════════════════════════════╗\n ";
    for (int i = 0; i < 46; ++i) { std::cout << "█"; Sleep(10); }
    std::cout << "\n ╚══════════════════════════════════════════════╝\n";
    Sleep(100);
}

void drawBox(const std::string& content, std::string color = Color::WHITE) {
    std::string border(content.length() + 4, '=');
    std::cout << color << " ╔" << border << "╗\n ║  " << content << "  ║\n ╚" << border << "╝" << Color::RESET << "\n";
}

void drawBarChart(const std::string& label, int value, int maxVal, std::string color) {
    int barLen = (value * 40) / (maxVal == 0 ? 1 : maxVal);
    std::cout << std::left << std::setw(20) << label << " │ " << color;
    for(int i=0; i<barLen; i++) std::cout << "█";
    if (barLen == 0 && value > 0) std::cout << "▏";
    std::cout << Color::RESET << " " << value << "\n";
}

void showGavelAnimation() {
    system("cls");
    std::cout << Color::CYAN << "\n\n\n      Preparing Verdict...\n"; Sleep(600);
    system("cls");
    std::cout << Color::RED << Color::BOLD;
    std::cout << R"(
       
          
       ___________
      |           |
      |___________|
          |   |   //
          |   |  //
          |   | //  BANG!
          |   |//
      _________________
     |_________________|
    )" << "\n";
    Beep(100, 400); 
    std::cout << "\n      ORDER IN THE COURT!\n" << Color::RESET;
    Sleep(1000);
}

int getDayOfWeek(int d, int m, int y) { static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4}; y -= m < 3; return (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7; }
int getDaysInMonth(int m, int y) { if (m == 2) return ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) ? 29 : 28; if (m == 4 || m == 6 || m == 9 || m == 11) return 30; return 31; }

void drawCalendar(int m, int y, std::map<int, int>& counts) {
    std::cout << "\n" << Color::BG_GREY << Color::WHITE << Color::BOLD << "   MONTH " << m << " / " << y << "   " << Color::RESET << "\n";
    std::cout << Color::CYAN << " Sun    Mon    Tue    Wed    Thu    Fri    Sat " << Color::RESET << "\n";
    std::cout << "───────────────────────────────────────────────────\n";
    int startDay = getDayOfWeek(1, m, y);
    int daysInMonth = getDaysInMonth(m, y);
    for (int i = 0; i < startDay; i++) std::cout << "       "; 
    for (int day = 1; day <= daysInMonth; day++) {
        if (counts[day] > 0) std::cout << Color::BG_RED << Color::WHITE << std::setw(3) << day << "(" << std::setw(1) << counts[day] << ")" << Color::RESET << " ";
        else std::cout << std::setw(3) << day << "    " << " ";
        if ((day + startDay) % 7 == 0) std::cout << "\n\n";
    }
    std::cout << "\n";
}

void drawQueues(int urgentCount, const std::string& nextUrgent, int regCount, const std::string& nextReg) {
    std::cout << "\n" << Color::RED << " [!] URGENT HEAP: " << urgentCount << " Waiting\n" << Color::RESET;
    if (urgentCount > 0) std::cout << "     " << Color::BG_RED << Color::WHITE << " " << nextUrgent << " " << Color::RESET << "\n";
    else std::cout << "     [ Empty ]\n";
    std::cout << "\n" << Color::BLUE << " [R] REGULAR QUEUE: " << regCount << " Waiting\n" << Color::RESET;
    if (regCount > 0) std::cout << "     " << Color::BG_BLUE << Color::WHITE << " " << nextReg << " " << Color::RESET << "\n";
    else std::cout << "     [ Empty ]\n";
    std::cout << "\n────────────────────────────────────────────────────────────\n";
}

#endif // UTILS_H