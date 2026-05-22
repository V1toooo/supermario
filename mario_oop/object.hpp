#pragma once

class Object {
public:
    float x, y;
    float width, height;
    float vertSpeed;
    float horizSpeed;
    bool isFlying;
    char type;

    Object(float x = 0, float y = 0, float width = 0, float height = 0, char type = ' ');

    bool isCollision(const Object &other) const;
};