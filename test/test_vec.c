#include "../include/vec.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void expect_bool(bool cond, const char* msg) {
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        fflush(stderr);
        abort();
    }
}

static void expect_float(float a, float b, float eps, const char* msg) {
    if (isnan(a) && isnan(b)) return;
    if (fabsf(a - b) > eps) {
        fprintf(stderr, "FAIL: %s (got %.12g, expected %.12g)\n", msg, (double)a, (double)b);
        fflush(stderr);
        abort();
    }
}

int main(void) {
    const float half_pi = 1.57079632679f;

    vec a = vec_new(1.0f, 2.0f);
    vec b = vec_new(-3.0f, 4.0f);
 
    vec sum = vec_add(a, b);
    printf("vec_add: (%f, %f)\n", sum.x, sum.y);


    expect_float(sum.x, -2.0f, 1e-6f, "add x");
    expect_float(sum.y, 6.0f, 1e-6f, "add y");
    
    vec diff = vec_sub(a, b);
    expect_float(diff.x, 4.0f, 1e-6f, "sub x");
    expect_float(diff.y, -2.0f, 1e-6f, "sub y");

    expect_float(vec_dot(a, b), 5.0f, 1e-6f, "dot");
    expect_float(vec_cross(a, b), 10.0f, 1e-6f, "cross");

    expect_float(vec_len(a), sqrtf(5.0f), 1e-6f, "len");

    vec normalized = vec_normalize(a);
    expect_float(vec_len(normalized), 1.0f, 1e-6f, "normalize len");

    expect_float(vec_angle(vec_new(1.0f, 0.0f)), 0.0f, 1e-6f, "angle x");
    expect_float(vec_angle(vec_new(0.0f, 1.0f)), half_pi, 1e-6f, "angle y");

    expect_float(vec_angle_between(vec_new(1.0f, 0.0f), vec_new(0.0f, 1.0f)), half_pi, 1e-6f, "angle between 90");

    vec rotated = vec_rotated(vec_new(1.0f, 0.0f), half_pi);
    expect_float(rotated.x, 0.0f, 1e-6f, "rotate x");
    expect_float(rotated.y, 1.0f, 1e-6f, "rotate y");

    expect_bool(vec_equal(vec_new(1.0f, 2.0f), vec_new(1.0f, 2.0f)), "equal true");
    expect_bool(!vec_equal(vec_new(1.0f, 2.0f), vec_new(2.0f, 1.0f)), "equal false");

    printf("All vec tests passed.\n");
    return 0;
}
