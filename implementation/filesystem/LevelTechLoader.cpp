//
// Created by mikhail on 20.03.2022.
//

#include "LevelTechLoader.h"
#include "filesEnum.h"

MapMaster *LevelTechLoader::load_level(const char *fileName) {
    std::fstream file(fileName, std::ios::in | std::ios::binary);
    size_t n = read(file);
    size_t m = read(file);
    auto mapMaster = new MapMaster(n, m);
    while (!file.eof()){
        MapObject *obj = nullptr;
        Special *spec = nullptr;
        int type = read(file);
        switch (type) {
            case ATHLETE: obj = load_single(file);
                          obj -> isSelectable = true;
                          break;
            case BLOCK:   obj = load_single(file);
                          break;
            case WONKY:   obj = load_wonky(file);
                          break;
            case LEVEL_BORD: obj = load_level_bord(file);
                          break;
            case FLAG:    spec = load_flag(file);
            default: break;
        }
        if (obj != nullptr)
            mapMaster->place_obj(obj, obj -> coord);
        if (spec != nullptr)
            mapMaster->place_spec(spec);
    }
    file.close();
    return mapMaster;
}

int LevelTechLoader::read(std::istream &file) {
    char inp[4] = "";
    file.read(inp, 4);
    return *reinterpret_cast<int *>(inp);
}

Single *LevelTechLoader::load_single(std::istream &file) {
    int id = read(file);
    int coord = read(file);
    int m = read(file);
    int dirMoveType[4];
    for (int i = 0; i < 4; i ++)
        dirMoveType[i] = read(file);
    auto single = new Single(id, m, dirMoveType);
    single -> coord = coord;
    return single;
}

Wonky *LevelTechLoader::load_wonky(std::istream &file) {
    int id = read(file);
    int coord = read(file);
    vector<int> dirOffsets[4];
    for (auto &curr : dirOffsets) {
        int size = read(file);
        for (int i = 0; i < size; i++) {
            curr.push_back(read(file));
        }
    }
    int dirMoveType[4];
    for (auto &curr : dirMoveType)
        curr = read(file);
    int size = read(file);
    vector<int> bordOffset(size);
    for (auto &curr : bordOffset)
        curr = read(file);

    auto wonky = new Wonky(id, dirOffsets, dirMoveType, bordOffset);
    wonky -> coord = coord;
    return wonky;
}

LevelBord *LevelTechLoader::load_level_bord(std::istream &file) {
    int size = read(file);
    vector<int> bordAbsolute(size);
    for (auto &curr : bordAbsolute)
        curr = read(file);
    auto levelBord = new LevelBord(bordAbsolute);
    return levelBord;
}

Flag *LevelTechLoader::load_flag(std::istream &file) {
    int id = read(file);
    int specialType = read(file);
    int coord = read(file);
    auto flag = new Flag(id, coord);
    return flag;
}



