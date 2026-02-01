#pragma once

#include "Vector2D.h"
#include "../entities/Entity.h"
#include "../entities/Puck.h"
#include "../entities/Mallet.h"
#include "../core/Constants.h"

namespace AirHockey {

struct CollisionResult {
    bool collided;
    Vector2D normal;
    float penetration;
};

class CollisionDetector {
public:
    // 円同士の衝突検出
    static CollisionResult checkCircleCollision(const Entity& a, const Entity& b) {
        CollisionResult result;
        result.collided = false;

        Vector2D diff = b.getPosition() - a.getPosition();
        float distance = diff.length();
        float radiusSum = a.getRadius() + b.getRadius();

        if (distance < radiusSum && distance > 0.0001f) {
            result.collided = true;
            result.normal = diff.normalized();
            result.penetration = radiusSum - distance;
        }

        return result;
    }

    // パックと壁の衝突検出
    static void checkWallCollision(Puck& puck) {
        Vector2D pos = puck.getPosition();
        Vector2D vel = puck.getVelocity();
        float r = puck.getRadius();
        bool collided = false;

        // 左壁
        if (pos.x - r < 0) {
            pos.x = r;
            vel.x = -vel.x * WALL_RESTITUTION;
            collided = true;
        }
        // 右壁
        else if (pos.x + r > FIELD_WIDTH) {
            pos.x = FIELD_WIDTH - r;
            vel.x = -vel.x * WALL_RESTITUTION;
            collided = true;
        }

        // 上壁（ゴール部分を除く）
        if (pos.y - r < 0) {
            if (pos.x < GOAL_X_START || pos.x > GOAL_X_END) {
                // ゴール外の壁
                pos.y = r;
                vel.y = -vel.y * WALL_RESTITUTION;
                collided = true;
            }
        }
        // 下壁（ゴール部分を除く）
        else if (pos.y + r > FIELD_HEIGHT) {
            if (pos.x < GOAL_X_START || pos.x > GOAL_X_END) {
                // ゴール外の壁
                pos.y = FIELD_HEIGHT - r;
                vel.y = -vel.y * WALL_RESTITUTION;
                collided = true;
            }
        }

        // ゴールポスト（上側）
        if (pos.y - r < 0 && pos.y > -r * 2) {
            // 左ポスト
            if (pos.x >= GOAL_X_START - r && pos.x <= GOAL_X_START) {
                pos.x = GOAL_X_START - r;
                vel.x = -std::abs(vel.x) * WALL_RESTITUTION;
            }
            // 右ポスト
            else if (pos.x >= GOAL_X_END && pos.x <= GOAL_X_END + r) {
                pos.x = GOAL_X_END + r;
                vel.x = std::abs(vel.x) * WALL_RESTITUTION;
            }
        }

        // ゴールポスト（下側）
        if (pos.y + r > FIELD_HEIGHT && pos.y < FIELD_HEIGHT + r * 2) {
            // 左ポスト
            if (pos.x >= GOAL_X_START - r && pos.x <= GOAL_X_START) {
                pos.x = GOAL_X_START - r;
                vel.x = -std::abs(vel.x) * WALL_RESTITUTION;
            }
            // 右ポスト
            else if (pos.x >= GOAL_X_END && pos.x <= GOAL_X_END + r) {
                pos.x = GOAL_X_END + r;
                vel.x = std::abs(vel.x) * WALL_RESTITUTION;
            }
        }

        if (collided) {
            puck.setPosition(pos);
            puck.setVelocity(vel);
        }
    }

    // ゴール判定
    static int checkGoal(const Puck& puck) {
        Vector2D pos = puck.getPosition();
        float r = puck.getRadius();

        // ゴールのX範囲内にあるか
        bool inGoalX = pos.x > GOAL_X_START && pos.x < GOAL_X_END;

        // CPUゴール（上側）：プレイヤーの得点
        if (pos.y - r < 0 && inGoalX) {
            return 1; // プレイヤー得点
        }
        // プレイヤーゴール（下側）：CPUの得点
        else if (pos.y + r > FIELD_HEIGHT && inGoalX) {
            return 2; // CPU得点
        }

        return 0; // ゴールなし
    }
};

} // namespace AirHockey
