#pragma once

#include "AIStrategy.h"
#include "../core/Constants.h"
#include <random>
#include <cmath>

namespace AirHockey {

class IntermediateAI : public AIStrategy {
private:
    float reactionTimer;
    Vector2D lastTarget;
    std::mt19937 rng;
    std::uniform_real_distribution<float> errorDist;

public:
    IntermediateAI()
        : reactionTimer(0.0f),
          lastTarget(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.2f),
          rng(std::random_device{}()),
          errorDist(-AI::INTERMEDIATE_ERROR, AI::INTERMEDIATE_ERROR) {}

    // パックの到達位置を線形予測（壁反射1回考慮）
    Vector2D predictPuckPosition(const Puck& puck, float targetY) {
        Vector2D pos = puck.getPosition();
        Vector2D vel = puck.getVelocity();

        if (std::abs(vel.y) < 1.0f) {
            return pos;
        }

        // 目標Y位置までの時間
        float timeToReach = (targetY - pos.y) / vel.y;

        if (timeToReach < 0) {
            return pos;
        }

        // X位置予測
        float predictedX = pos.x + vel.x * timeToReach;

        // 壁反射処理（1回）
        if (predictedX < PUCK_RADIUS) {
            predictedX = PUCK_RADIUS + (PUCK_RADIUS - predictedX);
        } else if (predictedX > FIELD_WIDTH - PUCK_RADIUS) {
            predictedX = (FIELD_WIDTH - PUCK_RADIUS) - (predictedX - (FIELD_WIDTH - PUCK_RADIUS));
        }

        // 範囲制限
        predictedX = std::max(PUCK_RADIUS, std::min(predictedX, FIELD_WIDTH - PUCK_RADIUS));

        return Vector2D(predictedX, targetY);
    }

    // パックが壁際かどうか判定
    bool isPuckNearWall(const Vector2D& puckPos) const {
        float margin = PUCK_RADIUS + MALLET_RADIUS + 20.0f;
        return puckPos.x < margin || puckPos.x > FIELD_WIDTH - margin ||
               puckPos.y < margin;
    }

    Vector2D calculateTargetPosition(
        const Puck& puck,
        const Mallet& cpuMallet,
        float dt
    ) override {
        reactionTimer -= dt;

        if (reactionTimer <= 0.0f) {
            reactionTimer = AI::INTERMEDIATE_REACTION_DELAY;

            Vector2D puckPos = puck.getPosition();
            Vector2D puckVel = puck.getVelocity();

            // パックがCPUエリア内にある場合は攻撃
            if (puckPos.y < FIELD_HEIGHT * 0.45f) {
                float targetY = puckPos.y - MALLET_RADIUS - PUCK_RADIUS - 10.0f;
                float targetX = puckPos.x;

                // 壁際の場合は中央寄りからアプローチ
                if (isPuckNearWall(puckPos)) {
                    if (puckPos.x < FIELD_WIDTH * 0.3f) {
                        targetX = puckPos.x + MALLET_RADIUS * 1.5f;
                    } else if (puckPos.x > FIELD_WIDTH * 0.7f) {
                        targetX = puckPos.x - MALLET_RADIUS * 1.5f;
                    }
                    if (puckPos.y < MALLET_RADIUS + PUCK_RADIUS + 30.0f) {
                        targetY = MALLET_RADIUS + 10.0f;
                        targetX = FIELD_WIDTH / 2.0f;
                    }
                }

                lastTarget = Vector2D(targetX + errorDist(rng), targetY);
            }
            // パックがCPU側に向かっている
            else if (puckVel.y < -50.0f && puckPos.y < FIELD_HEIGHT * 0.7f) {
                Vector2D predicted = predictPuckPosition(puck, FIELD_HEIGHT * 0.15f);
                lastTarget = Vector2D(
                    predicted.x + errorDist(rng),
                    predicted.y + errorDist(rng) * 0.5f
                );
            }
            // それ以外
            else {
                float homeX = FIELD_WIDTH / 2.0f;
                if (puckPos.x < FIELD_WIDTH * 0.4f) {
                    homeX = FIELD_WIDTH * 0.35f;
                } else if (puckPos.x > FIELD_WIDTH * 0.6f) {
                    homeX = FIELD_WIDTH * 0.65f;
                }
                lastTarget = Vector2D(homeX, FIELD_HEIGHT * 0.25f);
            }

            // 境界制限
            lastTarget.x = std::max(MALLET_RADIUS, std::min(lastTarget.x, FIELD_WIDTH - MALLET_RADIUS));
            lastTarget.y = std::max(MALLET_RADIUS, std::min(lastTarget.y, FIELD_HEIGHT / 2.0f - MALLET_RADIUS));
        }

        return lastTarget;
    }

    float getMoveSpeed() const override {
        return AI::INTERMEDIATE_SPEED;
    }

    float getReactionDelay() const override {
        return AI::INTERMEDIATE_REACTION_DELAY;
    }
};

} // namespace AirHockey
