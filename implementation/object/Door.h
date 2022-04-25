//
// Created by mikhail on 24.04.22.
//

#ifndef ATHLETES_DOOR_H
#define ATHLETES_DOOR_H

#include "AnimatedObject.h"
#include "Special.h"
#include "MapObject.h"

class DoorFactory;

class Door : public Special, public AnimatedObject, public MapObject{
public:
    bool specialAct(MapMaster &master) override;
    void next_animation_frame() override;
    int set_animation(AnimationSetter &setter) override;
    void render(sf::RenderWindow &window) override;
    bool move(MapMaster &master, MoveState &state, int dir) override;
    void place(GameMap &m, int coord) override;
    void displace(GameMap &m, int coord) override;
    ~Door() override = default;
    explicit Door(int id);
private:
    sf::Sprite button;
    sf::Sprite body;
    int buttonCoord, doorCoord;
    sf::Vector2f moveOffset;
    int animFrames = 0;
    bool locked = true;
    friend DoorFactory;
};


#endif //ATHLETES_DOOR_H
