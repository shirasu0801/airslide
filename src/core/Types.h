#pragma once

namespace AirHockey {

enum class GameState {
    Menu,
    Playing,
    GoalScored,
    GameOver
};

enum class AILevel {
    Beginner,
    Intermediate,
    Advanced
};

enum class Player {
    Human,  // 下側（プレイヤー）
    CPU     // 上側（CPU）
};

} // namespace AirHockey
