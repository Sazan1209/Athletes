//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_SPECIAL_H
#define ATHLETES_SPECIAL_H

#include "Object.h"
class GameMap;

class Special : virtual public Object {
public:
    virtual int getSpecialType() = 0;
    virtual void specialAct() = 0;
    virtual bool checkIfRun(GameMap &m) = 0;
};

#endif //ATHLETES_SPECIAL_H
