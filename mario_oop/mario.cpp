#include "mario.hpp"

Mario::Mario()
    : Object(39, 10, 3, 3, '@') {
}

void Mario::reset() {
    x = 39;
    y = 10;
    width = 3;
    height = 3;
    vertSpeed = 0.0f;
    horizSpeed = 0.2f;
    isFlying = false;
    type = '@';
}