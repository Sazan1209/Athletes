//
// Created by mikhail on 20.03.2022.
//

#ifndef ATHLETES_LEVELTECHLOADER_H
#define ATHLETES_LEVELTECHLOADER_H

#include <fstream>
#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"

class LevelTechLoader {
    int read(std::istream &file);
    Single *load_single(std::istream &file);
    Wonky *load_wonky(std::istream &file);
    LevelBord *load_level_bord(std::istream &file);
    Flag *load_flag(std::istream &file);
public:
    MapMaster *load_level(const char *fileName);
};


#endif //ATHLETES_LEVELTECHLOADER_H
