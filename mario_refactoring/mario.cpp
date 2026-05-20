#include <iostream>
#include <cstring>
#include <cstdlib>
#include <windows.h>
#include <math.h>

using namespace std;

const int MAP_WIDTH  = 80;
const int MAP_HEIGHT = 25;


struct Object {
    float x, y;
    float width, height;
    float vertSpeed;
    float horizSpeed;
    bool  isFlying;
    char  type;
};

struct GameState {
    char   map[MAP_HEIGHT][MAP_WIDTH + 1];
    Object mario;

    Object *bricks;
    int     brickCount;

    Object *moving;
    int     movingCount;

    int level;
    int maxLevel;
    int score;
};


void ClearMap(GameState &gs) {
    for (int row = 0; row < MAP_HEIGHT; row++) {
        memset(gs.map[row], ' ', MAP_WIDTH);
        gs.map[row][MAP_WIDTH] = '\0';
    }
}

void ShowMap(const GameState &gs) {
    for (int row = 0; row < MAP_HEIGHT; row++)
        cout << gs.map[row] << '\n';
}

void PutObjectOnMap(GameState &gs, const Object &obj) {
    int ix = (int)round(obj.x);
    int iy = (int)round(obj.y);
    int iw = (int)round(obj.width);
    int ih = (int)round(obj.height);

    for (int i = ix; i < ix + iw; i++)
        for (int j = iy; j < iy + ih; j++)
            if (i >= 0 && i < MAP_WIDTH && j >= 0 && j < MAP_HEIGHT)
                gs.map[j][i] = obj.type;
}

void PutScoreOnMap(GameState &gs) {
    char buf[32];
    sprintf(buf, "Score: %d", gs.score);
    int len = (int)strlen(buf);
    for (int i = 0; i < len; i++)
        gs.map[1][i + 5] = buf[i];
}


void SetCursor(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}


void InitObject(Object *obj, float x, float y,
                float w, float h, char type) {
    obj->x          = x;
    obj->y          = y;
    obj->width      = w;
    obj->height     = h;
    obj->vertSpeed  = 0.0f;
    obj->horizSpeed = 0.2f;
    obj->isFlying   = false;
    obj->type       = type;
}

bool IsCollision(const Object &a, const Object &b) {
    return (a.x + a.width)  > b.x  &&  a.x < (b.x + b.width) &&
           (a.y + a.height) > b.y  &&  a.y < (b.y + b.height);
}


Object *AddBrick(GameState &gs) {
    gs.brickCount++;
    gs.bricks = (Object*)realloc(gs.bricks, sizeof(Object) * gs.brickCount);
    return gs.bricks + gs.brickCount - 1;
}

Object *AddMoving(GameState &gs) {
    gs.movingCount++;
    gs.moving = (Object*)realloc(gs.moving, sizeof(Object) * gs.movingCount);
    return gs.moving + gs.movingCount - 1;
}

void DeleteMoving(GameState &gs, int i) {
    gs.movingCount--;
    gs.moving[i] = gs.moving[gs.movingCount];
    gs.moving = (Object*)realloc(gs.moving, sizeof(Object) * gs.movingCount);
}


void CreateLevel(GameState &gs, int lvl);

void PlayerDead(GameState &gs) {
    system("color 4F");
    Sleep(500);
    CreateLevel(gs, gs.level);
}

void CreateLevel(GameState &gs, int lvl) {
    system("color 9F");

    gs.brickCount = 0;
    gs.bricks     = (Object*)realloc(gs.bricks, 0);
    gs.movingCount = 0;
    gs.moving     = (Object*)realloc(gs.moving, 0);

    gs.score = 0;
    gs.level = lvl;
    gs.maxLevel = 3;

    InitObject(&gs.mario, 39, 10, 3, 3, '@');

    if (lvl == 1) {
        InitObject(AddBrick(gs),  20, 20, 40,  5, '#');
        InitObject(AddBrick(gs),  30, 10,  5,  3, '?');
        InitObject(AddBrick(gs),  50, 10,  5,  3, '?');
        InitObject(AddBrick(gs),  60, 15, 40, 10, '#');
        InitObject(AddBrick(gs),  60,  5, 10,  3, '-');
        InitObject(AddBrick(gs),  70,  5,  5,  3, '?');
        InitObject(AddBrick(gs),  75,  5,  5,  3, '-');
        InitObject(AddBrick(gs),  80,  5,  5,  3, '?');
        InitObject(AddBrick(gs),  85,  5, 10,  3, '?');
        InitObject(AddBrick(gs), 100, 20, 20,  5, '#');
        InitObject(AddBrick(gs), 120, 15, 10, 10, '#');
        InitObject(AddBrick(gs), 150, 20, 40,  5, '#');
        InitObject(AddBrick(gs), 210, 15, 10, 10, '+');

        InitObject(AddMoving(gs),  25, 10, 3, 2, 'o');
        InitObject(AddMoving(gs),  80, 10, 3, 2, 'o');
    }

    if (lvl == 2) {
        InitObject(AddBrick(gs),  20, 20, 40,  5, '#');
        InitObject(AddBrick(gs),  60, 15, 10, 10, '#');
        InitObject(AddBrick(gs),  80, 20, 20,  5, '#');
        InitObject(AddBrick(gs), 120, 15, 10, 10, '#');
        InitObject(AddBrick(gs), 150, 20, 40,  5, '#');
        InitObject(AddBrick(gs), 210, 15, 10, 10, '+');

        InitObject(AddMoving(gs),  25, 10, 3, 2, 'o');
        InitObject(AddMoving(gs),  80, 10, 3, 2, 'o');
        InitObject(AddMoving(gs),  65, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 120, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 160, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 175, 10, 3, 2, 'o');
    }

    if (lvl == 3) {
        InitObject(AddBrick(gs),  20, 20, 40,  5, '#');
        InitObject(AddBrick(gs),  80, 20, 15,  5, '#');
        InitObject(AddBrick(gs), 120, 15, 15, 10, '#');
        InitObject(AddBrick(gs), 160, 10, 15, 15, '+');

        InitObject(AddMoving(gs),  25, 10, 3, 2, 'o');
        InitObject(AddMoving(gs),  50, 10, 3, 2, 'o');
        InitObject(AddMoving(gs),  80, 10, 3, 2, 'o');
        InitObject(AddMoving(gs),  90, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 120, 10, 3, 2, 'o');
        InitObject(AddMoving(gs), 130, 10, 3, 2, 'o');
    }
}

