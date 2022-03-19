//
// Created by mikhail on 18.03.2022.
//
#include "gameplay/GameMap.h"
#include "gameplay/MapMaster.h"
#include "gameplay/GameMap.h"
#include "gameplay/MapObject.h"
#include "gameplay/Special.h"

size_t n = 7, m = 11;
size_t flag_coord;

int c(int x, int y){return y * m + x;}

void printMap(GameMap &map){
    for (size_t i = 1; i < n; i ++){
        for (size_t j = 1; j < m - 1; j ++){
            if (c(j, i) == flag_coord && map.getId(c(j, i)) == 0){
                printf("P");
                continue;
            }
            printf("%c", ".B12N"[map.getId(c(j, i))]);
        }
        printf("\n");
    }
}


int main(){
    MapMaster mapMaster(n, m);
    GameMap &gameMap = mapMaster.m;

    vector<int> lBord;
    for (int  i = 0; i < m; i++) {
        lBord.push_back(c(i, 0));
        lBord.push_back(c(i, n - 1));
    }
    for (int i = 1; i < n - 1; i ++) {
        lBord.push_back(c(0, i));
        lBord.push_back(c(m - 1, i));
    }
    for (auto i : {c(1, 2), c(2, 2), c(3, 2), c(1, 5), c(2, 5), c(3, 5),
                   c(7, 5), c(8, 5), c(9, 4)}){
        lBord.push_back(i);
    }

    auto lBordObj = new levelBord(lBord);

    int athDirMoveType[4] = {ATHLETE_UP, SIMPLE, ATHLETE_DOWN, SIMPLE};
    auto ath1 = new Single(2, m, athDirMoveType);
    ath1 ->isSelectable = true;
    auto ath2 = new Single(3, m, athDirMoveType);
    ath2 ->isSelectable = true;

    int blockDirMoveType[4] = {SIMPLE, SIMPLE, SIMPLE, SIMPLE};
    auto block = new Single(4, m, blockDirMoveType);

    flag_coord = c(9, 3);
    auto flag = new Flag(3, flag_coord);

    mapMaster.placeObj(*block, c(3, 1));
    mapMaster.placeObj(*ath1, c(2, 1));
    mapMaster.placeObj(*ath2, c(2, 4));
    mapMaster.placeObj(*lBordObj, -1u);
    mapMaster.placeSpec(flag);

    printf("Control with wasd\n"
           "r - for restart\n"
           "c - for choosing athletes (list the numbers of the athletes, ending with 0)\n"
           "P is the goal, N is a movable block, B is the level border, 1, 2 are athletes\n");

    char inp = '\0';
    vector<int> ids = {};
    while (inp != 'z'){
        switch (inp) {
            case 'w': mapMaster.move(ids, UP);
                break;
            case 'd': mapMaster.move(ids, RIGHT);
                break;
            case 's': mapMaster.move(ids, DOWN);
                break;
            case 'a': mapMaster.move(ids, LEFT);
                break;
            case 'c':{
                ids = {};
                int curr;
                while (true){
                    scanf("%d", &curr);
                    if (curr == 0) break;
                    ids.push_back(curr + 1);
                }
                break;
            }
            case 'r':{
                ath1->displace(gameMap);
                ath2->displace(gameMap);
                block->displace(gameMap);
                ath1->place(gameMap, c(2, 1));
                ath2->place(gameMap, c(2, 4));
                block->place(gameMap, c(3, 1));
            }
            default:
                break;
        }
        if (mapMaster.didWin){
            printf("A winner is you!\n");
            break;
        }
        if (!std::isspace(inp))
            printMap(gameMap);
        scanf("%c", &inp);
    }
}