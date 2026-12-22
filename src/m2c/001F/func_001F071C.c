#include "common.h"
unsigned long func_003B11D0(int r, int g, int b, int a, float q);
void func_001F071C(int *p) {
#ifdef VERSION_SCPS_15096
    *(unsigned long *)(p + 2) = func_003B11D0(128, 128, 128, 128, 1.0f);
#else
    p[1] = (int)func_003B11D0(128, 128, 128, 128, 1.0f);
#endif
}
