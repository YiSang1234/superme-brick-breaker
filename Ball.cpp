#include "Ball.h"
#include <cmath>

Ball::Ball(Vector2 pos, Vector2 sp, float r) {
    position = pos;
    speed = sp;
    radius = r;
}

void Ball::Move() {
    position.x += speed.x;
    position.y += speed.y;
}

void Ball::Draw() {
    DrawCircleV(position, radius, RED);
}

void Ball::BounceEdge(int screenWidth, int screenHeight) {
    // 左右墙
    if (position.x - radius <= 0 || position.x + radius >= screenWidth) {
        speed.x *= -1;
        if (position.x - radius <= 0) position.x = radius;
        else position.x = screenWidth - radius;
    }
    // 顶墙
    if (position.y - radius <= 0) {
        speed.y *= -1;
        position.y = radius;
    }
}

bool Ball::CheckBottomDeath(int screenHeight) {
    return position.y + radius >= screenHeight;
}

// ==========================
// ? 完美挡板碰撞（防穿模+带角度反弹）
// ==========================
void Ball::CheckPaddleCollision(Rectangle paddle) {
    if (!CheckCollisionCircleRec(position, radius, paddle)) return;

    // 只允许球向下运动时反弹（防止反复粘球）
    if (speed.y > 0) {
        // 计算碰撞点相对于挡板中心的偏移量
        float hitOffset = position.x - (paddle.x + paddle.width / 2);
        float maxOffset = paddle.width / 2;

        // 水平速度由碰撞位置决定（越靠边角度越斜）
        speed.x = (hitOffset / maxOffset) * 6.0f;
        speed.y = -fabs(speed.y); // 强制向上

        // 防穿模：把球挪到挡板上方
        position.y = paddle.y - radius - 1;
    }
}

// ==========================
// ? 完美砖块碰撞（防穿模+正确方向）
// ==========================
bool Ball::CheckBrickCollision(Rectangle brick) {
    if (!CheckCollisionCircleRec(position, radius, brick)) return false;

    // 计算碰撞方向：上下 / 左右
    float dx = position.x - (brick.x + brick.width / 2);
    float dy = position.y - (brick.y + brick.height / 2);

    if (fabs(dx) > fabs(dy)) {
        speed.x *= -1; // 左右反弹
    } else {
        speed.y *= -1; // 上下反弹
    }

    return true;
}

void Ball::Reset(Vector2 pos, Vector2 sp) {
    position = pos;
    speed = sp;
}

// ==========================
// ?? 碰撞调试可视化
// ==========================
void Ball::DrawCollisionDebug() const {
    DrawCircleLines(position.x, position.y, radius, SKYBLUE);
    DrawPixelV(position, YELLOW);
    DrawLineV(position, { position.x + speed.x*4, position.y + speed.y*4 }, LIME);
}
