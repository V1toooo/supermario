#include <iostream>
#include <cstring>
#include <cstdlib>
#include <windows.h>
#include <math.h>

using namespace std;

const int MAP_WIDTH = 80;
const int MAP_HEIGHT = 25;

struct Object {
    float x, y;
    float width, height;
    float vertSpeed;
    bool isFlying;
    char type;
    float horizSpeed;
};

char map[MAP_HEIGHT][MAP_WIDTH + 1];
Object mario;

Object *bricks = nullptr;
int brickCount;

Object *moving = nullptr;
int movingCount;

int level = 1;
int score;
int maxLevel;

void ClearMap() {
    char templateRow[MAP_WIDTH + 1];
    for (int i = 0; i < MAP_WIDTH; i++) {
        templateRow[i] = ' ';
    }
    templateRow[MAP_WIDTH] = '\0';

    for (int j = 0; j < MAP_HEIGHT; j++) {
        strcpy(map[j], templateRow);
    }
}

void ShowMap() {
    for (int j = 0; j < MAP_HEIGHT; j++) {
        cout << map[j] << '\n';
    }
}

void SetObjectPos(Object *obj, float xPos, float yPos) {
    obj->x = xPos;
    obj->y = yPos;
}

void InitObject(Object *obj, float xPos, float yPos, float oWidth, float oHeight, char inType) {
    SetObjectPos(obj, xPos, yPos);
    obj->width = oWidth;
    obj->height = oHeight;
    obj->vertSpeed = 0;
    obj->type = inType;
    obj->horizSpeed = 0.2;
    obj->isFlying = false;
}

void CreateLevel(int lvl);

void PlayerDead() {
    system("color 4F");
    Sleep(500);
    CreateLevel(level);
}

bool IsCollision(Object o1, Object o2);

