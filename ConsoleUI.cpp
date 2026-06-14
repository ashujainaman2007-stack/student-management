#include "ConsoleUI.h"
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>

namespace SMS {

ConsoleUI::ConsoleUI(FileManager& fm) : m_fm(fm) {}

void ConsoleUI::run() {
    printHeader();
    while (true) {
        showMainMenu();
        const int choice = readInt("Enter choice", 0, 7);
        std::cout << "\n";
        switch (choice) {
            case 1: handleAdd();         break;
            case 2: handleUpdate();      break;
            case 3: handleDelete();      break;
            case 4: handleDisplayAll();  break;
            case 5: handleSearch();      break;
            case 6: handleStatistics();  break;
            case 7: handleBackup();      break;
            case 0: std::cout << "Goodbye!\n"; return;
        }
        std::cout << "\nPress ENTER to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void ConsoleUI::showMainMenu() const {
    separator();
    std::cout << "        STUDENT MANAGEMENT SYSTEM\n";
    separator();
    std::cout << "  [1] Add Student\n"
              << "  [2] Update Student\n"
              << "  [3] Delete Student\n"
              << "  [4] Display All Students\n"
              << "  [5] Search Student\n"
              << "  [6] Statistics\n"
              << "  [7] Backup Data\n"
              << "  [0] Exit\n";
    separator();
}

void ConsoleUI::handleAdd() {
    std::cout << "\n=== Add New Student ===\n";
    Student s;
    s.rollNumber = readInt("  Roll Number", MIN_ROLL, MAX_ROLL);
    const std::string name   = readLine("  Full Name");
    const std::string course = readLine("  Course");
    const std::string email  = readLine("  Email (or blank)");
    s.age = readInt("  Age", 5, 120);
    s.gpa = readDouble("  GPA (0.0-4.0)", MIN_GPA, MAX_GPA);
    std::strncpy(s.name,   name.c_str(),   MAX_NAME_LEN   - 1);
    std::strncpy(s.course, course.c_str(), MAX_COURSE_LEN - 1);
    std::strncpy(s.email,  email.c_str(),  MAX_EMAIL_LEN  - 1);
    printResult(m_fm.addStudent(s));
}

void ConsoleUI::handleUpdate() {
    std::cout << "\n=== Update Student ===\n";
    const int roll = readInt("  Roll Number to update", MIN_ROLL, MAX_ROLL);
    auto opt = m_fm.findByRoll(roll);
    if (!opt) { printResult(Result::notFound("Roll " + std::to_string(roll) + " not found.")); return; }
    std::cout << "\nExisting record:\n";
    printStudent(*opt);
    std::cout << "\nEnter new values (leave blank to keep existing):\n";
    Student s = *opt;
    auto updateStr = [](char* field, int maxLen, const std::string& prompt) {
        std::string val = readLine(prompt);
        if (!val.empty()) std::strncpy(field, val.c_str(), maxLen - 1);
    };
    updateStr(s.name,   MAX_NAME_LEN,   "  New Name  ");
    updateStr(s.course, MAX_COURSE_LEN, "  New Course");
    updateStr(s.email,  MAX_EMAIL_LEN,  "  New Email ");
    std::cout << "  New Age [" << s.age << "]: ";
    std::string tmp; std::getline(std::cin, tmp);
    if (!tmp.empty()) s.age = std::stoi(tmp);
    std::cout << "  New GPA [" << s.gpa << "]: ";
    std::getline(std::cin, tmp);
    if (!tmp.empty()) s.gpa = std::stod(tmp);
    printResult(m_fm.updateStudent(s));
}

void ConsoleUI::handleDelete() {
    std::cout << "\n=== Delete Student ===\n";
    const int roll = readInt("  Roll Number to delete", MIN_ROLL, MAX_ROLL);
    auto opt = m_fm.findByRoll(roll);
    if (!opt) { printResult(Result::notFound("Roll " + std::to_string(roll) + " not found.")); return; }
    std::cout << "\nRecord to delete:\n";
    printStudent(*opt);
    if (!confirm("Are you sure? (y/N)")) { std::cout << "Deletion cancelled.\n"; return; }
    printResult(m_fm.deleteStudent(roll));
}

void ConsoleUI::handleDisplayAll() {
    std::cout << "\n=== All Students ===\n";
    const auto& all = m_fm.all();
    if (all.empty()) { std::cout << "No records found.\n"; return; }
    printStudentTable(all);
    std::cout << "Total: " << all.size() << " record(s).\n";
}

void ConsoleUI::handleSearch() {
    std::cout << "\n=== Search ===\n"
              << "  [1] By Roll Number\n"
              << "  [2] By Name\n"
              << "  [3] By Course\n";
    const int choice = readInt("  Option", 1, 3);
    if (choice == 1) {
        auto opt = m_fm.findByRoll(readInt("  Roll Number", MIN_ROLL, MAX_ROLL));
        if (!opt) { printResult(Result::notFound("No record found.")); return; }
        printStudent(*opt);
    } else if (choice == 2) {
        auto res = m_fm.findByName(readLine("  Name (partial ok)"));
        if (res.empty()) { printResult(Result::notFound("No match.")); return; }
        printStudentTable(res);
    } else {
        auto res = m_fm.searchByCourse(readLine("  Course (partial ok)"));
        if (res.empty()) { printResult(Result::notFound("No match.")); return; }
        printStudentTable(res);
    }
}

void ConsoleUI::handleStatistics() const {
    std::cout << "\n=== Statistics ===\n";
    const auto& all = m_fm.all();
    if (all.empty()) { std::cout << "No data available.\n"; return; }
    double totalGpa=0, maxGpa=all[0].gpa, minGpa=all[0].gpa;
    int totalAge=0;
    std::map<std::string,int> courses;
    for (const auto& s : all) {
        totalGpa += s.gpa; maxGpa=std::max(maxGpa,s.gpa); minGpa=std::min(minGpa,s.gpa);
        totalAge += s.age; courses[s.course]++;
    }
    const double n = (double)all.size();
    std::cout << std::fixed << std::setprecision(2);
    separator();
    std::cout << "  Total Students : " << (int)n     << "\n"
              << "  Average GPA    : " << totalGpa/n << "\n"
              << "  Highest GPA    : " << maxGpa     << "\n"
              << "  Lowest GPA     : " << minGpa     << "\n"
              << "  Average Age    : " << totalAge/n << "\n";
    separator();
    std::cout << "  Enrolments per Course:\n";
    for (const auto& [c,cnt] : courses)
        std::cout << "    " << std::left << std::setw(30) << c << cnt << "\n";
    separator();
}

void ConsoleUI::handleBackup() {
    std::cout << "\n=== Backup Data ===\n";
    printResult(m_fm.backup());
}

std::string ConsoleUI::readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt << ": ";
    std::getline(std::cin, line);
    const auto s = line.find_first_not_of(" \t\r\n");
    if (s == std::string::npos) return "";
    return line.substr(s, line.find_last_not_of(" \t\r\n") - s + 1);
}

int ConsoleUI::readInt(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::cout << prompt << " [" << lo << "-" << hi << "]: ";
        std::string line; std::getline(std::cin, line);
        try { int v = std::stoi(line); if (v>=lo && v<=hi) return v; } catch (...) {}
        std::cout << "  [!] Invalid. Enter a number between " << lo << " and " << hi << ".\n";
    }
}

