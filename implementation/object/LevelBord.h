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
    std::vector<int> getDirOffsets(int dir) override;
    int getDirMoveType(int dir) override;
    void place(GameMap &m, size_t coord) override;
    //Not actually supposed to be called
    void displace(GameMap &m, size_t coord) override;
    std::vector<sf::Sprite> &get_sprites() override;

    LevelBord();
    ~LevelBord() = default;
    enum tileNames{
        B_TILE,
        O_TILE,
        I_TILE,
        L_TILE = 6,
        II_TILE = 10,
        C_TILE = 12
    };
private:
    std::vector<sf::Sprite> sprites;
    std::vector<int> absTileCoord;
    friend LevelBordFactory;
};


#endif //ATHLETES_LEVELBORD_H
