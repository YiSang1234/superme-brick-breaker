#include "raylib.h"
#include <vector>
#include <string>   // String concatenation/time display

// Ball class
class Ball {
private:
    Vector2 position;
    Vector2 speed;
    float radius;

public:
    Ball(Vector2 pos, Vector2 sp, float r) {
        position = pos;
        speed = sp;
        radius = r;
    }

    void Move() {
        position.x += speed.x;
        position.y += speed.y;
    }

    void Draw() {
        DrawCircleV(position, radius, RED);
    }

    // Bounce when hitting screen edges
    void BounceEdge(int screenWidth, int screenHeight) {
        // Left/right edges
        if (position.x - radius <= 0 || position.x + radius >= screenWidth) {
            speed.x *= -1;
            if (position.x - radius <= 0) position.x = radius;
            else position.x = screenWidth - radius;
        }
        // Top edge
        if (position.y - radius <= 0) {
            speed.y *= -1;
            position.y = radius;
        }
    }

    // Check if ball falls to bottom (death)
    bool CheckBottomDeath(int screenHeight) {
        return position.y + radius >= screenHeight;
    }

    // Check collision with paddle
    void CheckPaddleCollision(Rectangle paddle) {
        if (CheckCollisionCircleRec(position, radius, paddle)) {
            if (speed.y > 0) {
                speed.y *= -1;
                position.y = paddle.y - radius - 1;
            }
        }
    }

    // Check collision with brick
    bool CheckBrickCollision(Rectangle brick) {
        if (CheckCollisionCircleRec(position, radius, brick)) {
            speed.y *= -1;
            return true;
        }
        return false;
    }

    void Reset(Vector2 pos, Vector2 sp) {
        position = pos;
        speed = sp;
    }
};

// Paddle class
class Paddle {
private:
    Rectangle rect;
    float speed;

public:
    Paddle(float x, float y, float w, float h, float sp) {
        rect = {x, y, w, h};
        speed = sp;
    }

    void Draw() {
        DrawRectangleRec(rect, BLUE);
    }

    void Move(int screenWidth) {
        if (IsKeyDown(KEY_LEFT)) rect.x -= speed;
        if (IsKeyDown(KEY_RIGHT)) rect.x += speed;

        if (rect.x < 0) rect.x = 0;
        if (rect.x + rect.width > screenWidth)
            rect.x = screenWidth - rect.width;
    }

    Rectangle GetRect() { return rect; }
};

// Brick class
class Brick {
private:
    Rectangle rect;
    bool active;
    Color color;
    int scoreValue;  // Brick score value

public:
    // Constructor with score value
    Brick(float x, float y, float w, float h, Color c, int score = 10) {
        rect = {x, y, w, h};
        active = true;
        color = c;
        scoreValue = score;
    }

    void Draw() {
        if (active) {
            DrawRectangleRec(rect, color);
        }
    }

