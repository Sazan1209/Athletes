//
// Created by mikhail on 04.04.2022.
//

#ifndef ATHLETES_ANIMATIONSETTER_H
#define ATHLETES_ANIMATIONSETTER_H

#include <unordered_map>
#include <vector>

#include "GameMap.h"
#include "enums.h"

class AnimatedObject;

class AnimationSetter : public GameMap {
 public:
  void set_still_animation();
  int set_move_animation(int direction, const std::vector<int>& ids);
  int set_special_animation(const std::vector<int>& ids);
  bool is_moving(int id);
  int get_move_direction();
  AnimationSetter(int n, int m);
  ~AnimationSetter() override = default;
  void add_animated_object(AnimatedObject* object, bool alwaysSet = false);
  void add_object(MapObject* object, int coord);

 private:
  int set_animation(const std::vector<int>& ids);
  std::unordered_map<int, std::pair<AnimatedObject*, bool>> animatedObjects{};
  std::vector<int> alwaysSet;
  int currDirection = dirEnum::MIDDLE;
};

#endif  // ATHLETES_ANIMATIONSETTER_H
