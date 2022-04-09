//
// Created by mikhail on 06.04.2022.
//

#ifndef ATHLETES_FLAG_H
#define ATHLETES_FLAG_H

#include <bitset>
#include "Special.h"
#include "GraphicObject.h"
#include "globals.h"

class FlagFactory;

class Flag : public virtual Special, public virtual GraphicObject{
public:
    int getSpecialType() override;
    void specialAct() override;
    bool checkIfRun(GameMap &m) override;
    std::vector<sf::Sprite> &get_sprites() override;
    explicit Flag(int id);
    ~Flag() = default;

private:
    std::vector<sf::Sprite> body;
    std::bitset<Globals::maxObjCount> selectable;
    size_t coord;
    friend FlagFactory;
};


#endif //ATHLETES_FLAG_H
