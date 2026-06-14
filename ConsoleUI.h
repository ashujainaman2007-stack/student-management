#pragma once
#include "FileManager.h"
#include <string>

namespace SMS {

class ConsoleUI {
public:
    explicit ConsoleUI(FileManager& fm);
    void run();
private:
    FileManager& m_fm;
    void showMainMenu()    const;
    void handleAdd();
    void handleUpdate();
    void handleDelete();
    void handleDisplayAll();
    void handleSearch();
    void handleStatistics() const;
    void handleBackup();
    static std::string readLine(const std::string& prompt);
    static int         readInt(const std::string& prompt, int lo, int hi);
    static double      readDouble(const std::string& prompt, double lo, double hi);
    static bool        confirm(const std::string& question);
    static void printHeader();
    static void printStudent(const Student& s);
    static void printStudentTable(const std::vector<Student>& list);
    static void printResult(const Result& r);
    static void separator();
};

} // namespace SMS
