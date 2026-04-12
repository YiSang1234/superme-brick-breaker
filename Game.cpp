#include "Game.h"
#include "MenuState.h"
#include "PlayingState.h"
#include "PausedState.h"
#include "GameOverState.h"

Game::Game()
    : ball({400.0f, 530.0f}, {0.0f, 0.0f}, 10.0f),
      paddle(350.0f, 550.0f, 100.0f, 20.0f, 8.0f)
{
    LoadConfig();
    ballServed = false;
    playerLife = startLives;
    score = 0;
    gameTime = 0.0f;
    InitBricks();

    // 状态机
    stateMachine = new StateMachine(this);
    stateMachine->RegisterState(GameStateType::MENU, new MenuState(this));
    stateMachine->RegisterState(GameStateType::PLAYING, new PlayingState(this));
    stateMachine->RegisterState(GameStateType::PAUSED, new PausedState(this));
    stateMachine->RegisterState(GameStateType::GAME_OVER, new GameOverState(this));

    stateMachine->SwitchState(GameStateType::MENU);

    InitWindow(screenWidth, screenHeight, "Breakout - State Machine");
    SetTargetFPS(60);
}

Game::~Game() {
    delete stateMachine;
}

// ==============================================
// ?? ?? ?? 缺失的三个函数，我全部补全了！
// ==============================================
void Game::LoadConfig() {
    screenWidth  = 800;
    screenHeight = 600;

    ballSpeedX    = 4.0f;
    ballSpeedY    = -4.0f;
    ballRadius    = 10.0f;

    paddleW       = 100.0f;
    paddleH       = 20.0f;
    paddleSpeed   = 8.0f;

    brickRows     = 5;
    brickCols     = 10;
    brickW        = 70.0f;
    brickH        = 25.0f;
    brickSpace    = 5.0f;

    startLives    = 3;
    maxGameTime   = 120;
}

void Game::InitBricks() {
    bricks.clear();
    float startX = (screenWidth - (brickCols * (brickW + brickSpace))) / 2;

    Color colors[] = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
    for (int row = 0; row < brickRows; row++) {
        for (int col = 0; col < brickCols; col++) {
            float x = startX + col * (brickW + brickSpace);
            float y = 60 + row * (brickH + brickSpace);
            bricks.emplace_back(x, y, brickW, brickH, colors[row % 6], 10);
        }
    }
}

void Game::ResetGame() {
    playerLife = menuLives;
    score = 0;
    gameTime = 0.0f;
    ballServed = false;

    ballSpeedX = menuBallSpeed;
    ballSpeedY = -menuBallSpeed;
    paddle.SetSpeed(menuPaddleSpeed);

    brickRows = menuBrickRows;
    InitBricks();

    ball.Reset({paddle.GetRect().x + paddle.GetRect().width * 0.5f, 530.0f}, {0, 0});
}
// ==============================================
// ?? ?? ?? 三个缺失函数补完
// ==============================================

void Game::Run() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        stateMachine->UpdateCurrentState(dt);
        stateMachine->DrawCurrentState();
    }
    CloseWindow();
}

void Game::UpdateGamePlay(float dt) {
    gameTime += dt;
    if (gameTime >= maxGameTime) return;

    paddle.Move(screenWidth);

    if (!ballServed) {
        ball.Reset({paddle.GetRect().x + paddle.GetRect().width * 0.5f, 530.0f}, {0.0f, 0.0f});
        if (IsKeyPressed(KEY_SPACE)) {
            ball.Reset({(float)screenWidth/2, 530.0f}, {ballSpeedX, ballSpeedY});
            ballServed = true;
        }
    } else {
        ball.Move();
        ball.BounceEdge(screenWidth, screenHeight);
        ball.CheckPaddleCollision(paddle.GetRect());
    }

    int active = 0;
    for (auto& b : bricks) {
        if (b.IsActive()) {
            active++;
            if (ballServed && ball.CheckBrickCollision(b.GetRect())) {
                b.SetActive(false);
                score += b.GetScoreValue();
            }
        }
    }

    if (active == 0) return;

    if (ballServed && ball.CheckBottomDeath(screenHeight)) {
        playerLife--;
        if (playerLife <= 0) return;
        else {
            ball.Reset({(float)screenWidth/2, 530.0f}, {0,0});
            ballServed = false;
        }
    }
}
void Game::DrawGamePlay() {
    ball.Draw();
    paddle.Draw();
    for (auto& b : bricks) b.Draw();

    DrawText(TextFormat("LIFE: %d", playerLife), 20, 10, 20, MAROON);
    DrawText(TextFormat("SCORE: %d", score), screenWidth/2 - 60, 10, 20, GOLD);

    if (!ballServed)
        DrawText("PRESS SPACE TO SERVE", screenWidth/2 - 180, screenHeight/2, 30, BLUE);

    // ======================
    // ?? 开启碰撞调试
    // ======================
    ball.DrawCollisionDebug();
}  


bool Game::IsGameOver() {
    if (gameTime >= maxGameTime) return true;
    if (playerLife <= 0) return true;

    int active = 0;
    for (auto& b : bricks) if (b.IsActive()) active++;
    return active == 0;
}
