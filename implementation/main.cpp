//
// Created by mikhail on 18.03.2022.
//
#include "GameMap.h"
#include "MapMaster.h"
#include "MapObject.h"
#include "Special.h"
#include "LevelTechLoader.h"
#include "enums.h"

size_t n = 7, m = 11;
size_t flag_coord = 0;



int c(int x, int y) { return y * m + x; }

void printMap(GameMap &map) {
    for (size_t i = 1; i < n; i++) {
        for (size_t j = 1; j < m - 1; j++) {
            if (c(j, i) == flag_coord && map.getId(c(j, i)) == 0) {
                printf("P");
                continue;
            }
            printf("%c", ".B12N"[map.getId(c(j, i))]);
        }
        printf("\n");
    }
}


int main() {
    LevelTechLoader levelTechLoader;
    MapMaster *mapMaster = levelTechLoader.load_level("../files/Level1.bin");
    GameMap &gameMap = mapMaster->m;
    flag_coord = c(9, 3);

    printf("Control with wasd\n"
           "r - for restart, z - for exit\n"
           "c - for choosing athletes (list the numbers of the athletes, ending with 0)\n"
           "P is the goal, N is a movable block, B is the level border, 1, 2 are athletes\n");

    char inp = '\0';
    vector<int> ids = {};
    while (inp != 'z') {
        switch (inp) {
            case 'w':
                mapMaster->move(ids, UP);
                break;
            case 'd':
                mapMaster->move(ids, RIGHT);
                break;
            case 's':
                mapMaster->move(ids, DOWN);
                break;
            case 'a':
                mapMaster->move(ids, LEFT);
                break;
            case 'c': {
                ids = {};
                int curr;
                while (true) {
                    scanf("%d", &curr);
                    if (curr == 0) break;
                    ids.push_back(curr + 1);
                }
                break;
            }
            case 'r': {
                delete mapMaster;
                mapMaster = levelTechLoader.load_level("../files/Level1.bin");
            }
            default:
                break;
        }
        if (mapMaster->didWin) {
            printf("A winner is you!\n");
            break;
        }
        if (!std::isspace(inp))
            printMap(gameMap);
        scanf("%c", &inp);
    }
}