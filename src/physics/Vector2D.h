#pragma once

#include <cmath>

namespace AirHockey {

class Vector2D {
public:
    float x;
    float y;

    Vector2D() : x(0.0f), y(0.0f) {}
    Vector2D(float x, float y) : x(x), y(y) {}

    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }

    Vector2D operator-(const Vector2D& other) const {
        return Vector2D(x - other.x, y - other.y);
    }

    Vector2D operator*(float scalar) const {
        return Vector2D(x * scalar, y * scalar);
    }

    Vector2D operator/(float scalar) const {
        return Vector2D(x / scalar, y / scalar);
    }

    Vector2D& operator+=(const Vector2D& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    Vector2D& operator-=(const Vector2D& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    Vector2D& operator*=(float scalar) {
        x *= scalar;
        y *= scalar;
        return *this;
    }

    float dot(const Vector2D& other) const {
        return x * other.x + y * other.y;
    }

    float lengthSquared() const {
        return x * x + y * y;
    }

    float length() const {
        return std::sqrt(lengthSquared());
    }

    Vector2D normalized() const {
        float len = length();
        if (len > 0.0001f) {
            return *this / len;
        }
        return Vector2D(0.0f, 0.0f);
    }

    void normalize() {
        float len = length();
        if (len > 0.0001f) {
            x /= len;
            y /= len;
        }
    }

    float distanceTo(const Vector2D& other) const {
        return (*this - other).length();
    }

    float distanceSquaredTo(const Vector2D& other) const {
        return (*this - other).lengthSquared();
    }

    void clampLength(float maxLength) {
        float len = length();
        if (len > maxLength) {
            *this = normalized() * maxLength;
        }
    }

    static Vector2D lerp(const Vector2D& a, const Vector2D& b, float t) {
        return a + (b - a) * t;
    }
};

} // namespace AirHockey
