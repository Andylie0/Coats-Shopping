#ifndef SERVICE_H
#define SERVICE_H
#include "repository.h"
#include "userRepository.h"
#include "CSVUserRepository.h"
#include "HTMLUserRepository.h"
#include <fstream>
#include <memory>
#include <stack>
#include "Action.h"

class Service {
private:
    repository repo;
    userRepository* user;
    std::stack<std::unique_ptr<Action>> undo;
    std::stack<std::unique_ptr<Action>> redo;
public:
    Service(const std::string &repoFile, const std::string &userFile, const std::string& userFileType);
    ~Service();
    void addService(Coats const &elem);
    void removeService(Coats const &elem);
    void updateService(Coats const &elem, Coats const &newElem);
    void addUser(Coats const &elem);
    void removeUser(Coats const &elem);
    unsigned long getSize() const;
    unsigned long getSizeUser() const;
    bool findElement(Coats const &coat);
    bool findUser(Coats const &coat);
    Coats getElement(int index) const;
    Coats getElementUser(int index) const;
    std::vector<Coats> getCoats() const;
    std::vector<Coats> userCoats() const;
    void undoAction();
    void redoAction();
};

inline Service::Service(const std::string& repoFile, const std::string& userFile, const std::string& userFileType): repo(repoFile) {
    if (userFileType == "csv") {
        user = new CSVUserRepository(userFile);
    } else if (userFileType == "html") {
        user = new HTMLUserRepository(userFile);
    } else {
        throw std::invalid_argument("Invalid file type! Must be 'csv' or 'html'.");
    }
}

inline Service::~Service() {
    delete user;
}


inline void Service::addService(Coats const &elem) {
    repo.addCoat(elem);
    Coats newElem = elem;
    undo.push(std::make_unique<ActionAdd>(repo, newElem));
}

inline void Service::removeService(Coats const &elem) {
    repo.removeCoat(elem);
    Coats newElem = elem;
    undo.push(std::make_unique<ActionRemove>(repo, newElem));
}

inline void Service::updateService(Coats const &elem, Coats const &newElem) {
    repo.updateCoat(elem, newElem);
    Coats elem1 = elem;
    Coats newElem1 = newElem;
    undo.push(std::make_unique<ActionUpdate>(repo, newElem1, elem1));
}

inline void Service::addUser(Coats const &elem) {
    user->addCoat(elem);
}

inline void Service::removeUser(Coats const &elem) {
    user->removeCoat(elem);
}

inline unsigned long Service::getSize() const {
    return repo.getSize();
}

inline bool Service::findElement(Coats const &coat) {
    return repo.findElement(coat);
}

inline unsigned long Service::getSizeUser() const {
    return user->getSize();
}

inline bool Service::findUser(Coats const &coat) {
    return user->findElement(coat);
}

inline Coats Service::getElement(int index) const {
    return repo.getElement(index);
}

inline Coats Service::getElementUser(int index) const {
    return user->getElement(index);
}

inline std::vector<Coats> Service::getCoats() const {
    return repo.getCoats();
}

inline std::vector<Coats> Service::userCoats() const {
    return user->userCoats();
}

inline void Service::undoAction() {
    if (undo.empty())
        return;
    undo.top()->executeUndo();
    redo.push(std::move(undo.top()));
    undo.pop();
}

inline void Service::redoAction() {
    if (redo.empty())
        return;
    redo.top()->executeRedo();
    undo.push(std::move(redo.top()));
    redo.pop();
}



#endif //SERVICE_H
