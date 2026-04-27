//
// Created by Taminea on 09-Apr-25.
//

#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H
#include "Coats.h"
#include <algorithm>
#include <vector>
#include <fstream>
#include <windows.h>
#include <shellapi.h>


class userRepository {
protected:
    std::vector<Coats> coats;
    std::string filename;
public:
    userRepository(const std::string &filename);
    virtual ~userRepository() = default;
    void addCoat(Coats const &elem);
    void removeCoat(Coats const &elem);
    std::vector<Coats> userCoats();
    unsigned long getSize() const;
    bool findElement(Coats const &coat);
    Coats getElement(int index)const;
    virtual void saveToFile();
    void loadFromFile();
    void OpenInApp() const;
};

inline userRepository::userRepository(const std::string &filename) {
    this->filename = filename;
}


inline void userRepository::loadFromFile() {
    std::ifstream fin(filename);
    if (!fin.is_open()) return;

    Coats coat;
    while (fin >> coat) {
        coats.push_back(coat);
    }
    fin.close();
}

inline void userRepository::saveToFile() {
    std::ofstream fout(filename);
    for (const auto& coat : coats) {
        fout << coat << "\n";
    }
    fout.close();
}

inline std::vector<Coats> userRepository::userCoats() {
    return this->coats;
}


inline void userRepository::addCoat(Coats const &elem) {
    this->coats.push_back(elem);
    saveToFile();
}

inline void userRepository::removeCoat(Coats const &elem) {
    auto it = std::find(this->coats.begin(), this->coats.end(), elem);
    this->coats.erase(it);
    saveToFile();
}

inline unsigned long userRepository::getSize() const {
    return this->coats.size();
}

inline bool userRepository::findElement(Coats const &coat) {
    auto it = std::find(this->coats.begin(), this->coats.end(), coat);
    if (it == this->coats.end())
        return false;
    return true;
}

inline Coats userRepository::getElement(int index) const {
    return this->coats.at(index);
}

inline  void userRepository::OpenInApp() const {
#ifdef _WIN32
        ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
#else
        std::string command = "xdg-open " + filename;
        system(command.c_str());
#endif
}

#endif //USERREPOSITORY_H
