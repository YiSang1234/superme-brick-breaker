#pragma once
#include "raylib.h"

class Brick {
private:
    Rectangle rect;
    Color color;       // 补上颜色
    bool active;
    int scoreValue;

public:
    Brick();
    Brick(float x, float y, float w, float h, Color c, int score);  // 修正构造

    bool IsActive() const;
    void SetActive(bool a);
    Rectangle GetRect() const;
    int GetScoreValue() const;
    void Draw() const;
};
