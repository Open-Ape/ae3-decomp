#include "common.h"
unsigned long func_003B11D0(int r, int g, int b, int a, float q);
#ifdef VERSION_SCPS_15096
void func_001E3F04(u64 *p) {
    u64 color = func_003B11D0(128, 128, 128, 128, 1.0f);
    p[8] = color;
    p[0] = color;
    p[1] = color;
}
#else
void func_001E3F04(int *p) {
    int color = (int)func_003B11D0(128, 128, 128, 128, 1.0f);
    p[13] = color;
    p[0] = color;
    p[1] = color;
}
#endif
