#pragma once

#include "Entity.h"
#include "../core/Constants.h"

namespace AirHockey {

class Mallet : public Entity {
private:
    float minY;
    float maxY;
    Vector2D targetPosition;

public:
    Mallet(float x, float y, float minY, float maxY)
        : Entity(x, y, MALLET_RADIUS, MALLET_MASS),
          minY(minY), maxY(maxY), targetPosition(x, y) {}

    void setTargetPosition(float x, float y) {
        targetPosition = Vector2D(x, y);
    }

    void moveToTarget(float maxSpeed, float dt) {
        Vector2D direction = targetPosition - position;
        float distance = direction.length();

        if (distance > 1.0f) {
            direction.normalize();
            float speed = std::min(distance / dt, maxSpeed);
            velocity = direction * speed;
        } else {
            velocity = Vector2D(0.0f, 0.0f);
        }

        // 位置更新
        position += velocity * dt;

        // 境界制限
        constrainToBounds();
    }

    void setPositionDirect(float x, float y) {
        // プレイヤー用：直接位置設定（速度計算用に前の位置を保存）
        Vector2D oldPos = position;
        position = Vector2D(x, y);
        constrainToBounds();
    }

    void calculateVelocityFromMovement(const Vector2D& oldPos, float dt) {
        if (dt > 0.0f) {
            velocity = (position - oldPos) / dt;
            velocity.clampLength(MALLET_MAX_SPEED);
        }
    }

    void constrainToBounds() {
        // X境界
        if (position.x < radius) {
            position.x = radius;
        } else if (position.x > FIELD_WIDTH - radius) {
            position.x = FIELD_WIDTH - radius;
        }

        // Y境界（各プレイヤーのエリア内）
        if (position.y < minY + radius) {
            position.y = minY + radius;
        } else if (position.y > maxY - radius) {
            position.y = maxY - radius;
        }
    }

    void reset(float x, float y) {
        position = Vector2D(x, y);
        velocity = Vector2D(0.0f, 0.0f);
        targetPosition = Vector2D(x, y);
    }

    float getMinY() const { return minY; }
    float getMaxY() const { return maxY; }
};

} // namespace AirHockey
