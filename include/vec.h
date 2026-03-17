#ifndef VEC_H
#define VEC_H

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct vec {
    float x;
    float y;
} vec;

/// Create a vector.
static inline vec vec_new(float x, float y) {
    return (vec){ .x = x, .y = y };
}

/// Identity vector (0, 0)
static inline vec vec_zero(void) {
    return (vec){ .x = 0.0f, .y = 0.0f };
}

/// Basic arithmetic
vec vec_add(vec a, vec b);
vec vec_sub(vec a, vec b);
vec vec_mul(vec v, float scalar);
vec vec_div(vec v, float scalar);

/// Dot, cross, length, normalization
float vec_dot(vec a, vec b);
float vec_cross(vec a, vec b);
float vec_len2(vec v);
float vec_len(vec v);
vec vec_normalize(vec v);

/// Angle operations (radians)
float vec_angle(vec v);
float vec_angle_between(vec a, vec b);

/// Rotations
vec vec_rotated(vec v, float radians);

/// Comparisons
bool vec_equal(vec a, vec b);

#ifdef __cplusplus
}
#endif

#endif // VEC_H
