#ifndef CSVUSERREPOSITORY_H
#define CSVUSERREPOSITORY_H

#include "userRepository.h"

class CSVUserRepository : public userRepository {
public:
    CSVUserRepository(const std::string &filename);
    void saveToFile() override;
};

#endif //CSVUSERREPOSITORY_H
