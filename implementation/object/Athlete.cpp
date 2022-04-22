//
// Created by mikhail on 04.04.2022.
//

#include "Athlete.h"
#include "Control.h"
#include "AnimationSetter.h"
#include "Message.h"
#include "globals.h"
#include "MoveState.h"
#include "enums.h"
#include "MapMaster.h"
#include "Interface.h"

using namespace commTypeEnum;
using namespace dirEnum;
using namespace sf;
using namespace athleteEnums;
using namespace Globals;

std::vector<sf::Texture> *Athlete::tileSet = nullptr;

bool Athlete::click(sf::Event event, Interface &interface) {
    auto hitBox = Rect<int>(static_cast<Vector2i>(graphCoord), {tileWidth, tileHeight});
    if (hitBox.contains(event.mouseButton.x, event.mouseButton.y)){
        if (!interface.shift_is_pressed())
            interface.send_message({CLEAR_ATH, {}});
        interface.send_message({ADD_ATH, {id}});
    }
    return false;
}

void Athlete::next_animation_frame() {
    auto curr = currAnimationSpec[BODY];
    if (curr == nullptr || *curr == END)
        currAnimationSpec[BODY] = nullptr;
    else{
        if (*curr != PASS){
            move_sprites(*curr - MOVE);
        }
        currAnimationSpec[BODY] ++;
    }

    for (int i = 1; i < 4; i ++){
        curr = currAnimationSpec[i];
        if (curr == nullptr || *curr == END)
            currAnimationSpec[i] = nullptr;
        else{
            if (*curr != PASS){
                sprites[i].setTexture((*tileSet)[*curr]) ;
            }
            currAnimationSpec[i] ++;
        }
    }

}

void Athlete::move_sprites(int moveDir) {
    sf::Vector2i moveOffset{};
    if (moveDir == UP) moveOffset = {0, -Globals::tileHeight / 3};
    else if (moveDir == RIGHT) moveOffset = {Globals::tileWidth / 3, 0};
    else if (moveDir == DOWN) moveOffset = {0, Globals::tileHeight / 3};
    else if (moveDir == LEFT) moveOffset = {-Globals::tileWidth / 3, 0};
    sf::Vector2f fMoveOffset = static_cast<sf::Vector2f>(moveOffset);
    for (auto &curr : sprites){
        curr.move(fMoveOffset);
    }
    graphCoord += fMoveOffset;
}

int Athlete::set_animation(AnimationSetter &setter) {
    auto moveDir = setter.getMoveDir();
    auto coord = setter.getCoord(id);
    if (setter.isMoving(id)){
        currAnimationSpec[BODY] = animationSpec[MOVE_U + moveDir];
        if (moveDir == RIGHT){
            currAnimationSpec[LEGS] = animationSpec[WALK_R];
            if (setter.getId(coord + setter.step[RIGHT])){
                currAnimationSpec[R_HAND] = animationSpec[PUSH_R_A];
            }
        } else if (moveDir == LEFT){
            currAnimationSpec[LEGS] = animationSpec[WALK_L];
            if (setter.getId(coord + setter.step[LEFT])){
                currAnimationSpec[L_HAND] = animationSpec[PUSH_L_A];
            }
        }
        return 4;
    }
    if (moveDir == MIDDLE){
        if (setter.getId(coord + setter.step[UP]) > 1){
            sprites[L_HAND].setTexture((*tileSet)[L_RAISED]);
            sprites[R_HAND].setTexture((*tileSet)[R_RAISED]);
            return 0;
        }
        if (setter.getId(coord + setter.step[UP] + setter.step[RIGHT]) > 1)
            sprites[R_HAND].setTexture((*tileSet)[R_RAISED]);
        else
            sprites[R_HAND].setTexture((*tileSet)[R_LOWERED]);

        if (setter.getId(coord + setter.step[UP] + setter.step[LEFT]) > 1)
            sprites[L_HAND].setTexture((*tileSet)[L_RAISED]);
        else
            sprites[L_HAND].setTexture((*tileSet)[L_LOWERED]);
        return 0;
    }
    if (moveDir == UP){
        if (setter.isMoving(setter.getId(coord + setter.step[RIGHT]))){
            currAnimationSpec[R_HAND] = animationSpec[R_RAISE_A];
        }
        if (setter.isMoving(setter.getId(coord + setter.step[LEFT]))){
            currAnimationSpec[L_HAND] = animationSpec[L_RAISE_A];
        }
        return 4;
    }
    return 0;
}

Athlete::Athlete(int id) : Object(id), Single(id) { }

bool Athlete::move_ath_down(MapMaster &master, MoveState &state) {
    state.add(id);
    auto coord = master.getCoord(id);
    auto &down = master.getByCoord(coord + master.step[DOWN]);
    if (!down.move(master, state, DOWN)){
        state.set_stuck(id);
        return false;
    }
    state.save();
    auto &diag_left = master.getByCoord(coord + master.step[DOWN] + master.step[LEFT]);
    if (diag_left.move(master, state, DOWN)){
        state.merge();
        return true;
    }
    state.discard();
    auto &diag_right = master.getByCoord(coord + master.step[DOWN] + master.step[RIGHT]);
    return diag_right.move(master, state, DOWN);
}

bool Athlete::move(MapMaster &master, MoveState &state, int dir) {
    if (state.is_stuck(id))
        return false;
    if (state.is_moving(id))
        return true;
    if (dir == DOWN)
        return move_ath_down(master, state);
    return move_simple(master, state, dir);
}

void Athlete::render(sf::RenderWindow &window) {
    for (auto &sprite : sprites)
        window.draw(sprite);
}