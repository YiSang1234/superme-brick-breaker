#pragma once
#include "raylib.h"

class Ball {
private:
    Vector2 position;
    Vector2 speed;
    float radius;

public:
    Ball(Vector2 pos, Vector2 sp, float r);
    void Move();
    void Draw();
    void BounceEdge(int screenWidth, int screenHeight);
    bool CheckBottomDeath(int screenHeight);
    void CheckPaddleCollision(Rectangle paddle);
    bool CheckBrickCollision(Rectangle brick);
    void Reset(Vector2 pos, Vector2 sp);
    Vector2 GetSpeed() const { return speed; }
    Vector2 GetPosition() const { return position; }
    float GetRadius() const { return radius; }

    // Åö×²µ÷ÊÔ
    void DrawCollisionDebug() const;
};
