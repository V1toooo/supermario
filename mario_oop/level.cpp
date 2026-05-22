#include "level.hpp"

void Level::create(int levelNumber, Mario &mario, int &score, int &maxLevel) {
    bricks.clear();
    moving.clear();

    mario.reset();

    score = 0;
    maxLevel = 3;

    if (levelNumber == 1) {
        addBrick(20, 20, 40, 5, '#');
        addBrick(30, 10, 5, 3, '?');
        addBrick(50, 10, 5, 3, '?');
        addBrick(60, 15, 40, 10, '#');
        addBrick(60, 5, 10, 3, '-');
        addBrick(70, 5, 5, 3, '?');
        addBrick(75, 5, 5, 3, '-');
        addBrick(80, 5, 5, 3, '?');
        addBrick(85, 5, 10, 3, '?');
        addBrick(100, 20, 20, 5, '#');
        addBrick(120, 15, 10, 10, '#');
        addBrick(150, 20, 40, 5, '#');
        addBrick(210, 15, 10, 10, '+');

        addEnemy(25, 10);
        addEnemy(80, 10);
    }

    if (levelNumber == 2) {
        addBrick(20, 20, 40, 5, '#');
        addBrick(60, 15, 10, 10, '#');
        addBrick(80, 20, 20, 5, '#');
        addBrick(120, 15, 10, 10, '#');
        addBrick(150, 20, 40, 5, '#');
        addBrick(210, 15, 10, 10, '+');

        addEnemy(25, 10);
        addEnemy(80, 10);
        addEnemy(65, 10);
        addEnemy(120, 10);
        addEnemy(160, 10);
        addEnemy(175, 10);
    }

    if (levelNumber == 3) {
        addBrick(20, 20, 40, 5, '#');
        addBrick(80, 20, 15, 5, '#');
        addBrick(120, 15, 15, 10, '#');
        addBrick(160, 10, 15, 15, '+');

        addEnemy(25, 10);
        addEnemy(50, 10);
        addEnemy(80, 10);
        addEnemy(90, 10);
        addEnemy(120, 10);
        addEnemy(130, 10);
    }
}

void Level::addBrick(float x, float y, float width, float height, char type) {
    bricks.push_back(Object(x, y, width, height, type));
}

void Level::addEnemy(float x, float y) {
    moving.push_back(Object(x, y, 3, 2, 'o'));
}

void Level::addCoin(float x, float y) {
    Object coin(x, y, 3, 2, '$');
    coin.vertSpeed = -0.7f;
    moving.push_back(coin);
}

void Level::deleteMoving(int index) {
    moving[index] = moving.back();
    moving.pop_back();
}