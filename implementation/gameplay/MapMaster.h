//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_MAPMASTER_H
#define ATHLETES_MAPMASTER_H

#include <bitset>
#include <queue>

#include "GameMap.h"

class Control;
class Special;
class Message;
class GraphicLogic;

class MapMaster : public GameMap {
 public:
  void move(const std::vector<int>& athleteId, int direction);
  void win(int flagId);

  void place_object(MapObject* curr, int coord);
  void place_special(Special* curr);
  void set_links(GraphicLogic* graphicLogic, Control* control);

  MapMaster(int n, int m);
  ~MapMaster() override = default;

 private:
  void check_special();
  void send_message(const Message& message);

  bool didWin = false;
  std::vector<int> objectIds;
  std::vector<Special*> specialList;

  GraphicLogic* graphicLogic = nullptr;
  Control* control = nullptr;
};

#endif  // ATHLETES_MAPMASTER_H
