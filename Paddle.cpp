#include "Paddle.h"

Paddle::Paddle(float x, float y, float w, float h, float spd) {
    rect = {x, y, w, h};
    speed = spd;
}

void Paddle::Move(int screenWidth) {
    if (IsKeyDown(KEY_LEFT)) rect.x -= speed;
    if (IsKeyDown(KEY_RIGHT)) rect.x += speed;

    if (rect.x < 0) rect.x = 0;
    if (rect.x + rect.width > screenWidth) rect.x = screenWidth - rect.width;
}

void Paddle::SetSpeed(float spd) {
    speed = spd;
}

Rectangle Paddle::GetRect() const {
    return rect;
}

void Paddle::Draw() const {
    DrawRectangleRec(rect, DARKBLUE);
    DrawRectangleLinesEx(rect, 2, BLACK);
}
