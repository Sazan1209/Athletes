//
// Created by mikhail on 06.04.2022.
//

#include "Block.h"
#include "AnimationSetter.h"
#include "enums.h"
#include "globals.h"

using namespace dirEnum;
using namespace moveTypeEnum;
using namespace Globals;

std::vector<sf::Sprite> &Block::get_sprites() { return body; }

void Block::nextAnimationFrame() {
    if (moveFrameCount){
        body[0].move(moveOffset);
        moveFrameCount--;
    }
}

void Block::setAnimation(AnimationSetter *setter) {
    if (setter->isMoving(id)){
        switch (setter->getMoveDir()) {
            case UP :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, -tileHeight / 3));
                break;
            }
            case RIGHT :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(tileWidth / 3, 0));
                break;
            }
            case DOWN :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(0, tileHeight / 3));
                break;
            }
            case LEFT :{
                moveOffset = static_cast<sf::Vector2f>(sf::Vector2i(tileWidth / 3, 0));
                break;
            }
        }
        moveFrameCount = 3;
    }
}

Block::Block(int id, int mapWidth) : Object(id), Single(id, mapWidth, {SIMPLE, SIMPLE, SIMPLE, SIMPLE}) {}
