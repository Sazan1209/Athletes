//
// Created by mikhail on 18.03.2022.
//
#include "gameplay/GameMap.h"
#include "gameplay/MapMaster.h"
#include "gameplay/GameMap.h"
#include "gameplay/MapObject.h"

size_t n, m;

void printMap(GameMap &map){
    for (size_t i = 0; i < n; i ++){
        for (size_t j = 0; j < m; j ++){
            printf("%d", map.getId(i * m + j));
        }
        printf("\n");
    }
}

int main(){
    printf("Hello, World!");
}