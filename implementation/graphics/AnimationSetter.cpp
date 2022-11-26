//
// Created by mikhail on 04.04.2022.
//

#include "AnimationSetter.h"

#include "AnimatedObject.h"
#include "GameMap.h"
#include "enums.h"

using namespace commTypeEnum;
using namespace dirEnum;

int AnimationSetter::set_move_animation(int direction,
                                        const std::vector<int>& ids) {
  currDirection = direction;
  for (auto currId : ids) {
    animatedObjects[currId].second = true;
  }
  auto animFrames = set_animation(ids);
  change_coord(ids, step[direction]);
  for (auto currId : ids) {
    animatedObjects[currId].second = false;
  }
  currDirection = MIDDLE;
  return animFrames;
}

bool AnimationSetter::is_moving(int id) {
  return (animatedObjects.find(id) != animatedObjects.end()) &&
         animatedObjects[id].second;
}

int AnimationSetter::get_move_direction() { return currDirection; }

AnimationSetter::AnimationSetter(int n, int m) : GameMap(n, m) {}

void AnimationSetter::add_animated_object(AnimatedObject* object,
                                          bool alwaysSet1) {
  animatedObjects[object->id] = {object, false};
  if (alwaysSet1) {
    alwaysSet.push_back(object->id);
  }
}

void AnimationSetter::add_object(MapObject* object, int coord) {
  place(object, coord);
}

int AnimationSetter::set_special_animation(const std::vector<int>& ids) {
  return set_animation(ids);
}

int AnimationSetter::set_animation(const std::vector<int>& ids) {
  int frames = 0;
  for (auto currId : ids)
    frames = std::max(frames,
                      animatedObjects.at(currId).first->set_animation(*this));
  for (auto currId : alwaysSet) {
    if (!animatedObjects.at(currId).second)
      frames = std::max(frames,
                        animatedObjects.at(currId).first->set_animation(*this));
  }
  return frames;
}

void AnimationSetter::set_still_animation() { set_animation({}); }
