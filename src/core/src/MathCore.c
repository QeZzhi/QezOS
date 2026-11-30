#include "../inc/MathCore.h"
#include "../inc/asm_math.h"

int math_abs(int x) { 
    return fast_abs_int(x); 
}

int math_min(int a, int b) { 
    return fast_min_int(a, b); 
}

int math_max(int a, int b) { 
    return fast_max_int(a, b); 
}

int math_fixed_mul(int a, int b) { 
    return fixed_mul(a, b); 
}

int math_fixed_div(int a, int b) { 
    return fixed_div(a, b); 
}

int math_vec3_dot(int* a, int* b) { 
    return vec3_dot(a, b); 
}

void math_vec3_add(int* out, int* a, int* b) { 
    vec3_add(out, a, b); 
}