void ScrollMap(float dx) {
    mario.x -= dx;
    for (int i = 0; i < brickCount; i++) {
        if (IsCollision(mario, bricks[i])) {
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

Object *AddMoving();

void VertMoveObject(Object *obj) {
    obj->isFlying = true;
    obj->vertSpeed += 0.05;
    SetObjectPos(obj, obj->x, obj->y + obj->vertSpeed);

    for (int i = 0; i < brickCount; i++) {
        if (IsCollision(*obj, bricks[i])) {
            if (obj->vertSpeed > 0) {
                obj->isFlying = false;
            }

            if ((bricks[i].type == '?') && (obj->vertSpeed < 0) && (obj == &mario)) {
                bricks[i].type = '-';
                InitObject(AddMoving(), bricks[i].x, bricks[i].y - 3, 3, 2, '$');
                moving[movingCount - 1].vertSpeed = -0.7;
            }

            obj->y -= obj->vertSpeed;
            obj->vertSpeed = 0;

            if (bricks[i].type == '+') {
                level++;
                if (level > maxLevel) level = 1;
                system("color 2F");
                Sleep(500);
                CreateLevel(level);
            }
            break;
        }
    }
}

void DeleteMoving(int i) {
    movingCount--;
    moving[i] = moving[movingCount];
    moving = (Object*)realloc(moving, sizeof(*moving) * movingCount);
}

void MarioCollision() {
    for (int i = 0; i < movingCount; i++) {
        if (IsCollision(mario, moving[i])) {
            if (moving[i].type == 'o') {
                if ((mario.isFlying == true) && (mario.vertSpeed > 0) &&
                    (mario.y + mario.height < moving[i].y + moving[i].height * 0.5)) {
                    score += 50;
                    DeleteMoving(i);
                    i--;
                    continue;
                } else {
                    PlayerDead();
                }
            }

            if (moving[i].type == '$') {
                score += 100;
                DeleteMoving(i);
                i--;
                continue;
            }
        }
    }
}

void HorizMoveObject(Object *obj) {
    obj->x += obj->horizSpeed;

    for (int i = 0; i < brickCount; i++) {
        if (IsCollision(*obj, bricks[i])) {
            obj->x -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
            return;
        }
    }

    if (obj->type == 'o') {
        Object tmp = *obj;
        VertMoveObject(&tmp);
        if (tmp.isFlying == true) {
            obj->x -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
        }
    }
}

bool IsPosOnMap(int x, int y) {
    return ((x >= 0) && (x < MAP_WIDTH) && (y >= 0) && (y < MAP_HEIGHT));
}

void PutObjectOnMap(Object obj) {
    int ix = (int)round(obj.x);
    int iy = (int)round(obj.y);
    int iWidth = (int)round(obj.width);
    int iHeight = (int)round(obj.height);

    for (int i = ix; i < (ix + iWidth); i++) {
        for (int j = iy; j < (iy + iHeight); j++) {
            if (IsPosOnMap(i, j)) map[j][i] = obj.type;
        }
    }
}

void SetCursor(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

bool IsCollision(Object o1, Object o2) {
    return (((o1.x + o1.width) > o2.x) && (o1.x < (o2.x + o2.width)) &&
            ((o1.y + o1.height) > o2.y) && (o1.y < (o2.y + o2.height)));
}

Object *AddBrick() {
    brickCount++;
    bricks = (Object*)realloc(bricks, sizeof(*bricks) * brickCount);
    return bricks + brickCount - 1;
}

Object *AddMoving() {
    movingCount++;
    moving = (Object*)realloc(moving, sizeof(*moving) * movingCount);
    return moving + movingCount - 1;
}

void PutScoreOnMap() {
    char c[30];
    sprintf(c, "Score: %d", score);
    int len = strlen(c);
    for (int i = 0; i < len; i++) {
        map[1][i + 5] = c[i];
    }
}

void CreateLevel(int lvl) {
    system("color 9F");

    brickCount = 0;
    bricks = (Object*)realloc(bricks, 0);
    movingCount = 0;
    moving = (Object*)realloc(moving, 0);

    InitObject(&mario, 39, 10, 3, 3, '@');
    score = 0;

    if (lvl == 1) {
        InitObject(AddBrick(), 20, 20, 40, 5, '#');
        InitObject(AddBrick(), 30, 10, 5, 3, '?');
        InitObject(AddBrick(), 50, 10, 5, 3, '?');
        InitObject(AddBrick(), 60, 15, 40, 10, '#');
        InitObject(AddBrick(), 60, 5, 10, 3, '-');
        InitObject(AddBrick(), 70, 5, 5, 3, '?');
        InitObject(AddBrick(), 75, 5, 5, 3, '-');
        InitObject(AddBrick(), 80, 5, 5, 3, '?');
        InitObject(AddBrick(), 85, 5, 10, 3, '?');
        InitObject(AddBrick(), 100, 20, 20, 5, '#');
        InitObject(AddBrick(), 120, 15, 10, 10, '#');
        InitObject(AddBrick(), 150, 20, 40, 5, '#');
        InitObject(AddBrick(), 210, 15, 10, 10, '+');

        InitObject(AddMoving(), 25, 10, 3, 2, 'o');
        InitObject(AddMoving(), 80, 10, 3, 2, 'o');
    }

    if (lvl == 2) {
        InitObject(AddBrick(), 20, 20, 40, 5, '#');
        InitObject(AddBrick(), 60, 15, 10, 10, '#');
        InitObject(AddBrick(), 80, 20, 20, 5, '#');
        InitObject(AddBrick(), 120, 15, 10, 10, '#');
        InitObject(AddBrick(), 150, 20, 40, 5, '#');
        InitObject(AddBrick(), 210, 15, 10, 10, '+');

        InitObject(AddMoving(), 25, 10, 3, 2, 'o');
        InitObject(AddMoving(), 80, 10, 3, 2, 'o');
        InitObject(AddMoving(), 65, 10, 3, 2, 'o');
        InitObject(AddMoving(), 120, 10, 3, 2, 'o');
        InitObject(AddMoving(), 160, 10, 3, 2, 'o');
        InitObject(AddMoving(), 175, 10, 3, 2, 'o');
    }

    if (lvl == 3) {
        InitObject(AddBrick(), 20, 20, 40, 5, '#');
        InitObject(AddBrick(), 80, 20, 15, 5, '#');
        InitObject(AddBrick(), 120, 15, 15, 10, '#');
        InitObject(AddBrick(), 160, 10, 15, 15, '+');

        InitObject(AddMoving(), 25, 10, 3, 2, 'o');
        InitObject(AddMoving(), 50, 10, 3, 2, 'o');
        InitObject(AddMoving(), 80, 10, 3, 2, 'o');
        InitObject(AddMoving(), 90, 10, 3, 2, 'o');
        InitObject(AddMoving(), 120, 10, 3, 2, 'o');
        InitObject(AddMoving(), 130, 10, 3, 2, 'o');
    }

    maxLevel = 3;
}

int main() {
    CreateLevel(level);

    do {
        ClearMap();

        if ((mario.isFlying == false) && (GetKeyState(VK_SPACE) < 0)) mario.vertSpeed = -1;
        if (GetKeyState('A') < 0) ScrollMap(1);
        if (GetKeyState('D') < 0) ScrollMap(-1);

        if (mario.y > MAP_HEIGHT) PlayerDead();

        VertMoveObject(&mario);
        MarioCollision();

        for (int i = 0; i < brickCount; i++) {
            PutObjectOnMap(bricks[i]);
        }

        for (int i = 0; i < movingCount; i++) {
            VertMoveObject(moving + i);
            HorizMoveObject(moving + i);
            if (moving[i].y > MAP_HEIGHT) {
                DeleteMoving(i);
                i--;
                continue;
            }
            PutObjectOnMap(moving[i]);
        }

        PutObjectOnMap(mario);
        PutScoreOnMap();

        SetCursor(0, 0);
        ShowMap();

        Sleep(10);
    } while (GetKeyState(VK_ESCAPE) >= 0);

    int a;
    cin >> a;
    return 0;
}