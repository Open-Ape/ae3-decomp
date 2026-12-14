#include "common.h"
unsigned long func_003B11D0(int r, int g, int b, int a, float q);
void func_001E3F04(int *p) {
    int color = (int)func_003B11D0(128, 128, 128, 128, 1.0f);
    p[13] = color;
    p[0] = color;
    p[1] = color;
}
