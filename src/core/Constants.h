#pragma once

namespace AirHockey {

// フィールドサイズ
constexpr float FIELD_WIDTH = 800.0f;
constexpr float FIELD_HEIGHT = 600.0f;

// ゴールサイズ（X座標範囲）
constexpr float GOAL_WIDTH = 150.0f;
constexpr float GOAL_X_START = (FIELD_WIDTH - GOAL_WIDTH) / 2.0f;
constexpr float GOAL_X_END = GOAL_X_START + GOAL_WIDTH;

// パック
constexpr float PUCK_RADIUS = 20.0f;
constexpr float PUCK_MASS = 1.0f;
constexpr float PUCK_MAX_SPEED = 1500.0f;

// マレット
constexpr float MALLET_RADIUS = 30.0f;
constexpr float MALLET_MASS = 2.0f;
constexpr float MALLET_MAX_SPEED = 800.0f;

// 物理定数
constexpr float FRICTION = 0.995f;
constexpr float WALL_RESTITUTION = 0.9f;
constexpr float MALLET_RESTITUTION = 1.1f;

// ゲーム設定
constexpr int WINNING_SCORE = 7;
constexpr float GOAL_PAUSE_TIME = 1.5f;
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

// AI設定
namespace AI {
    // 初級
    constexpr float BEGINNER_REACTION_DELAY = 0.3f;
    constexpr float BEGINNER_SPEED = 300.0f;
    constexpr float BEGINNER_ERROR = 50.0f;

    // 中級
    constexpr float INTERMEDIATE_REACTION_DELAY = 0.15f;
    constexpr float INTERMEDIATE_SPEED = 500.0f;
    constexpr float INTERMEDIATE_ERROR = 20.0f;

    // 上級
    constexpr float ADVANCED_REACTION_DELAY = 0.05f;
    constexpr float ADVANCED_SPEED = 700.0f;
    constexpr float ADVANCED_ERROR = 5.0f;
}

} // namespace AirHockey