double ConsoleUI::readDouble(const std::string& prompt, double lo, double hi) {
    while (true) {
        std::cout << prompt << " [" << lo << "-" << hi << "]: ";
        std::string line; std::getline(std::cin, line);
        try { double v = std::stod(line); if (v>=lo && v<=hi) return v; } catch (...) {}
        std::cout << "  [!] Invalid. Enter a number between " << lo << " and " << hi << ".\n";
    }
}

bool ConsoleUI::confirm(const std::string& q) {
    std::cout << q << " ";
    std::string line; std::getline(std::cin, line);
    return !line.empty() && (line[0]=='y' || line[0]=='Y');
}

void ConsoleUI::printHeader() {
    separator();
    std::cout << "  +------------------------------------------+\n"
              << "  |    STUDENT MANAGEMENT SYSTEM v1.0        |\n"
              << "  |    Production Build  |  C++17            |\n"
              << "  +------------------------------------------+\n";
    separator();
}

void ConsoleUI::printStudent(const Student& s) {
    separator();
    std::cout << "  Roll   : " << s.rollNumber << "\n"
              << "  Name   : " << s.name       << "\n"
              << "  Course : " << s.course     << "\n"
              << "  Email  : " << (std::strlen(s.email) ? s.email : "N/A") << "\n"
              << "  Age    : " << s.age        << "\n"
              << "  GPA    : " << std::fixed << std::setprecision(2) << s.gpa << "\n";
    separator();
}

void ConsoleUI::printStudentTable(const std::vector<Student>& list) {
    const int W1=8, W2=22, W3=20, W4=5, W5=6;
    const std::string line(W1+W2+W3+W4+W5+12, '-');
    std::cout << "\n" << line << "\n"
              << std::left
              << std::setw(W1) << "Roll"
              << std::setw(W2) << "Name"
              << std::setw(W3) << "Course"
              << std::setw(W4) << "Age"
              << std::setw(W5) << "GPA"
              << "\n" << line << "\n";
    for (const auto& s : list)
        std::cout << std::left
                  << std::setw(W1) << s.rollNumber
                  << std::setw(W2) << std::string(s.name).substr(0,W2-1)
                  << std::setw(W3) << std::string(s.course).substr(0,W3-1)
                  << std::setw(W4) << s.age
                  << std::fixed << std::setprecision(2)
                  << std::setw(W5) << s.gpa << "\n";
    std::cout << line << "\n";
}

void ConsoleUI::printResult(const Result& r) {
    std::cout << (r.ok() ? "  [OK]  " : "  [ERR] ") << r.message << "\n";
}

void ConsoleUI::separator() {
    std::cout << "-------------------------------------------------\n";
}

} // namespace SMS
