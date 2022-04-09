//
// Created by mikhail on 04.04.2022.
//

#include "Athlete.h"
#include "Control.h"
#include "AnimationSetter.h"
#include "Message.h"
#include "globals.h"

#include "enums.h"
using namespace commTypeEnum;
using namespace dirEnum;
using namespace moveTypeEnum;
using namespace athleteEnums;

bool Athlete::mouseover(sf::Event) { return false; }

bool Athlete::click(sf::Event event, bool shift) {
    if (event.mouseButton.button != sf::Mouse::Left) return false;
    if (hitBox.getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)){
        if (!shift) control->add_message({CLEAR_ATH, {}});
        control->add_message({ADD_ATH, {id}});
        //todo highlight athlete
    }
    return false;
}


std::vector<sf::Sprite> &Athlete::get_sprites() { return sprites; }

void Athlete::nextAnimationFrame() {
    auto curr = currAnimationSpec[BODY];
    if (curr == nullptr || *curr == END)
        currAnimationSpec[BODY] = nullptr;
    else{
        if (*curr != PASS){
            move(*curr - MOVE);
        }
        currAnimationSpec[BODY] ++;
    }

    for (int i = 1; i < 4; i ++){
        curr = currAnimationSpec[i];
        if (curr == nullptr || *curr == END)
            currAnimationSpec[i] = nullptr;
        else{
            if (*curr != PASS){
                sprites[i] = tileSet[*curr];
                sprites[i].move(graphCoord);
            }
            curr ++;
        }
    }

}

void Athlete::move(int moveDir) {
    sf::Vector2i moveOffset{};
    if (moveDir == UP) moveOffset = {0, -Globals::tileHeight / 3};
    else if (moveDir == RIGHT) moveOffset = {Globals::tileWidth / 3, 0};
    else if (moveDir == DOWN) moveOffset = {0, Globals::tileHeight / 3};
    else if (moveDir == LEFT) moveOffset = {-Globals::tileWidth / 3, 0};
    sf::Vector2f fMoveOffset = static_cast<sf::Vector2f>(moveOffset);
    for (auto &curr : sprites){
        curr.move(fMoveOffset);
    }
    hitBox.move(fMoveOffset);
    graphCoord += fMoveOffset;
}

void Athlete::setAnimation(AnimationSetter *setter) {
    //size_t coord = setter->getCoord(id);
    //const int *step = setter->step;
    if (setter->isMoving(id)){
        currAnimationSpec[BODY] = animationSpec[MOVE_U + setter->getMoveDir()];
    }
}

Athlete::Athlete(int id, int mapWidth) :
Object(id), Single(id, mapWidth, {SIMPLE, SIMPLE, ATHLETE_DOWN, SIMPLE}) { }
