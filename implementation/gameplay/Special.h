//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_SPECIAL_H
#define ATHLETES_SPECIAL_H

#include <vector>

class Special {
public:
    const int id;
    int specialType;
    virtual void specialAct() = 0;
    virtual bool checkIfRun() = 0;
    explicit Special(int id, int specialType);
};


#endif //ATHLETES_SPECIAL_H
