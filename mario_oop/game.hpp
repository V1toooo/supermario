#pragma once

#include "level.hpp"
#include "mario.hpp"
#include "show.hpp"

class Game {
public:
    Game();

    void run();

private:
    char map[Show::MAP_HEIGHT][Show::MAP_WIDTH + 1];

    Mario mario;
    Level levelData;

    int level;
    int maxLevel;
    int score;

    void createLevel(int levelNumber);
    void playerDead();

    void scrollMap(float dx);
    void moveObjectVertically(Object &obj);
    void moveObjectHorizontally(Object &obj);
    void handleMarioCollision();
};