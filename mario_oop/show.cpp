#include <iostream>
#include <cstring>
#include <windows.h>
#include <math.h>

#include "show.hpp"

void Show::clearMap(char map[][MAP_WIDTH + 1]) {
    for (int row = 0; row < MAP_HEIGHT; row++) {
        memset(map[row], ' ', MAP_WIDTH);
        map[row][MAP_WIDTH] = '\0';
    }
}

void Show::showMap(const char map[][MAP_WIDTH + 1]) {
    for (int row = 0; row < MAP_HEIGHT; row++) {
        std::cout << map[row] << '\n';
    }
}

void Show::putObjectOnMap(char map[][MAP_WIDTH + 1], const Object &obj) {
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

void Show::putScoreOnMap(char map[][MAP_WIDTH + 1], int score) {
    char text[32];
    sprintf(text, "Score: %d", score);

    int length = (int)strlen(text);
    for (int i = 0; i < length; i++) {
        map[1][i + 5] = text[i];
    }
}

void Show::setCursor(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

bool Show::isPositionOnMap(int x, int y) {
    return x >= 0 && x < MAP_WIDTH && y >= 0 && y < MAP_HEIGHT;
}