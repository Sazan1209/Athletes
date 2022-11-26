//
// Created by mikhail on 12.03.2022.
//

#include "MapMaster.h"

#include <bitset>

#include "Control.h"
#include "GraphicLogic.h"
#include "MapObject.h"
#include "MoveState.h"
#include "Special.h"
#include "enums.h"

using namespace dirEnum;
using std::bitset;
using std::vector;

void MapMaster::move(const vector<int>& ids, int direction) {
  MoveState state;
  for (auto currId : ids) {
    state.save();
    if (getById(currId).move(*this, state, direction))
      state.merge();
    else
      state.discard();
  }

  auto& moveIds = state.getIds();
  if (moveIds.empty()) return;
  for (auto currId : moveIds) {
    change_coord(currId, step[direction]);
  }
  Message message{commTypeEnum::MOVE_EVENT, {direction}};
  message.data.insert(message.data.end(), moveIds.begin(), moveIds.end());
  send_message(message);
  check_special();
  if (didWin) {
    return;
  }
  move(objectIds, DOWN);
}

void MapMaster::check_special() {
  Message message({commTypeEnum::SPECIAL_EVENT, {}});
  for (Special* object : specialList) {
    if (object->special_act(*this)) {
      message.data.push_back(object->id);
    }
    if (didWin) return;
  }
  if (!message.data.empty()) {
    send_message(message);
  }
}

void MapMaster::place_object(MapObject* curr, int coord) {
  place(curr, coord);
  objectIds.push_back(curr->id);
}

void MapMaster::place_special(Special* curr) { specialList.push_back(curr); }

void MapMaster::set_links(GraphicLogic* graphicLogic1, Control* control1) {
  graphicLogic = graphicLogic1;
  control = control1;
}

MapMaster::MapMaster(int n, int m) : GameMap(n, m) {}

void MapMaster::send_message(const Message& message) {
  graphicLogic->add_event(message);
}

void MapMaster::win(int flagId) {
  send_message({commTypeEnum::SPECIAL_EVENT, {flagId}});
  send_message({commTypeEnum::WIN, {}});
  control->add_message({commTypeEnum::WIN, {}});
  didWin = true;
}
