#pragma once

#include "CollisionDetector.h"
#include "../entities/Puck.h"
#include "../entities/Mallet.h"
#include "../core/Constants.h"

namespace AirHockey {

class PhysicsEngine {
public:
    // パックが壁際にいるかチェック
    static bool isPuckNearWall(const Puck& puck, float margin = 10.0f) {
        Vector2D pos = puck.getPosition();
        float r = puck.getRadius();
        return pos.x - r < margin || pos.x + r > FIELD_WIDTH - margin ||
               pos.y - r < margin || pos.y + r > FIELD_HEIGHT - margin;
    }

    // パックとマレットの衝突処理
    static void resolveMalletPuckCollision(Mallet& mallet, Puck& puck, bool isPuckAtWall) {
        CollisionResult result = CollisionDetector::checkCircleCollision(mallet, puck);

        if (result.collided) {
            // 位置補正（めり込み解消）- 壁際では多めに押し出す
            float pushFactor = isPuckAtWall ? 1.5f : 1.0f;
            Vector2D puckPos = puck.getPosition();
            puckPos = puckPos + result.normal * (result.penetration * pushFactor + 1.0f);
            puck.setPosition(puckPos);

            // 相対速度
            Vector2D relVel = puck.getVelocity() - mallet.getVelocity();
            float relVelNormal = relVel.dot(result.normal);

            // 離れる方向に動いている場合でも、壁際なら少し押す
            if (relVelNormal > 0 && !isPuckAtWall) {
                return;
            }

            // 運動量保存則に基づく衝突応答
            float e = MALLET_RESTITUTION;
            float m1 = mallet.getMass();
            float m2 = puck.getMass();

            float j = -(1.0f + e) * relVelNormal / (1.0f / m1 + 1.0f / m2);

            // 壁際では最小インパルスを保証
            if (isPuckAtWall && std::abs(j) < 50.0f) {
                j = (j < 0) ? -50.0f : 50.0f;
            }

            Vector2D impulse = result.normal * j;

            // パックの速度更新
            Vector2D newPuckVel = puck.getVelocity() + impulse / m2;

            // 壁際でスタックしている場合、中央方向への速度を追加
            if (isPuckAtWall && newPuckVel.length() < 50.0f) {
                Vector2D toCenter = Vector2D(FIELD_WIDTH / 2.0f, FIELD_HEIGHT / 2.0f) - puck.getPosition();
                toCenter.normalize();
                newPuckVel = newPuckVel + toCenter * 100.0f;
            }

            newPuckVel.clampLength(PUCK_MAX_SPEED);
            puck.setVelocity(newPuckVel);
        }
    }

    // 壁との衝突処理
    static void resolveWallCollision(Puck& puck) {
        CollisionDetector::checkWallCollision(puck);
    }

    // パックを壁から押し出す（スタック防止）
    static void ensurePuckNotInWall(Puck& puck) {
        Vector2D pos = puck.getPosition();
        float r = puck.getRadius();
        bool adjusted = false;

        if (pos.x - r < 0) {
            pos.x = r + 1.0f;
            adjusted = true;
        } else if (pos.x + r > FIELD_WIDTH) {
            pos.x = FIELD_WIDTH - r - 1.0f;
            adjusted = true;
        }

        // ゴール外の壁のみ
        bool inGoalX = pos.x > GOAL_X_START && pos.x < GOAL_X_END;
        if (pos.y - r < 0 && !inGoalX) {
            pos.y = r + 1.0f;
            adjusted = true;
        } else if (pos.y + r > FIELD_HEIGHT && !inGoalX) {
            pos.y = FIELD_HEIGHT - r - 1.0f;
            adjusted = true;
        }

        if (adjusted) {
            puck.setPosition(pos);
        }
    }

    // ゴール判定
    static int checkGoal(const Puck& puck) {
        return CollisionDetector::checkGoal(puck);
    }

    // フルフィジックスステップ
    static int update(Puck& puck, Mallet& playerMallet, Mallet& cpuMallet, float dt) {
        // パック更新
        puck.update(dt);

        // 壁衝突（1回目）
        resolveWallCollision(puck);

        // 壁際判定
        bool nearWall = isPuckNearWall(puck);

        // マレット衝突
        resolveMalletPuckCollision(playerMallet, puck, nearWall);
        resolveMalletPuckCollision(cpuMallet, puck, nearWall);

        // 壁衝突（2回目 - マレットに押された後の補正）
        resolveWallCollision(puck);

        // 最終的に壁に食い込んでいないか確認
        ensurePuckNotInWall(puck);

        // ゴール判定
        return checkGoal(puck);
    }
};

} // namespace AirHockey
