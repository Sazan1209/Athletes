//
// Created by mikhail on 06.04.2022.
//

#ifndef ATHLETES_FLAG_H
#define ATHLETES_FLAG_H

#include <bitset>
#include "Special.h"
#include "AnimatedObject.h"
#include "globals.h"

class FlagFactory;

class Flag : public virtual Special, public virtual AnimatedObject{
public:
    bool specialAct(MapMaster &master) override;
    void render(sf::RenderWindow &window) override;
    void next_animation_frame() override;
    int set_animation(AnimationSetter &setter) override;
    explicit Flag(int id);
    ~Flag() override = default;

private:
    sf::Sprite body;
    sf::Sprite victoryScreen;
    std::bitset<Globals::maxObjCount> selectable;
    int coord;
    bool displayVictoryScreen = false;
    friend FlagFactory;
};


#endif //ATHLETES_FLAG_H
