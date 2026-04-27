#include "CSVUserRepository.h"
#include <fstream>

CSVUserRepository::CSVUserRepository(const std::string &filename) : userRepository(filename) {}

void CSVUserRepository::saveToFile() {
    std::ofstream fout(filename);
    for (const auto& coat : coats) {
        fout << coat << "\n"; // Uses operator<<, which already writes CSV style
    }
    fout.close();

    std::string aux = "notepad \"" + this->filename + "\"";
    system(aux.c_str());
}
