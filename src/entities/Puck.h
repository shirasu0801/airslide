#pragma once

#include "Entity.h"
#include "../core/Constants.h"

namespace AirHockey {

class Puck : public Entity {
public:
    Puck()
        : Entity(FIELD_WIDTH / 2.0f, FIELD_HEIGHT / 2.0f, PUCK_RADIUS, PUCK_MASS) {}

    void update(float dt) override {
        // 摩擦を適用
        velocity *= FRICTION;

        // 速度制限
        velocity.clampLength(PUCK_MAX_SPEED);

        // 位置更新
        Entity::update(dt);
    }

    void reset() {
        position = Vector2D(FIELD_WIDTH / 2.0f, FIELD_HEIGHT / 2.0f);
        velocity = Vector2D(0.0f, 0.0f);
    }

    void resetToPlayerSide() {
        position = Vector2D(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.75f);
        velocity = Vector2D(0.0f, 0.0f);
    }

    void resetToCPUSide() {
        position = Vector2D(FIELD_WIDTH / 2.0f, FIELD_HEIGHT * 0.25f);
        velocity = Vector2D(0.0f, 0.0f);
    }
};

} // namespace AirHockey
