//
// Created by mikhail on 12.03.2022.
//

#ifndef ATHLETES_SPECIAL_H
#define ATHLETES_SPECIAL_H

#include "Object.h"
class MapMaster;

class Special : virtual public Object {
 public:
  virtual bool special_act(MapMaster& master) = 0;
  ~Special() override = default;
};

#endif  // ATHLETES_SPECIAL_H
