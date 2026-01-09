#ifndef HTMLUSERREPOSITORY_H
#define HTMLUSERREPOSITORY_H

#include "userRepository.h"

class HTMLUserRepository : public userRepository {
public:
    HTMLUserRepository(const std::string &filename);
    void saveToFile() override;
};

#endif //HTMLUSERREPOSITORY_H
