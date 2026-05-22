#pragma once

#include <vector>

#include "mario.hpp"
#include "object.hpp"

class Level {
public:
    std::vector<Object> bricks;
    std::vector<Object> moving;

    void create(int levelNumber, Mario &mario, int &score, int &maxLevel);

    void addBrick(float x, float y, float width, float height, char type);
    void addEnemy(float x, float y);
    void addCoin(float x, float y);
    void deleteMoving(int index);
};