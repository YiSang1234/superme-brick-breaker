#include "Brick.h"

Brick::Brick() {
    rect = {0, 0, 0, 0};
    color = WHITE;
    active = false;
    scoreValue = 0;
}

// 完全匹配头文件
Brick::Brick(float x, float y, float w, float h, Color c, int score) {
    rect = {x, y, w, h};
    color = c;
    active = true;
    scoreValue = score;
}

bool Brick::IsActive() const {
    return active;
}

void Brick::SetActive(bool a) {
    active = a;
}

Rectangle Brick::GetRect() const {
    return rect;
}

int Brick::GetScoreValue() const {
    return scoreValue;
}

void Brick::Draw() const {
    if (active) {
        DrawRectangleRec(rect, color);
        DrawRectangleLinesEx(rect, 1, BLACK);
        
        // 碰撞盒调试
        DrawRectangleLinesEx(rect, 1, SKYBLUE);
    }
}
