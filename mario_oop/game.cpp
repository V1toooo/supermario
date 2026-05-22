#include <cstdlib>
#include <windows.h>

#include "game.hpp"

Game::Game() {
    level = 1;
    maxLevel = 3;
    score = 0;
}

void Game::run() {
    createLevel(level);

    while (GetKeyState(VK_ESCAPE) >= 0) {
        Show::clearMap(map);

        if (!mario.isFlying && GetKeyState(VK_SPACE) < 0) {
            mario.vertSpeed = -1.0f;
        }

        if (GetKeyState('A') < 0) {
            scrollMap(1.0f);
        }

        if (GetKeyState('D') < 0) {
            scrollMap(-1.0f);
        }

        if (mario.y > Show::MAP_HEIGHT) {
            playerDead();
        }

        moveObjectVertically(mario);
        handleMarioCollision();

        for (int i = 0; i < (int)levelData.moving.size(); i++) {
            moveObjectVertically(levelData.moving[i]);
            moveObjectHorizontally(levelData.moving[i]);

            if (levelData.moving[i].y > Show::MAP_HEIGHT) {
                levelData.deleteMoving(i);
                i--;
                continue;
            }

            Show::putObjectOnMap(map, levelData.moving[i]);
        }

        for (int i = 0; i < (int)levelData.bricks.size(); i++) {
            Show::putObjectOnMap(map, levelData.bricks[i]);
        }

        Show::putObjectOnMap(map, mario);
        Show::putScoreOnMap(map, score);

        Show::setCursor(0, 0);
        Show::showMap(map);

        Sleep(10);
    }
}

void Game::createLevel(int levelNumber) {
    system("color 9F");
    level = levelNumber;
    levelData.create(level, mario, score, maxLevel);
}

void Game::playerDead() {
    system("color 4F");
    Sleep(500);
    createLevel(level);
}

void Game::scrollMap(float dx) {
    mario.x -= dx;

    for (int i = 0; i < (int)levelData.bricks.size(); i++) {
        if (mario.isCollision(levelData.bricks[i])) {
            mario.x += dx;
            return;
        }
    }

    mario.x += dx;

    for (int i = 0; i < (int)levelData.bricks.size(); i++) {
        levelData.bricks[i].x += dx;
    }

    for (int i = 0; i < (int)levelData.moving.size(); i++) {
        levelData.moving[i].x += dx;
    }
}

void Game::moveObjectVertically(Object &obj) {
    obj.isFlying = true;
    obj.vertSpeed += 0.05f;
    obj.y += obj.vertSpeed;

    for (int i = 0; i < (int)levelData.bricks.size(); i++) {
        if (!obj.isCollision(levelData.bricks[i])) {
            continue;
        }

        if (obj.vertSpeed > 0) {
            obj.isFlying = false;
        }

        if (levelData.bricks[i].type == '?' && obj.vertSpeed < 0 && &obj == &mario) {
            levelData.bricks[i].type = '-';
            levelData.addCoin(levelData.bricks[i].x, levelData.bricks[i].y - 3);
        }

        obj.y -= obj.vertSpeed;
        obj.vertSpeed = 0.0f;

        if (levelData.bricks[i].type == '+') {
            level++;

            if (level > maxLevel) {
                level = 1;
            }

            system("color 2F");
            Sleep(500);
            createLevel(level);
        }

        break;
    }
}

void Game::moveObjectHorizontally(Object &obj) {
    obj.x += obj.horizSpeed;

    for (int i = 0; i < (int)levelData.bricks.size(); i++) {
        if (obj.isCollision(levelData.bricks[i])) {
            obj.x -= obj.horizSpeed;
            obj.horizSpeed = -obj.horizSpeed;
            return;
        }
    }

    if (obj.type == 'o') {
        Object temp = obj;
        moveObjectVertically(temp);

        if (temp.isFlying) {
            obj.x -= obj.horizSpeed;
            obj.horizSpeed = -obj.horizSpeed;
        }
    }
}

void Game::handleMarioCollision() {
    for (int i = 0; i < (int)levelData.moving.size(); i++) {
        if (!mario.isCollision(levelData.moving[i])) {
            continue;
        }

        if (levelData.moving[i].type == 'o') {
            bool stomped = mario.isFlying &&
                mario.vertSpeed > 0 &&
                mario.y + mario.height < levelData.moving[i].y + levelData.moving[i].height * 0.5f;

            if (stomped) {
                score += 50;
                levelData.deleteMoving(i);
                i--;
            } else {
                playerDead();
            }

            continue;
        }

        if (levelData.moving[i].type == '$') {
            score += 100;
            levelData.deleteMoving(i);
            i--;
        }
    }
}