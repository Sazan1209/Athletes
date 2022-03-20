//
// Created by mikhail on 20.03.2022.
//

#ifndef ATHLETES_LEVELCREATOR_H
#define ATHLETES_LEVELCREATOR_H

#include "MapObject.h"
#include "Special.h"
#include <fstream>



class LevelCreator {
    std::ofstream level;
    void write(int curr);
    void write_map_object(MapObject &mapObject);

public:
    explicit LevelCreator(const char *fileName);
    void begin_level(int n, int m);
    void write_single(Single &single);
    void write_wonky(Wonky &wonky);
    void write_level_bord(LevelBord &levelBord);
    void write_flag(Flag &flag);
};


#endif //ATHLETES_LEVELCREATOR_H
