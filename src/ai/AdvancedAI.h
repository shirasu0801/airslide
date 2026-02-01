#pragma once

#include "AIStrategy.h"
#include "../core/Constants.h"
#include <random>
#include <cmath>

namespace AirHockey {

class AdvancedAI : public AIStrategy {
private:
    float reactionTimer;
    Vector2D lastTarget;
    std::mt19937 rng;
    std::uniform_real_distribution<float> errorDist;
    bool isAttacking;

public:
    AdvancedAI()
        : reactionTimer(0.0f),
          lastTarget(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.2f),
          rng(std::random_device{}()),
          errorDist(-AI::ADVANCED_ERROR, AI::ADVANCED_ERROR),
          isAttacking(false) {}

    // パックの到達位置を高精度予測（壁反射複数回考慮）
    Vector2D predictPuckPosition(const Puck& puck, float targetY, int maxBounces = 3) {
        Vector2D pos = puck.getPosition();
        Vector2D vel = puck.getVelocity();

        if (std::abs(vel.y) < 1.0f) {
            return pos;
        }

        float currentY = pos.y;
        float currentX = pos.x;
        float velX = vel.x;
        float velY = vel.y;

        // 目標Y位置に向かっているか確認
        if ((velY > 0 && targetY < currentY) || (velY < 0 && targetY > currentY)) {
            return pos;
        }

        int bounces = 0;
        while (bounces < maxBounces) {
            // 目標Y位置までの時間
            float timeToReach = (targetY - currentY) / velY;

            if (timeToReach < 0) {
                break;
            }

            // X位置予測
            float predictedX = currentX + velX * timeToReach;

            // 壁に到達するまでの時間
            float timeToWall = 1e9f;
            if (velX > 0) {
                timeToWall = (FIELD_WIDTH - PUCK_RADIUS - currentX) / velX;
            } else if (velX < 0) {
                timeToWall = (PUCK_RADIUS - currentX) / velX;
            }

            // 壁に先に到達する場合
            if (timeToWall < timeToReach && timeToWall > 0) {
                // 壁で反射
                currentX += velX * timeToWall;
                currentY += velY * timeToWall;
                velX = -velX * WALL_RESTITUTION;
                velY *= WALL_RESTITUTION;
                bounces++;
            } else {
                // 目標位置に到達
                predictedX = std::max(PUCK_RADIUS, std::min(predictedX, FIELD_WIDTH - PUCK_RADIUS));
                return Vector2D(predictedX, targetY);
            }
        }

        // 最大バウンス後の位置
        float finalX = std::max(PUCK_RADIUS, std::min(currentX, FIELD_WIDTH - PUCK_RADIUS));
        return Vector2D(finalX, currentY);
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
            reactionTimer = AI::ADVANCED_REACTION_DELAY;

            Vector2D puckPos = puck.getPosition();
            Vector2D puckVel = puck.getVelocity();
            Vector2D malletPos = cpuMallet.getPosition();

            // パックがCPUエリア内（攻撃チャンス）
            if (puckPos.y < FIELD_HEIGHT * 0.48f) {
                isAttacking = true;

                float targetY = puckPos.y - MALLET_RADIUS - PUCK_RADIUS - 5.0f;
                float targetX = puckPos.x;

                // 壁際の場合は中央寄りからアプローチして斜めに打つ
                if (isPuckNearWall(puckPos)) {
                    if (puckPos.x < FIELD_WIDTH * 0.3f) {
                        targetX = puckPos.x + MALLET_RADIUS * 2.0f;
                    } else if (puckPos.x > FIELD_WIDTH * 0.7f) {
                        targetX = puckPos.x - MALLET_RADIUS * 2.0f;
                    }
                    if (puckPos.y < MALLET_RADIUS + PUCK_RADIUS + 30.0f) {
                        // 上の壁際: 中央に戻って待機
                        targetY = MALLET_RADIUS + 10.0f;
                        targetX = FIELD_WIDTH / 2.0f;
                    }
                }

                lastTarget = Vector2D(targetX + errorDist(rng), targetY);

                // パックに十分近い場合は直接狙う（壁際でない場合のみ）
                float distToPuck = malletPos.distanceTo(puckPos);
                if (distToPuck < MALLET_RADIUS + PUCK_RADIUS + 30.0f && !isPuckNearWall(puckPos)) {
                    lastTarget = puckPos;
                }
            }
            // パックがCPU側に向かっている（防御）
            else if (puckVel.y < -100.0f && puckPos.y < FIELD_HEIGHT * 0.75f) {
                Vector2D predicted = predictPuckPosition(puck, FIELD_HEIGHT * 0.1f);
                lastTarget = Vector2D(predicted.x + errorDist(rng), predicted.y);
                isAttacking = false;
            }
            // パックがプレイヤー側
            else {
                float trackX = puckPos.x;
                trackX = std::max(FIELD_WIDTH * 0.2f, std::min(trackX, FIELD_WIDTH * 0.8f));
                lastTarget = Vector2D(trackX, FIELD_HEIGHT * 0.2f);
                isAttacking = false;
            }

            // 境界制限
            lastTarget.x = std::max(MALLET_RADIUS, std::min(lastTarget.x, FIELD_WIDTH - MALLET_RADIUS));
            lastTarget.y = std::max(MALLET_RADIUS, std::min(lastTarget.y, FIELD_HEIGHT / 2.0f - MALLET_RADIUS));
        }

        return lastTarget;
    }

    float getMoveSpeed() const override {
        return AI::ADVANCED_SPEED;
    }

    float getReactionDelay() const override {
        return AI::ADVANCED_REACTION_DELAY;
    }
};

} // namespace AirHockey
