#include "vec.h"

#include <math.h>

vec vec_add(vec a, vec b) {
    return vec_new(a.x + b.x, a.y + b.y);
}

vec vec_sub(vec a, vec b) {
    return vec_new(a.x - b.x, a.y - b.y);
}

vec vec_mul(vec v, float scalar) {
    return vec_new(v.x * scalar, v.y * scalar);
}

vec vec_div(vec v, float scalar) {
    if (scalar == 0.0f) {
        return vec_new(NAN, NAN);
    }
    return vec_new(v.x / scalar, v.y / scalar);
}

float vec_dot(vec a, vec b) {
    return a.x * b.x + a.y * b.y;
}

// 2D cross product returns scalar equivalent to z-component of 3D cross product
float vec_cross(vec a, vec b) {
    return a.x * b.y - a.y * b.x;
}

float vec_len2(vec v) {
    return vec_dot(v, v);
}

float vec_len(vec v) {
    return sqrtf(vec_len2(v));
}

vec vec_normalize(vec v) {
    float len = vec_len(v);
    if (len == 0.0f) {
        return vec_zero();
    }
    return vec_div(v, len);
}

// Returns angle in radians from positive X-axis, range [-pi, pi]
float vec_angle(vec v) {
    return atan2f(v.y, v.x);
}

// Angle between vectors (smallest signed angle) in [-pi, pi]
float vec_angle_between(vec a, vec b) {
    float cross = vec_cross(a, b);
    float dot = vec_dot(a, b);
    return atan2f(cross, dot);
}

vec vec_rotated(vec v, float radians) {
    float c = cosf(radians);
    float s = sinf(radians);
    return vec_new(v.x * c - v.y * s, v.x * s + v.y * c);
}

bool vec_equal(vec a, vec b) {
    return a.x == b.x && a.y == b.y;
}
