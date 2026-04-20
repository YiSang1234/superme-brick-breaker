#include "raylib.h"
#include <cstdio>
#include <cstring>

struct GameState {
    float paddleX;
    float ballX, ballY;
    float velX, velY;
    int life;
    bool isPaused;
};

int main() {
    SetTargetFPS(60);
    InitWindow(800, 600, "Breakout Final");

    GameState state{};
    state.paddleX = 400;
    state.ballX = 400;
    state.ballY = 300;
    state.velX = 4;
    state.velY = -4;
    state.life = 3;

    while (!WindowShouldClose()) {
        if (!state.isPaused) {
            if (IsKeyDown(KEY_LEFT))  state.paddleX -= 8;
            if (IsKeyDown(KEY_RIGHT)) state.paddleX += 8;
            if (state.paddleX < 0) state.paddleX = 0;
            if (state.paddleX + 120 > 800) state.paddleX = 800 - 120;

            state.ballX += state.velX;
            state.ballY += state.velY;

            if (state.ballX < 10 || state.ballX > 790)  state.velX *= -1;
            if (state.ballY < 10) state.velY *= -1;

            if (state.ballY > 550 && 
                state.ballX > state.paddleX && 
                state.ballX < state.paddleX + 120) 
            {
                state.velY = -4.0f;
            }

            if (state.ballY > 600) {
                state.life--;
                state.ballX = state.paddleX + 60;
                state.ballY = 500;
                state.velX = 4;
                state.velY = -4;
            }
        }

        if (IsKeyPressed(KEY_P)) {
            state.isPaused = !state.isPaused;
        }

        BeginDrawing();
        ClearBackground(DARKBLUE);

        DrawRectangle((int)state.paddleX, 550, 120, 20, BLUE);
        DrawCircle((int)state.ballX, (int)state.ballY, 10, RED);

        DrawText(TextFormat("LIFE: %d", state.life), 20, 20, 20, WHITE);
        if (state.isPaused) {
            DrawText("PAUSED", 340, 240, 50, ORANGE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}