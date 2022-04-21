//
// Created by mikhail on 12.03.2022.
//

#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"
#include <bitset>
#include "enums.h"
#include "GraphicLogic.h"
#include "Control.h"
#include "MoveState.h"

using namespace dirEnum;
using std::bitset;
using std::vector;

void MapMaster::move(const vector<int> &ids, int dir) {
    MoveState state;
    for (auto currId: ids) {
        state.save();
        if (getById(currId).move(*this, state, dir))
            state.merge();
        else
            state.discard();
    }

    auto &moveIds = state.getIds();
    if (moveIds.empty())
        return;
    for (auto currId: moveIds) {
        change_coord(currId, step[dir]);
    }
    Message message{commTypeEnum::MOVE_EVENT, {dir}};
    message.data.insert(message.data.end(), moveIds.begin(), moveIds.end());
    send_message(message);
    check_special();
    if (didWin)
        return;
    move(objIds, DOWN);
}

void MapMaster::check_special() {
    Message message({commTypeEnum::SPECIAL_EVENT, {}});
    for (Special *obj : specList){
        if (obj->specialAct(*this)){
            message.data.push_back(obj->id);
        }
        if (didWin)
            return;
    }
    if (!message.data.empty()) {
        send_message(message);
    }
}

void MapMaster::place_obj(MapObject *curr, int coord) {
    place(curr, coord);
    objIds.push_back(curr->id);
}

void MapMaster::place_spec(Special *curr) {specList.push_back(curr);}

void MapMaster::set_links(GraphicLogic *gcLogic, Control *contr){
    graphicLogic = gcLogic;
    control = contr;
}

MapMaster::MapMaster(int n, int m) : GameMap(n, m){ }

void MapMaster::send_message(const Message &message) {
    graphicLogic->add_event(message);
}

void MapMaster::win(int flagId) {
    send_message({commTypeEnum::SPECIAL_EVENT, {flagId}});
    send_message({commTypeEnum::WIN, {}});
    control->add_message({commTypeEnum::WIN, {}});
    didWin = true;
}
