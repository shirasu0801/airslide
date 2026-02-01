#include <emscripten/bind.h>
#include "../core/GameEngine.h"
#include "../ai/AIController.h"

using namespace emscripten;
using namespace AirHockey;

// グローバルインスタンス
static GameEngine* g_engine = nullptr;
static AIController* g_aiController = nullptr;

// 初期化
void initEngine() {
    if (g_engine) delete g_engine;
    if (g_aiController) delete g_aiController;

    g_engine = new GameEngine();
    g_aiController = new AIController();
}

// クリーンアップ
void destroyEngine() {
    delete g_engine;
    delete g_aiController;
    g_engine = nullptr;
    g_aiController = nullptr;
}

// ゲーム開始
void startGame(int aiLevel) {
    if (!g_engine || !g_aiController) return;

    AILevel level;
    switch (aiLevel) {
        case 0: level = AILevel::Beginner; break;
        case 1: level = AILevel::Intermediate; break;
        case 2: level = AILevel::Advanced; break;
        default: level = AILevel::Intermediate; break;
    }

    g_engine->startGame(level);
    g_aiController->setLevel(level);
}

// ゲーム更新
void updateGame(float dt) {
    if (!g_engine || !g_aiController) return;

    if (g_engine->getState() == GameState::Playing) {
        // AI更新
        g_aiController->update(*g_engine, dt);
    }

    // ゲームエンジン更新
    g_engine->update(dt);
}

// プレイヤー入力
void setPlayerPosition(float x, float y) {
    if (!g_engine) return;
    g_engine->setPlayerMalletTarget(x, y);
}

// 状態取得
int getGameState() {
    if (!g_engine) return 0;
    return static_cast<int>(g_engine->getState());
}

int getPlayerScore() {
    if (!g_engine) return 0;
    return g_engine->getPlayerScore();
}

int getCPUScore() {
    if (!g_engine) return 0;
    return g_engine->getCPUScore();
}

bool isPlayerWinner() {
    if (!g_engine) return false;
    return g_engine->isPlayerWinner();
}

int getLastScorer() {
    if (!g_engine) return 0;
    return g_engine->getLastScorer();
}

// パック情報
float getPuckX() {
    if (!g_engine) return 0.0f;
    return g_engine->getPuck().getX();
}

float getPuckY() {
    if (!g_engine) return 0.0f;
    return g_engine->getPuck().getY();
}

float getPuckRadius() {
    return PUCK_RADIUS;
}

// プレイヤーマレット情報
float getPlayerMalletX() {
    if (!g_engine) return 0.0f;
    return g_engine->getPlayerMallet().getX();
}

float getPlayerMalletY() {
    if (!g_engine) return 0.0f;
    return g_engine->getPlayerMallet().getY();
}

// CPUマレット情報
float getCPUMalletX() {
    if (!g_engine) return 0.0f;
    return g_engine->getCPUMallet().getX();
}

float getCPUMalletY() {
    if (!g_engine) return 0.0f;
    return g_engine->getCPUMallet().getY();
}

float getMalletRadius() {
    return MALLET_RADIUS;
}

// フィールド情報
float getFieldWidth() {
    return FIELD_WIDTH;
}

float getFieldHeight() {
    return FIELD_HEIGHT;
}

float getGoalWidth() {
    return GOAL_WIDTH;
}

int getWinningScore() {
    return WINNING_SCORE;
}

// Emscripten バインディング
EMSCRIPTEN_BINDINGS(air_hockey) {
    function("initEngine", &initEngine);
    function("destroyEngine", &destroyEngine);
    function("startGame", &startGame);
    function("updateGame", &updateGame);
    function("setPlayerPosition", &setPlayerPosition);

    function("getGameState", &getGameState);
    function("getPlayerScore", &getPlayerScore);
    function("getCPUScore", &getCPUScore);
    function("isPlayerWinner", &isPlayerWinner);
    function("getLastScorer", &getLastScorer);

    function("getPuckX", &getPuckX);
    function("getPuckY", &getPuckY);
    function("getPuckRadius", &getPuckRadius);

    function("getPlayerMalletX", &getPlayerMalletX);
    function("getPlayerMalletY", &getPlayerMalletY);
    function("getCPUMalletX", &getCPUMalletX);
    function("getCPUMalletY", &getCPUMalletY);
    function("getMalletRadius", &getMalletRadius);

    function("getFieldWidth", &getFieldWidth);
    function("getFieldHeight", &getFieldHeight);
    function("getGoalWidth", &getGoalWidth);
    function("getWinningScore", &getWinningScore);
}
