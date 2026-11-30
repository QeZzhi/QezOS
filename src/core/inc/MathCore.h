#ifndef MATH_CORE_H
#define MATH_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

int math_abs(int x);
int math_min(int a, int b);
int math_max(int a, int b);
int math_fixed_mul(int a, int b);
int math_fixed_div(int a, int b);
int math_vec3_dot(int* a, int* b);
void math_vec3_add(int* out, int* a, int* b);

#ifdef __cplusplus
}
#endif

#endif