#pragma once
#include <enet/enet.h>

// 玩家输入
struct InputData {
    bool left, right, space, p, l, esc;
};

// 游戏同步状态（主机 → 客户端）
struct GameState {
    float paddleX;
    float ballX, ballY;
    float velX, velY;
    int score;
    int life;
    int level;
    bool isPaused;
};

enum PacketType {
    PACKET_INPUT,
    PACKET_GAMESTATE
};