#pragma once
#include "raylib.h"

class Paddle {
private:
    Rectangle rect;
    float speed;
public:
    Paddle(float x, float y, float w, float h, float spd);
    void Move(int screenWidth);
    void SetSpeed(float spd);
    Rectangle GetRect() const;
    void Draw() const;
};
