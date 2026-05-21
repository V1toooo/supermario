#include <iostream>
#include <cstring>
#include <cstdlib>
#include <windows.h>
#include <math.h>

const int MAP_WIDTH = 80;
const int MAP_HEIGHT = 25;

struct Object {
    float x, y;
    float width, height;
    float vertSpeed;
    float horizSpeed;
    bool isFlying;
    char type;
};

void initObject(Object *obj, float x, float y, float width, float height, char type) {
    obj->x = x;
    obj->y = y;
    obj->width = width;
    obj->height = height;
    obj->vertSpeed = 0.0f;
    obj->horizSpeed = 0.2f;
    obj->isFlying = false;
    obj->type = type;
}

bool isCollision(const Object &first, const Object &second) {
    return first.x + first.width > second.x &&
        first.x < second.x + second.width &&
        first.y + first.height > second.y &&
        first.y < second.y + second.height;
}

bool isPositionOnMap(int x, int y) {
    return x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT;
}

void clearMap(char map[][MAP_WIDTH + 1]) {
    for (int row = 0; row < MAP_HEIGHT; row++) {
        memset(map[row], ' ', MAP_WIDTH);
        map[row][MAP_WIDTH] = '\0';
    }
}

void showMap(const char map[][MAP_WIDTH + 1]) {
    for (int row = 0; row < MAP_HEIGHT; row++) {
        std::cout << map[row] << '\n';
    }
}

void putObjectOnMap(char map[][MAP_WIDTH + 1], const Object &obj) {
    int x = (int)round(obj.x);
    int y = (int)round(obj.y);
    int width = (int)round(obj.width);
    int height = (int)round(obj.height);

    for (int i = x; i < x + width; i++) {
        for (int j = y; j < y + height; j++) {
            if (isPositionOnMap(i, j)) {
                map[j][i] = obj.type;
            }
        }
    }
}

void putScoreOnMap(char map[][MAP_WIDTH + 1], int score) {
    char text[32];
    sprintf(text, "Score: %d", score);

    int length = (int)strlen(text);
    for (int i = 0; i < length; i++) {
        map[1][i + 5] = text[i];
    }
}

