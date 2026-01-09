//
// Created by Taminea on 25-Mar-25.
//

#ifndef UI_H
#define UI_H
#include "Service.h"


class Ui {
private:
    Service service;
public:
    Ui(const std::string &repo, const std::string &user, const std::string &userType);
    void printMenuAdmin();
    void printMenuUser();
    void run();
    void userRun();
    void choice();
};

inline Ui::Ui(const std::string &repo, const std::string &user,const std::string &userType): service(repo, user, userType) {}

#endif //UI_H
