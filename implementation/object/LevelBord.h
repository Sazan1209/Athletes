//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_LEVELBORD_H
#define ATHLETES_LEVELBORD_H

#include "MapObject.h"
#include "GraphicObject.h"

class LevelBordFactory;

class LevelBord : public MapObject, public GraphicObject{

public:
    bool move(MapMaster &master, MoveState &state, int dir) override;
    void place(GameMap &m, int coord) override;
    //Not actually supposed to be called
    void displace(GameMap &m, int coord) override;
    void render(sf::RenderWindow &window) override;

    LevelBord();
    ~LevelBord() override = default;

private:
    enum tileNames{
        B_TILE,
        O_TILE,
        I_TILE,
        L_TILE = 6,
        II_TILE = 10,
        C_TILE = 12
    };

    std::vector<sf::Sprite> sprites;
    std::vector<int> absTileCoord;

    friend LevelBordFactory;
};


#endif //ATHLETES_LEVELBORD_H
