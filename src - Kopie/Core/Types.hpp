#pragma once
#include <cmath>
#include <cstdint>
#include <algorithm>

namespace core {

struct Vector2 final {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vector2() = default;
    constexpr Vector2(float x, float y) noexcept : x(x), y(y) {}

    constexpr Vector2 operator+(const Vector2& rhs) const noexcept { return { x + rhs.x, y + rhs.y }; }
    constexpr Vector2 operator-(const Vector2& rhs) const noexcept { return { x - rhs.x, y - rhs.y }; }
    constexpr Vector2 operator*(float s) const noexcept { return { x * s, y * s }; }
    constexpr Vector2 operator/(float s) const noexcept { return { x / s, y / s }; }

    constexpr Vector2& operator+=(const Vector2& rhs) noexcept { x += rhs.x; y += rhs.y; return *this; }
    constexpr Vector2& operator-=(const Vector2& rhs) noexcept { x -= rhs.x; y -= rhs.y; return *this; }
    constexpr Vector2& operator*=(float s) noexcept { x *= s; y *= s; return *this; }
    constexpr Vector2& operator/=(float s) noexcept { x /= s; y /= s; return *this; }

    [[nodiscard]] float Length() const noexcept { return std::sqrt(x * x + y * y); }
    [[nodiscard]] float LengthSq() const noexcept { return x * x + y * y; }
    [[nodiscard]] constexpr bool IsZero() const noexcept { return x == 0.0f && y == 0.0f; }
};

struct Vector3 final {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vector3() = default;
    constexpr Vector3(float x, float y, float z) noexcept : x(x), y(y), z(z) {}

    constexpr Vector3 operator+(const Vector3& rhs) const noexcept { return { x + rhs.x, y + rhs.y, z + rhs.z }; }
    constexpr Vector3 operator-(const Vector3& rhs) const noexcept { return { x - rhs.x, y - rhs.y, z - rhs.z }; }
    constexpr Vector3 operator*(float s) const noexcept { return { x * s, y * s, z * s }; }
    constexpr Vector3 operator/(float s) const noexcept { return { x / s, y / s, z / s }; }

    constexpr Vector3& operator+=(const Vector3& rhs) noexcept { x += rhs.x; y += rhs.y; z += rhs.z; return *this; }
    constexpr Vector3& operator-=(const Vector3& rhs) noexcept { x -= rhs.x; y -= rhs.y; z -= rhs.z; return *this; }
    constexpr Vector3& operator*=(float s) noexcept { x *= s; y *= s; z *= s; return *this; }
    constexpr Vector3& operator/=(float s) noexcept { x /= s; y /= s; z /= s; return *this; }

    [[nodiscard]] float Length() const noexcept { return std::sqrt(x * x + y * y + z * z); }
    [[nodiscard]] float LengthSq() const noexcept { return x * x + y * y + z * z; }
    [[nodiscard]] float Dot(const Vector3& rhs) const noexcept { return x * rhs.x + y * rhs.y + z * rhs.z; }
    [[nodiscard]] Vector3 Cross(const Vector3& rhs) const noexcept {
        return {
            y * rhs.z - z * rhs.y,
            z * rhs.x - x * rhs.z,
            x * rhs.y - y * rhs.x
        };
    }
    [[nodiscard]] Vector3 Normalized() const noexcept {
        const float len = Length();
        return (len < 0.0001f) ? *this : *this / len;
    }
    [[nodiscard]] constexpr bool IsZero() const noexcept {
        return x == 0.0f && y == 0.0f && z == 0.0f;
    }
};

struct Matrix4x4 final {
    float m[4][4] = {};

    constexpr Matrix4x4() = default;
};

inline bool WorldToScreen(
    const Vector3& world,
    Vector2& screen,
    const Matrix4x4& matrix,
    float screenW,
    float screenH
) noexcept {
    const float clipX = world.x * matrix.m[0][0] + world.y * matrix.m[0][1]
                      + world.z * matrix.m[0][2] + matrix.m[0][3];
    const float clipY = world.x * matrix.m[1][0] + world.y * matrix.m[1][1]
                      + world.z * matrix.m[1][2] + matrix.m[1][3];
    const float w     = world.x * matrix.m[3][0] + world.y * matrix.m[3][1]
                      + world.z * matrix.m[3][2] + matrix.m[3][3];

    if (w < 0.01f)
        return false;

    const float ndcX = clipX / w;
    const float ndcY = clipY / w;

    screen.x = (screenW * 0.5f) + (ndcX * (screenW * 0.5f));
    screen.y = (screenH * 0.5f) - (ndcY * (screenH * 0.5f));
    return true;
}

} // namespace core