bool VertMoveObject(GameState &gs, Object *obj) {
    obj->isFlying   = true;
    obj->vertSpeed += 0.05f;
    obj->y         += obj->vertSpeed;

    for (int i = 0; i < gs.brickCount; i++) {
        if (!IsCollision(*obj, gs.bricks[i]))
            continue;

        if (obj->vertSpeed > 0)
            obj->isFlying = false;

        if (gs.bricks[i].type == '?' && obj->vertSpeed < 0 && obj == &gs.mario) {
            gs.bricks[i].type = '-';
            Object *coin = AddMoving(gs);
            InitObject(coin, gs.bricks[i].x, gs.bricks[i].y - 3, 3, 2, '$');
            coin->vertSpeed = -0.7f;
        }

        obj->y        -= obj->vertSpeed;
        obj->vertSpeed = 0;

        if (gs.bricks[i].type == '+') {
            gs.level++;
            if (gs.level > gs.maxLevel) gs.level = 1;
            system("color 2F");
            Sleep(500);
            CreateLevel(gs, gs.level);
            return false;
        }
        break;
    }
    return false;
}

void ScrollMap(GameState &gs, float dx) {
    gs.mario.x -= dx;
    for (int i = 0; i < gs.brickCount; i++) {
        if (IsCollision(gs.mario, gs.bricks[i])) {
            gs.mario.x += dx;
            return;
        }
    }
    gs.mario.x += dx;

    for (int i = 0; i < gs.brickCount;  i++) gs.bricks[i].x  += dx;
    for (int i = 0; i < gs.movingCount; i++) gs.moving[i].x  += dx;
}

void HorizMoveObject(GameState &gs, Object *obj) {
    obj->x += obj->horizSpeed;

    for (int i = 0; i < gs.brickCount; i++) {
        if (IsCollision(*obj, gs.bricks[i])) {
            obj->x         -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
            return;
        }
    }

    if (obj->type == 'o') {
        Object tmp = *obj;
        VertMoveObject(gs, &tmp);
        if (tmp.isFlying) {
            obj->x         -= obj->horizSpeed;
            obj->horizSpeed = -obj->horizSpeed;
        }
    }
}

void MarioCollision(GameState &gs) {
    for (int i = 0; i < gs.movingCount; i++) {
        if (!IsCollision(gs.mario, gs.moving[i]))
            continue;

        if (gs.moving[i].type == 'o') {
            bool stomped = gs.mario.isFlying
                        && gs.mario.vertSpeed > 0
                        && gs.mario.y + gs.mario.height < gs.moving[i].y + gs.moving[i].height * 0.5f;
            if (stomped) {
                gs.score += 50;
                DeleteMoving(gs, i);
                i--;
            } else {
                PlayerDead(gs);
            }
            continue;
        }

        if (gs.moving[i].type == '$') {
            gs.score += 100;
            DeleteMoving(gs, i);
            i--;
        }
    }
}


int main() {
    GameState gs = {};
    gs.level = 1;
    CreateLevel(gs, gs.level);

    while (GetKeyState(VK_ESCAPE) >= 0) {
        ClearMap(gs);

        if (!gs.mario.isFlying && GetKeyState(VK_SPACE) < 0)
            gs.mario.vertSpeed = -1.0f;
        if (GetKeyState('A') < 0) ScrollMap(gs,  1.0f);
        if (GetKeyState('D') < 0) ScrollMap(gs, -1.0f);

        if (gs.mario.y > MAP_HEIGHT)
            PlayerDead(gs);

        VertMoveObject(gs, &gs.mario);
        MarioCollision(gs);

        for (int i = 0; i < gs.movingCount; i++) {
            VertMoveObject(gs, &gs.moving[i]);
            HorizMoveObject(gs, &gs.moving[i]);
            if (gs.moving[i].y > MAP_HEIGHT) {
                DeleteMoving(gs, i);
                i--;
                continue;
            }
            PutObjectOnMap(gs, gs.moving[i]);
        }

        for (int i = 0; i < gs.brickCount; i++)
            PutObjectOnMap(gs, gs.bricks[i]);
        PutObjectOnMap(gs, gs.mario);
        PutScoreOnMap(gs);

        SetCursor(0, 0);
        ShowMap(gs);

        Sleep(10);
    }

    int a;
    cin >> a;
    return 0;
}