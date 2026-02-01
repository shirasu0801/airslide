#pragma once

#include "../physics/Vector2D.h"

namespace AirHockey {

class Entity {
protected:
    Vector2D position;
    Vector2D velocity;
    float radius;
    float mass;

public:
    Entity(float x, float y, float radius, float mass)
        : position(x, y), velocity(0.0f, 0.0f), radius(radius), mass(mass) {}

    virtual ~Entity() = default;

    // Getters
    const Vector2D& getPosition() const { return position; }
    const Vector2D& getVelocity() const { return velocity; }
    float getRadius() const { return radius; }
    float getMass() const { return mass; }
    float getX() const { return position.x; }
    float getY() const { return position.y; }
    float getVelX() const { return velocity.x; }
    float getVelY() const { return velocity.y; }

    // Setters
    void setPosition(float x, float y) { position = Vector2D(x, y); }
    void setPosition(const Vector2D& pos) { position = pos; }
    void setVelocity(float vx, float vy) { velocity = Vector2D(vx, vy); }
    void setVelocity(const Vector2D& vel) { velocity = vel; }

    // Update
    virtual void update(float dt) {
        position += velocity * dt;
    }

    // Collision check
    bool isCollidingWith(const Entity& other) const {
        float distSq = position.distanceSquaredTo(other.position);
        float radiusSum = radius + other.radius;
        return distSq <= radiusSum * radiusSum;
    }
};

} // namespace AirHockey
