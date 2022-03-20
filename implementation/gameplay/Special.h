//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_SPECIAL_H
#define ATHLETES_SPECIAL_H

#include <cstdlib>
class GameMap;

class Special {
public:
    const int id;
    int specialType;
    virtual void specialAct() = 0;
    virtual bool checkIfRun(GameMap &m) = 0;
    Special(int id, int specialType);
    virtual ~Special() = default;
};

class Flag : public Special{
public:
    void specialAct() override;
    bool checkIfRun(GameMap &m) override;
    Flag(int id, size_t coord);
    ~Flag() override = default;
    size_t get_coord();
private:
    const size_t coord;
};

#endif //ATHLETES_SPECIAL_H
