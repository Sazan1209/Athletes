//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPOBJECT_H
#define ATHLETES_MAPOBJECT_H

#include <vector>

#include "Object.h"

class GameMap;
class MapMaster;
class MoveState;

class MapObject : virtual public Object {
 public:
  virtual bool move(MapMaster& master, MoveState& state, int dir) = 0;
  virtual void place(GameMap& map, int coord) = 0;
  virtual void displace(GameMap& map, int coord) = 0;
  ~MapObject() override = default;
};

#endif  // ATHLETES_MAPOBJECT_H
