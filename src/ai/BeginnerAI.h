#pragma once

#include "AIStrategy.h"
#include "../core/Constants.h"
#include <random>

namespace AirHockey {

class BeginnerAI : public AIStrategy {
private:
    float reactionTimer;
    Vector2D lastTarget;
    std::mt19937 rng;
    std::uniform_real_distribution<float> errorDist;

public:
    BeginnerAI()
        : reactionTimer(0.0f),
          lastTarget(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.2f),
          rng(std::random_device{}()),
          errorDist(-AI::BEGINNER_ERROR, AI::BEGINNER_ERROR) {}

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
            reactionTimer = AI::BEGINNER_REACTION_DELAY;

            Vector2D puckPos = puck.getPosition();
            Vector2D puckVel = puck.getVelocity();

            // パックがCPUエリア内にある場合は追跡
            if (puckPos.y < FIELD_HEIGHT * 0.5f) {
                float errorX = errorDist(rng);
                float errorY = errorDist(rng);
                float targetY = puckPos.y - MALLET_RADIUS - PUCK_RADIUS;
                float targetX = puckPos.x;

                // 壁際の場合は中央寄りからアプローチ
                if (isPuckNearWall(puckPos)) {
                    if (puckPos.x < FIELD_WIDTH * 0.3f) {
                        targetX = puckPos.x + MALLET_RADIUS;
                    } else if (puckPos.x > FIELD_WIDTH * 0.7f) {
                        targetX = puckPos.x - MALLET_RADIUS;
                    }
                    if (puckPos.y < MALLET_RADIUS + PUCK_RADIUS + 30.0f) {
                        targetY = MALLET_RADIUS + 10.0f;
                    }
                }

                lastTarget = Vector2D(targetX + errorX, targetY + errorY);
            }
            // パックがCPU側に向かっている
            else if (puckVel.y < 0 && puckPos.y < FIELD_HEIGHT * 0.7f) {
                float errorX = errorDist(rng);
                lastTarget = Vector2D(puckPos.x + errorX, FIELD_HEIGHT * 0.25f);
            } else {
                // ホームポジションに戻る
                lastTarget = Vector2D(
                    FIELD_WIDTH / 2.0f + errorDist(rng) * 0.5f,
                    FIELD_HEIGHT * 0.2f
                );
            }

            // 境界制限
            lastTarget.x = std::max(MALLET_RADIUS, std::min(lastTarget.x, FIELD_WIDTH - MALLET_RADIUS));
            lastTarget.y = std::max(MALLET_RADIUS, std::min(lastTarget.y, FIELD_HEIGHT / 2.0f - MALLET_RADIUS));
        }

        return lastTarget;
    }

    float getMoveSpeed() const override {
        return AI::BEGINNER_SPEED;
    }

    float getReactionDelay() const override {
        return AI::BEGINNER_REACTION_DELAY;
    }
};

} // namespace AirHockey
