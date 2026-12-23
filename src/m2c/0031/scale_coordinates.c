#include "motion_time.h"

void func_0031ADEC(float *out, float z, float x, float y) {
    float scale = D_00697004;
    out[0] = scale * x;
    out[1] = scale * y;
    out[2] = z;
}

void func_0031AE0C(float *out, float z, float x, float y) {
    float scale = D_00697004;
    out[0] = scale * x;
    out[1] = scale * y;
    out[2] = z;
}

void func_0031BD78(float *out, float x, float y) {
    float first = motionTime(x);
    float second = motionTime(y);
    out[0] = first;
    out[1] = second;
}

void func_0031BD94(float *out, float x, float y) {
    float first = motionTime(x);
    float second = motionTime(y);
    out[0] = first;
    out[1] = second;
}
