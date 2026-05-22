#pragma once

#include "object.hpp"

class Show {
public:
    static const int MAP_WIDTH = 80;
    static const int MAP_HEIGHT = 25;

    static void clearMap(char map[][MAP_WIDTH + 1]);
    static void showMap(const char map[][MAP_WIDTH + 1]);
    static void putObjectOnMap(char map[][MAP_WIDTH + 1], const Object &obj);
    static void putScoreOnMap(char map[][MAP_WIDTH + 1], int score);
    static void setCursor(int x, int y);

private:
    static bool isPositionOnMap(int x, int y);
};