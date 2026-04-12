#pragma once
#include "raylib.h"
#include "Ball.h"
#include "Paddle.h"
#include "Brick.h"
#include "StateMachine.h"
#include <vector>
#include <algorithm>

class Game {
private:
    int screenWidth;
    int screenHeight;
    float ballSpeedX, ballSpeedY, ballRadius;
    float paddleW, paddleH, paddleSpeed;
    int brickRows, brickCols;
    float brickW, brickH, brickSpace;
    int startLives, maxGameTime;

    float menuBallSpeed;
    float menuPaddleSpeed;
    int menuLives;
    int menuBrickRows;

    Ball ball;
    Paddle paddle;
    std::vector<Brick> bricks;

    bool ballServed;
    int playerLife;
    int score;
    float gameTime;

    StateMachine* stateMachine;

    void LoadConfig();
    void InitBricks();

public:
    Game();
    ~Game();
    void Run();

    StateMachine* GetStateMachine() { return stateMachine; }

    void SetMenuConfig(float ballSpd, float paddleSpd, int lives, int brickRows) {
        menuBallSpeed = ballSpd;
        menuPaddleSpeed = paddleSpd;
        menuLives = lives;
        menuBrickRows = brickRows;
    }

    // ?? ÐÞ¸´£º°Ñ ResetGame ´Ó private ÒÆµ½ public
    void ResetGame();
    void UpdateGamePlay(float dt);
    void DrawGamePlay();
    bool IsGameOver();

    int GetScreenWidth() const { return screenWidth; }
    int GetScreenHeight() const { return screenHeight; }
    int GetScore() const { return score; }
};
