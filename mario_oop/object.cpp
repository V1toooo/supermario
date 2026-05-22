#include "object.hpp"

Object::Object(float x, float y, float width, float height, char type) {
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
    this->vertSpeed = 0.0f;
    this->horizSpeed = 0.2f;
    this->isFlying = false;
    this->type = type;
}

bool Object::isCollision(const Object &other) const {
    return x + width > other.x &&
        x < other.x + other.width &&
        y + height > other.y &&
        y < other.y + other.height;
}