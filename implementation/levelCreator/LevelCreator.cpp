//
// Created by mikhail on 20.03.2022.
//

#include "LevelCreator.h"
#include "filesEnum.h"
#include "vector"
#include "tuple"
#include "LevelBord.h"

LevelCreator::LevelCreator(const char *fileName, int n, int m) :
level(fileName, std::ios::binary | std::ios::out | std::ios::trunc), m(m), n(n) { }


void LevelCreator::write(int curr) { level.write(reinterpret_cast<char *>(&curr), sizeof(int)); }

void LevelCreator::begin_level() {
    write(n);
    write(m);
}

void LevelCreator::write_level_bord(const char *bord) {
    write(entityTypeEnum::LEVEL_BORD);
    std::vector<std::tuple<int, int, int>> res;
    for (int i = 0; i < n; i ++){
        for (int j = 0; j < m; j ++){
            if (bord[i * m + j] == 'B'){
                res.push_back({j, i, tile(i * m + j, bord, n, m)});
            }
        }
    }
    write(static_cast<int>(res.size()));
    for (auto curr : res){
        int a, b, c;
        std::tie(a, b, c) = curr;
        write(a);
        write(b);
        write(c);
    }
}



int LevelCreator::tile(int coord, const char *bord, int n, int m) {
    bool up = (bord[coord - m] == 'B'), ri = bord[coord + 1]  == 'B',
    dow = bord[coord + m]  == 'B', le = bord[coord - 1] == 'B';
    int sum = up + ri + dow + le;
    if (sum == 0){
        return LevelBord::tileNames::O_TILE;
    }
    if (sum == 4){
        return LevelBord::tileNames::B_TILE;
    }
    if (sum == 3){
        return LevelBord::tileNames::I_TILE + !up * 1 + !ri * 2 + !dow * 3;
    }
    if (sum == 2){
        if (up & dow){
            return LevelBord::tileNames::II_TILE;
        } else if (ri & le){
            return LevelBord::tileNames::II_TILE + 1;
        } else if (up & ri){
            return LevelBord::tileNames::L_TILE;
        } else if (ri & dow){
            return LevelBord::tileNames::L_TILE + 1;
        } else if (dow & le){
            return LevelBord::tileNames::L_TILE + 2;
        } else if (le & up){
            return LevelBord::tileNames::L_TILE + 3;
        }
    }
    if (sum == 1){
        return LevelBord::tileNames::C_TILE + dow + le * 2 + up * 3;
    }
    return 1;
}

void LevelCreator::write_ath(int id, int x, int y) {
    write(entityTypeEnum::ATHLETE);
    write(id);
    write(x);
    write(y);
}

void LevelCreator::write_block(int id, int x, int y) {
    write(entityTypeEnum::BLOCK);
    write(id);
    write(x);
    write(y);
}

void LevelCreator::write_flag(int id, int selectable, int x, int y) {
    write(entityTypeEnum::FLAG);
    write(id);
    write(selectable);
    write(x);
    write(y);

}

void LevelCreator::write_wonky(int id, int x, int y, const char *wonky, int n, int m) {
    write(entityTypeEnum::WONKY);
    std::vector<std::tuple<int, int, int>> res;
    for (int i = 1; i < n - 1; i ++){
        for (int j = 1; j < m - 1; j ++){
            if (wonky[i * m + j] == 'B'){
                res.push_back({j - 1, i - 1, tile(i * m + j, wonky, n, m)});
            }
        }
    }
    write(id);
    write(x);
    write(y);
    write(static_cast<int>(res.size()));
    for (auto curr : res){
        int a, b, c;
        std::tie(a, b, c) = curr;
        write(a);
        write(b);
        write(c);
    }
}

void LevelCreator::write_door(int id, int buttonX, int buttonY, int doorX, int doorY, int dir) {
    write(entityTypeEnum::DOOR);
    write(id);
    write(buttonX);
    write(buttonY);
    write(doorX);
    write(doorY);
    write(dir);
}
