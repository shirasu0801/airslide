#pragma once

#include "Constants.h"
#include "Types.h"
#include "../entities/Puck.h"
#include "../entities/Mallet.h"
#include "../physics/PhysicsEngine.h"

namespace AirHockey {

class GameEngine {
private:
    GameState state;
    AILevel aiLevel;

    Puck puck;
    Mallet playerMallet;
    Mallet cpuMallet;

    int playerScore;
    int cpuScore;

    float goalPauseTimer;
    int lastScorer; // 0=none, 1=player, 2=cpu

    Vector2D playerMalletPrevPos;

public:
    GameEngine()
        : state(GameState::Menu),
          aiLevel(AILevel::Intermediate),
          puck(),
          playerMallet(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.8f, FIELD_HEIGHT / 2.0f, FIELD_HEIGHT),
          cpuMallet(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.2f, 0.0f, FIELD_HEIGHT / 2.0f),
          playerScore(0),
          cpuScore(0),
          goalPauseTimer(0.0f),
          lastScorer(0),
          playerMalletPrevPos(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.8f) {}

    // ゲーム状態
    void startGame(AILevel level) {
        aiLevel = level;
        playerScore = 0;
        cpuScore = 0;
        resetRound(0);
        state = GameState::Playing;
    }

    void resetRound(int scorer) {
        lastScorer = scorer;

        // パック位置：得点した側に有利なリセット
        if (scorer == 1) {
            // プレイヤーが得点 → CPUがサーブ
            puck.resetToCPUSide();
        } else if (scorer == 2) {
            // CPUが得点 → プレイヤーがサーブ
            puck.resetToPlayerSide();
        } else {
            // 初期状態 → 中央
            puck.reset();
        }

        // マレットリセット
        playerMallet.reset(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.8f);
        cpuMallet.reset(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.2f);
        playerMalletPrevPos = playerMallet.getPosition();
    }

    void update(float dt) {
        switch (state) {
            case GameState::Playing:
                updatePlaying(dt);
                break;

            case GameState::GoalScored:
                updateGoalPause(dt);
                break;

            case GameState::Menu:
            case GameState::GameOver:
                // 入力待ち
                break;
        }
    }

    void updatePlaying(float dt) {
        // プレイヤーマレットの速度計算
        playerMallet.calculateVelocityFromMovement(playerMalletPrevPos, dt);
        playerMalletPrevPos = playerMallet.getPosition();

        // 物理更新
        int goalResult = PhysicsEngine::update(puck, playerMallet, cpuMallet, dt);

        // ゴール判定
        if (goalResult == 1) {
            // プレイヤー得点
            playerScore++;
            onGoalScored(1);
        } else if (goalResult == 2) {
            // CPU得点
            cpuScore++;
            onGoalScored(2);
        }
    }

    void onGoalScored(int scorer) {
        if (playerScore >= WINNING_SCORE || cpuScore >= WINNING_SCORE) {
            state = GameState::GameOver;
        } else {
            state = GameState::GoalScored;
            goalPauseTimer = GOAL_PAUSE_TIME;
            lastScorer = scorer;
        }
    }

    void updateGoalPause(float dt) {
        goalPauseTimer -= dt;
        if (goalPauseTimer <= 0.0f) {
            resetRound(lastScorer);
            state = GameState::Playing;
        }
    }

    // 入力
    void setPlayerMalletTarget(float x, float y) {
        playerMallet.setPositionDirect(x, y);
    }

    // CPUマレット制御（AIから呼び出し）
    void setCPUMalletTarget(float x, float y) {
        cpuMallet.setTargetPosition(x, y);
    }

    void updateCPUMallet(float speed, float dt) {
        cpuMallet.moveToTarget(speed, dt);
    }

    // Getters
    GameState getState() const { return state; }
    AILevel getAILevel() const { return aiLevel; }
    int getPlayerScore() const { return playerScore; }
    int getCPUScore() const { return cpuScore; }
    int getLastScorer() const { return lastScorer; }
    bool isPlayerWinner() const { return playerScore >= WINNING_SCORE; }

    const Puck& getPuck() const { return puck; }
    const Mallet& getPlayerMallet() const { return playerMallet; }
    const Mallet& getCPUMallet() const { return cpuMallet; }

    Puck& getPuckMutable() { return puck; }
    Mallet& getPlayerMalletMutable() { return playerMallet; }
    Mallet& getCPUMalletMutable() { return cpuMallet; }

    void setState(GameState s) { state = s; }
    void setAILevel(AILevel level) { aiLevel = level; }
};

} // namespace AirHockey