void setCursor(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

Object *addBrick(Object *&bricks, int &brickCount) {
    brickCount++;
    bricks = (Object*)realloc(bricks, sizeof(Object) * brickCount);
    return bricks + brickCount - 1;
}

Object *addMoving(Object *&moving, int &movingCount) {
    movingCount++;
    moving = (Object*)realloc(moving, sizeof(Object) * movingCount);
    return moving + movingCount - 1;
}

void deleteMoving(Object *&moving, int &movingCount, int index) {
    movingCount--;
    moving[index] = moving[movingCount];
    moving = (Object*)realloc(moving, sizeof(Object) * movingCount);
}

void createLevel(Object &mario, Object *&bricks, int &brickCount, Object *&moving,
    int &movingCount, int &level, int &score, int &maxLevel, int targetLevel) {
    system("color 9F");

    brickCount = 0;
    bricks = (Object*)realloc(bricks, 0);

    movingCount = 0;
    moving = (Object*)realloc(moving, 0);

    initObject(&mario, 39, 10, 3, 3, '@');
    score = 0;
    level = targetLevel;
    maxLevel = 3;

    if (targetLevel == 1) {
        initObject(addBrick(bricks, brickCount), 20, 20, 40, 5, '#');
        initObject(addBrick(bricks, brickCount), 30, 10, 5, 3, '?');
        initObject(addBrick(bricks, brickCount), 50, 10, 5, 3, '?');
        initObject(addBrick(bricks, brickCount), 60, 15, 40, 10, '#');
        initObject(addBrick(bricks, brickCount), 60, 5, 10, 3, '-');
        initObject(addBrick(bricks, brickCount), 70, 5, 5, 3, '?');
        initObject(addBrick(bricks, brickCount), 75, 5, 5, 3, '-');
        initObject(addBrick(bricks, brickCount), 80, 5, 5, 3, '?');
        initObject(addBrick(bricks, brickCount), 85, 5, 10, 3, '?');
        initObject(addBrick(bricks, brickCount), 100, 20, 20, 5, '#');
        initObject(addBrick(bricks, brickCount), 120, 15, 10, 10, '#');
        initObject(addBrick(bricks, brickCount), 150, 20, 40, 5, '#');
        initObject(addBrick(bricks, brickCount), 210, 15, 10, 10, '+');

        initObject(addMoving(moving, movingCount), 25, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 80, 10, 3, 2, 'o');
    }

    if (targetLevel == 2) {
        initObject(addBrick(bricks, brickCount), 20, 20, 40, 5, '#');
        initObject(addBrick(bricks, brickCount), 60, 15, 10, 10, '#');
        initObject(addBrick(bricks, brickCount), 80, 20, 20, 5, '#');
        initObject(addBrick(bricks, brickCount), 120, 15, 10, 10, '#');
        initObject(addBrick(bricks, brickCount), 150, 20, 40, 5, '#');
        initObject(addBrick(bricks, brickCount), 210, 15, 10, 10, '+');

        initObject(addMoving(moving, movingCount), 25, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 80, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 65, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 120, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 160, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 175, 10, 3, 2, 'o');
    }

    if (targetLevel == 3) {
        initObject(addBrick(bricks, brickCount), 20, 20, 40, 5, '#');
        initObject(addBrick(bricks, brickCount), 80, 20, 15, 5, '#');
        initObject(addBrick(bricks, brickCount), 120, 15, 15, 10, '#');
        initObject(addBrick(bricks, brickCount), 160, 10, 15, 15, '+');

        initObject(addMoving(moving, movingCount), 25, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 50, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 80, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 90, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 120, 10, 3, 2, 'o');
        initObject(addMoving(moving, movingCount), 130, 10, 3, 2, 'o');
    }
}

void playerDead(Object &mario, Object *&bricks, int &brickCount, Object *&moving,
    int &movingCount, int &level, int &score, int &maxLevel) {
    system("color 4F");
    Sleep(500);
    createLevel(mario, bricks, brickCount, moving, movingCount, level, score, maxLevel, level);
}

void moveObjectVertically(Object &mario, Object *&bricks, int &brickCount,
    Object *&moving, int &movingCount, int &level, int &score, int &maxLevel, Object *obj) {
    obj->isFlying = true;
    obj->vertSpeed += 0.05f;
    obj->y += obj->vertSpeed;

    for (int i = 0; i < brickCount; i++) {
        if (!isCollision(*obj, bricks[i])) {
            continue;
        }

        if (obj->vertSpeed > 0) {
            obj->isFlying = false;
        }

        if (bricks[i].type == '?' && obj->vertSpeed < 0 && obj == &mario) {
            bricks[i].type = '-';
            Object *coin = addMoving(moving, movingCount);
            initObject(coin, bricks[i].x, bricks[i].y - 3, 3, 2, '$');
            coin->vertSpeed = -0.7f;
        }

        obj->y -= obj->vertSpeed;
        obj->vertSpeed = 0.0f;

        if (bricks[i].type == '+') {
            level++;
            if (level > maxLevel) {
                level = 1;
            }

            system("color 2F");
            Sleep(500);
            createLevel(mario, bricks, brickCount, moving, movingCount, level, score, maxLevel, level);
        }

        break;
    }
}

void scrollMap(Object &mario, Object *bricks, int brickCount,
    Object *moving, int movingCount, float dx) {
    mario.x -= dx;

    for (int i = 0; i < brickCount; i++) {
        if (isCollision(mario, bricks[i])) {
            mario.x += dx;
            return;
        }
    }

    mario.x += dx;

    for (int i = 0; i < brickCount; i++) {
        bricks[i].x += dx;
    }

    for (int i = 0; i < movingCount; i++) {
        moving[i].x += dx;
    }
}

void moveObjectHorizontally(Object &mario, Object *&bricks, int &brickCount,
    Object *&moving, int &movingCount, int &level, int &score, int &maxLevel, Object *obj) {
    obj->x += obj->horizSpeed;

    for (int i = 0; i < brickCount; i++) {
        if (isCollision(*obj, bricks[i])) {
            obj->x -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
            return;
        }
    }

    if (obj->type == 'o') {
        Object tmp = *obj;
        moveObjectVertically(mario, bricks, brickCount, moving, movingCount,
            level, score, maxLevel, &tmp);

        if (tmp.isFlying) {
            obj->x -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
        }
    }
}

void handleMarioCollision(Object &mario, Object *&bricks, int &brickCount,
    Object *&moving, int &movingCount, int &level, int &score, int &maxLevel) {
    for (int i = 0; i < movingCount; i++) {
        if (!isCollision(mario, moving[i])) {
            continue;
        }

        if (moving[i].type == 'o') {
            bool stomped = mario.isFlying &&
                mario.vertSpeed > 0 &&
                mario.y + mario.height < moving[i].y + moving[i].height * 0.5f;

            if (stomped) {
                score += 50;
                deleteMoving(moving, movingCount, i);
                i--;
            } else {
                playerDead(mario, bricks, brickCount, moving, movingCount,
                    level, score, maxLevel);
            }

            continue;
        }

        if (moving[i].type == '$') {
            score += 100;
            deleteMoving(moving, movingCount, i);
            i--;
        }
    }
}

int main() {
    char map[MAP_HEIGHT][MAP_WIDTH + 1];
    Object mario;

    Object *bricks = nullptr;
    int brickCount = 0;

    Object *moving = nullptr;
    int movingCount = 0;

    int level = 1;
    int score = 0;
    int maxLevel = 3;

    createLevel(mario, bricks, brickCount, moving, movingCount, level, score, maxLevel, level);

    while (GetKeyState(VK_ESCAPE) >= 0) {
        clearMap(map);

        if (!mario.isFlying && GetKeyState(VK_SPACE) < 0) {
            mario.vertSpeed = -1.0f;
        }

        if (GetKeyState('A') < 0) {
            scrollMap(mario, bricks, brickCount, moving, movingCount, 1.0f);
        }

        if (GetKeyState('D') < 0) {
            scrollMap(mario, bricks, brickCount, moving, movingCount, -1.0f);
        }

        if (mario.y > MAP_HEIGHT) {
            playerDead(mario, bricks, brickCount, moving, movingCount, level, score, maxLevel);
        }

        moveObjectVertically(mario, bricks, brickCount, moving, movingCount,
            level, score, maxLevel, &mario);

        handleMarioCollision(mario, bricks, brickCount, moving, movingCount,
            level, score, maxLevel);

        for (int i = 0; i < movingCount; i++) {
            moveObjectVertically(mario, bricks, brickCount, moving, movingCount,
                level, score, maxLevel, &moving[i]);

            moveObjectHorizontally(mario, bricks, brickCount, moving, movingCount,
                level, score, maxLevel, &moving[i]);

            if (moving[i].y > MAP_HEIGHT) {
                deleteMoving(moving, movingCount, i);
                i--;
                continue;
            }

            putObjectOnMap(map, moving[i]);
        }

        for (int i = 0; i < brickCount; i++) {
            putObjectOnMap(map, bricks[i]);
        }

        putObjectOnMap(map, mario);
        putScoreOnMap(map, score);

        setCursor(0, 0);
        showMap(map);

        Sleep(10);
    }

    int a;
    std::cin >> a;
    return 0;
}