    bool IsActive() { return active; }
    void SetActive(bool a) { active = a; }
    Rectangle GetRect() { return rect; }
    int GetScoreValue() { return scoreValue; } // Get brick score
};

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Breakout - Lives/Time/Score");

    // Game object initialization
    Ball ball({screenWidth / 2, screenHeight / 2}, {4, -4}, 10);
    Paddle paddle(screenWidth / 2 - 50, screenHeight - 50, 100, 20, 8);

    // Initialize bricks (with different score values)
    std::vector<Brick> bricks;
    const int rows = 5;
    const int cols = 8;
    const float brickW = 90;
    const float brickH = 25;
    const float spacing = 5;

    Color colors[] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
    int brickScores[] = {10, 20, 30, 40, 50}; // Different brick scores
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            bricks.emplace_back(
                15 + x * (brickW + spacing),
                60 + y * (brickH + spacing),
                brickW, brickH,
                colors[y % 6],
                brickScores[y % 5] // Each row has different score
            );
        }
    }

    // Game state variables
    bool gameOver = false;
    bool gameWin = false;
    int playerLife = 3;          // Player lives (starts with 3)
    int score = 0;               // Player score
    float gameTime = 0.0f;       // Game time (seconds)
    const float maxGameTime = 180.0f; // Max game time (3 minutes)

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (!gameOver && !gameWin) {
            // Update game time (add frame time each frame)
            gameTime += GetFrameTime();
            
            // Time up check (lose)
            if (gameTime >= maxGameTime) {
                gameOver = true;
            }

            // Original game logic
            paddle.Move(screenWidth);
            ball.Move();
            ball.BounceEdge(screenWidth, screenHeight);
            ball.CheckPaddleCollision(paddle.GetRect());

            // Brick collision detection (count active bricks)
            int activeBricks = 0;
            for (auto& brick : bricks) {
                if (brick.IsActive()) {
                    activeBricks++;
                    if (ball.CheckBrickCollision(brick.GetRect())) {
                        brick.SetActive(false);
                        score += brick.GetScoreValue(); // Add brick score
                    }
                }
            }

            // Win condition (all bricks destroyed)
            if (activeBricks == 0) {
                gameWin = true;
            }

            // Death check (reduce life logic)
            if (ball.CheckBottomDeath(screenHeight)) {
                playerLife--; // Lose 1 life
                if (playerLife <= 0) {
                    gameOver = true; // Game over when lives reach 0
                } else {
                    ball.Reset({screenWidth / 2, screenHeight / 2}, {4, -4}); // Reset ball
                }
            }
        }

        // Game restart (space key)
        if (IsKeyPressed(KEY_SPACE)) {
            ball.Reset({screenWidth / 2, screenHeight / 2}, {4, -4});
            gameOver = false;
            gameWin = false;
            playerLife = 3;    // Reset lives
            score = 0;         // Reset score
            gameTime = 0.0f;   // Reset time
            for (auto& brick : bricks) brick.SetActive(true);
        }

        // Drawing logic
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Draw game objects
        ball.Draw();
        paddle.Draw();
        for (auto& brick : bricks) brick.Draw();

        // Draw UI information (lives, score, time)
        // 1. Lives display
        std::string lifeText = "Lives: " + std::to_string(playerLife);
        DrawText(lifeText.c_str(), 20, 10, 20, MAROON);

        // 2. Score display
        std::string scoreText = "Score: " + std::to_string(score);
        DrawText(scoreText.c_str(), screenWidth / 2 - MeasureText(scoreText.c_str(), 20)/2, 10, 20, GOLD);

        // 3. Time display (format: minutes:seconds)
        int minutes = static_cast<int>(gameTime) / 60;
        int seconds = static_cast<int>(gameTime) % 60;
        std::string timeText = "Time: " + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);
        DrawText(timeText.c_str(), screenWidth - 200, 10, 20, DARKBLUE);

        // Instruction text
        DrawText("LEFT/RIGHT to move | SPACE to restart", 20, screenHeight - 30, 20, DARKGRAY);

        // Game over/win display
        if (gameOver) {
            std::string overText = "Game Over! Final Score: " + std::to_string(score);
            DrawText(overText.c_str(), screenWidth/2 - MeasureText(overText.c_str(),40)/2, screenHeight/2, 40, RED);
        }
        if (gameWin) {
            std::string winText = "You Win! Time Used: " + std::to_string(static_cast<int>(gameTime)/60) + ":" + (static_cast<int>(gameTime)%60 <10 ? "0":"") + std::to_string(static_cast<int>(gameTime)%60);
            DrawText(winText.c_str(), screenWidth/2 - MeasureText(winText.c_str(),40)/2, screenHeight/2 - 50, 40, GREEN);
            std::string scoreWinText = "Total Score: " + std::to_string(score);
            DrawText(scoreWinText.c_str(), screenWidth/2 - MeasureText(scoreWinText.c_str(),30)/2, screenHeight/2 + 10, 30, GREEN);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
