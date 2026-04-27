//
// Created by Taminea on 30-May-25.
//

#ifndef ACTION_H
#define ACTION_H

#include "Repository.h"
#include "Coats.h"

class Action {
public:
    Action() = default;
    ~Action() = default;
    virtual void executeUndo() = 0;
    virtual void executeRedo() = 0;
};

class ActionAdd : public Action {
private:
    repository &repo;
    Coats coat;
public:
    ActionAdd(repository &repo, Coats &coat): repo(repo), coat(coat) {}
    void executeUndo() override;
    void executeRedo() override;
};

class ActionRemove : public Action {
private:
    repository &repo;
    Coats coat;
public:
    ActionRemove(repository &repo, Coats &coat): repo(repo), coat(coat) {}
    void executeUndo() override;
    void executeRedo() override;
};

class ActionUpdate : public Action {
private:
    repository &repo;
    Coats coat;
    Coats newCoat;
public:
    ActionUpdate(repository &repo, Coats &newCoat, Coats &coat): repo(repo), newCoat(newCoat), coat(coat) {}
    void executeUndo() override;
    void executeRedo() override;
};





#endif //ACTION_H
