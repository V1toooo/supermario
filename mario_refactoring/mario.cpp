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

struct GameState {
    char map[MAP_HEIGHT][MAP_WIDTH + 1];
    Object mario;

    Object *bricks;
    int brickCount;

    Object *moving;
    int movingCount;

    int level;
    int score;
    int maxLevel;
};

void ClearMap(GameState &gs) {
    char templateRow[MAP_WIDTH + 1];
    for (int i = 0; i < MAP_WIDTH; i++) {
        templateRow[i] = ' ';
    }
    templateRow[MAP_WIDTH] = '\0';

    for (int j = 0; j < MAP_HEIGHT; j++) {
        strcpy(gs.map[j], templateRow);
    }
}

void ShowMap(const GameState &gs) {
    for (int j = 0; j < MAP_HEIGHT; j++) {
        cout << gs.map[j] << '\n';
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

void CreateLevel(GameState &gs, int lvl);

void PlayerDead(GameState &gs) {
    system("color 4F");
    Sleep(500);
    CreateLevel(gs, gs.level);
}

bool IsCollision(Object o1, Object o2);

void ScrollMap(GameState &gs, float dx) {
    gs.mario.x -= dx;
    for (int i = 0; i < gs.brickCount; i++) {
        if (IsCollision(gs.mario, gs.bricks[i])) {
            gs.mario.x += dx;
            return;
        }
    }
    gs.mario.x += dx;

    for (int i = 0; i < gs.brickCount; i++) {
        gs.bricks[i].x += dx;
    }
    for (int i = 0; i < gs.movingCount; i++) {
        gs.moving[i].x += dx;
    }
}

Object *AddMoving(GameState &gs);

void VertMoveObject(GameState &gs, Object *obj) {
    obj->isFlying = true;
    obj->vertSpeed += 0.05;
    SetObjectPos(obj, obj->x, obj->y + obj->vertSpeed);

    for (int i = 0; i < gs.brickCount; i++) {
        if (IsCollision(*obj, gs.bricks[i])) {
            if (obj->vertSpeed > 0) {
                obj->isFlying = false;
            }

            if ((gs.bricks[i].type == '?') && (obj->vertSpeed < 0) && (obj == &gs.mario)) {
                gs.bricks[i].type = '-';
                InitObject(AddMoving(gs), gs.bricks[i].x, gs.bricks[i].y - 3, 3, 2, '$');
                gs.moving[gs.movingCount - 1].vertSpeed = -0.7;
            }

            obj->y -= obj->vertSpeed;
            obj->vertSpeed = 0;

            if (gs.bricks[i].type == '+') {
                gs.level++;
                if (gs.level > gs.maxLevel) gs.level = 1;
                system("color 2F");
                Sleep(500);
                CreateLevel(gs, gs.level);
            }
            break;
        }
    }
}

void DeleteMoving(GameState &gs, int i) {
    gs.movingCount--;
    gs.moving[i] = gs.moving[gs.movingCount];
    gs.moving = (Object*)realloc(gs.moving, sizeof(*gs.moving) * gs.movingCount);
}

void MarioCollision(GameState &gs) {
    for (int i = 0; i < gs.movingCount; i++) {
        if (IsCollision(gs.mario, gs.moving[i])) {
            if (gs.moving[i].type == 'o') {
                if ((gs.mario.isFlying == true) && (gs.mario.vertSpeed > 0) &&
                    (gs.mario.y + gs.mario.height < gs.moving[i].y + gs.moving[i].height * 0.5)) {
                    gs.score += 50;
                    DeleteMoving(gs, i);
                    i--;
                    continue;
                } else {
                    PlayerDead(gs);
                }
            }

            if (gs.moving[i].type == '$') {
                gs.score += 100;
                DeleteMoving(gs, i);
                i--;
                continue;
            }
        }
    }
}

void HorizMoveObject(GameState &gs, Object *obj) {
    obj->x += obj->horizSpeed;

    for (int i = 0; i < gs.brickCount; i++) {
        if (IsCollision(*obj, gs.bricks[i])) {
            obj->x -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
            return;
        }
    }

    if (obj->type == 'o') {
        Object tmp = *obj;
        VertMoveObject(gs, &tmp);
        if (tmp.isFlying == true) {
            obj->x -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
        }
    }
}

bool IsPosOnMap(int x, int y) {
    return ((x >= 0) && (x < MAP_WIDTH) && (y >= 0) && (y < MAP_HEIGHT));
}

void PutObjectOnMap(GameState &gs, Object obj) {
    int ix = (int)round(obj.x);
    int iy = (int)round(obj.y);
    int iWidth = (int)round(obj.width);
    int iHeight = (int)round(obj.height);

    for (int i = ix; i < (ix + iWidth); i++) {
        for (int j = iy; j < (iy + iHeight); j++) {
            if (IsPosOnMap(i, j)) gs.map[j][i] = obj.type;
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

Object *AddBrick(GameState &gs) {
    gs.brickCount++;
    gs.bricks = (Object*)realloc(gs.bricks, sizeof(*gs.bricks) * gs.brickCount);
    return gs.bricks + gs.brickCount - 1;
}

Object *AddMoving(GameState &gs) {
    gs.movingCount++;
    gs.moving = (Object*)realloc(gs.moving, sizeof(*gs.moving) * gs.movingCount);
    return gs.moving + gs.movingCount - 1;
}

void PutScoreOnMap(GameState &gs) {
    char c[30];
    sprintf(c, "Score: %d", gs.score);
    int len = strlen(c);
    for (int i = 0; i < len; i++) {
        gs.map[1][i + 5] = c[i];
    }
}

void CreateLevel(GameState &gs, int lvl) {
    system("color 9F");

    gs.brickCount = 0;
    gs.bricks = (Object*)realloc(gs.bricks, 0);
    gs.movingCount = 0;
    gs.moving = (Object*)realloc(gs.moving, 0);

    InitObject(&gs.mario, 39, 10, 3, 3, '@');
    gs.score = 0;
    gs.level = lvl;

    if (lvl == 1) {
        InitObject(AddBrick(gs), 20, 20, 40, 5, '#');
        InitObject(AddBrick(gs), 30, 10, 5, 3, '?');
        InitObject(AddBrick(gs), 50, 10, 5, 3, '?');
        InitObject(AddBrick(gs), 60, 15, 40, 10, '#');
        InitObject(AddBrick(gs), 60, 5, 10, 3, '-');
        InitObject(AddBrick(gs), 70, 5, 5, 3, '?');
        InitObject(AddBrick(gs), 75, 5, 5, 3, '-');
        InitObject(AddBrick(gs), 80, 5, 5, 3, '?');
        InitObject(AddBrick(gs), 85, 5, 10, 3, '?');
        InitObject(AddBrick(gs), 100, 20, 20, 5, '#');
        InitObject(AddBrick(gs), 120, 15, 10, 10, '#');
        InitObject(AddBrick(gs), 150, 20, 40, 5, '#');
        InitObject(AddBrick(gs), 210, 15, 10, 10, '+');

        InitObject(AddMoving(gs), 25, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 80, 10, 3, 2, 'o');
    }

    if (lvl == 2) {
        InitObject(AddBrick(gs), 20, 20, 40, 5, '#');
        InitObject(AddBrick(gs), 60, 15, 10, 10, '#');
        InitObject(AddBrick(gs), 80, 20, 20, 5, '#');
        InitObject(AddBrick(gs), 120, 15, 10, 10, '#');
        InitObject(AddBrick(gs), 150, 20, 40, 5, '#');
        InitObject(AddBrick(gs), 210, 15, 10, 10, '+');

        InitObject(AddMoving(gs), 25, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 80, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 65, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 120, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 160, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 175, 10, 3, 2, 'o');
    }

    if (lvl == 3) {
        InitObject(AddBrick(gs), 20, 20, 40, 5, '#');
        InitObject(AddBrick(gs), 80, 20, 15, 5, '#');
        InitObject(AddBrick(gs), 120, 15, 15, 10, '#');
        InitObject(AddBrick(gs), 160, 10, 15, 15, '+');

        InitObject(AddMoving(gs), 25, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 50, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 80, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 90, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 120, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 130, 10, 3, 2, 'o');
    }

    gs.maxLevel = 3;
}

int main() {
    GameState gs = {};
    gs.level = 1;

    CreateLevel(gs, gs.level);

    do {
        ClearMap(gs);

        if ((gs.mario.isFlying == false) && (GetKeyState(VK_SPACE) < 0)) gs.mario.vertSpeed = -1;
        if (GetKeyState('A') < 0) ScrollMap(gs, 1);
        if (GetKeyState('D') < 0) ScrollMap(gs, -1);

        if (gs.mario.y > MAP_HEIGHT) PlayerDead(gs);

        VertMoveObject(gs, &gs.mario);
        MarioCollision(gs);

        for (int i = 0; i < gs.brickCount; i++) {
            PutObjectOnMap(gs, gs.bricks[i]);
        }

        for (int i = 0; i < gs.movingCount; i++) {
            VertMoveObject(gs, gs.moving + i);
            HorizMoveObject(gs, gs.moving + i);
            if (gs.moving[i].y > MAP_HEIGHT) {
                DeleteMoving(gs, i);
                i--;
                continue;
            }
            PutObjectOnMap(gs, gs.moving[i]);
        }

        PutObjectOnMap(gs, gs.mario);
        PutScoreOnMap(gs);

        SetCursor(0, 0);
        ShowMap(gs);

        Sleep(10);
    } while (GetKeyState(VK_ESCAPE) >= 0);

    int a;
    cin >> a;
    return 0;
}