#include "common.h"

extern float D_0073B990[6];

void func_0023ECE8(int init, int priority) {
    if (!((priority ^ 0xFFFF) | (init ^ 1))) {
        D_0073B990[0] = 0.85f;
        D_0073B990[5] = 5.0f;
        D_0073B990[4] = 5.0f;
        D_0073B990[1] = 0.5f;
        D_0073B990[2] = 0.5f;
        D_0073B990[3] = 500.0f;
    }
}
