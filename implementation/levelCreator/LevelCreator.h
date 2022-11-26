//
// Created by mikhail on 20.03.2022.
//

#ifndef ATHLETES_LEVELCREATOR_H
#define ATHLETES_LEVELCREATOR_H

#include <fstream>

class LevelCreator {
 public:
  explicit LevelCreator(const char* fileName, int n, int m);
  void begin_level();
  void write_level_bord(const char* bord);
  void write_ath(int id, int x, int y);
  void write_block(int id, int x, int y);
  void write_flag(int id, int selectable, int x, int y);
  void write_wonky(int id, int x, int y, const char* wonky, int n, int m);
  void write_door(int id, int buttonX, int buttonY, int doorX, int doorY,
                  int dir);

 private:
  std::ofstream level;
  void write(int curr);
  static int tile(int coord, const char* bord, int n, int m);
  int n, m;
};

#endif  // ATHLETES_LEVELCREATOR_H
