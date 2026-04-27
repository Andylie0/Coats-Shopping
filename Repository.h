#ifndef REPOSITORY_H
#define REPOSITORY_H
#include <vector>
#include <fstream>
#include <algorithm>
#include "Coats.h"

class repository {
private:
    std::vector<Coats> coats;
    std::string filename;
public:
    repository(const std::string &filename);
    ~repository();
    void addCoat(Coats const &elem);
    void removeCoat(Coats const &elem);
    void updateCoat(Coats const &elem, Coats const &newCoat);
    unsigned long getSize() const;
    bool findElement(Coats const &coat);
    Coats getElement(int index)const;
    void saveToFile();
    void loadFromFile();
    std::vector<Coats> getCoats() const;
};

inline repository::repository(const std::string &filename) {
    this->filename = filename;
    loadFromFile();
}


inline repository::~repository() {
    saveToFile();
}

inline void repository::loadFromFile() {
    std::ifstream fin(filename);
    if (!fin.is_open()) return;

    Coats coat;
    while (fin >> coat) {
        coats.push_back(coat);
    }
    fin.close();
}

inline void repository::saveToFile() {
    std::ofstream fout(filename);
    for (const auto& coat : coats) {
        fout << coat << "\n";
    }
    fout.close();
}


inline void repository::addCoat(Coats const &elem) {
    this->coats.push_back(elem);
    saveToFile();
}

inline void repository::removeCoat(Coats const &elem) {
    auto it = std::find(this->coats.begin(), this->coats.end(), elem);
    this->coats.erase(it);
    saveToFile();
}

inline void repository::updateCoat(Coats const &elem, Coats const &newCoat) {
    for (auto &coat : this->coats) {
        if (coat == elem) {
            coat = newCoat;
            saveToFile();
            return;
        }
    }
}

inline unsigned long repository::getSize() const {
    return this->coats.size();
}

inline bool repository::findElement(Coats const &coat) {
    auto it = std::find(this->coats.begin(), this->coats.end(), coat);
    if (it == this->coats.end())
        return false;
    return true;
}

inline Coats repository::getElement(int index) const {
    return this->coats.at(index);
}

inline std::vector<Coats> repository::getCoats() const {
    return this->coats;
}

#endif //REPOSITORY_H
