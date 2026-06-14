#include "FileManager.h"
#include "ConsoleUI.h"
#include <cstdlib>
#include <exception>
#include <iostream>

int main() {
    try {
        SMS::FileManager fm("students.dat");
        const SMS::Result r = fm.load();
        std::cout << (r.ok() ? "[INFO] " : "[WARN] ") << r.message << "\n";
        SMS::ConsoleUI ui(fm);
        ui.run();
    } catch (const std::exception& ex) {
        std::cerr << "[FATAL] " << ex.what() << "\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
