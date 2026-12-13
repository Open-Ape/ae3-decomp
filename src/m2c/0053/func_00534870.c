#include "common.h"
int func_0037052C(int);
int func_003704E8(int);
void func_001E74AC(int, f32);
void func_00534870(u8 *p)
{
    int i;
    u8 *q = p;
    for (i = 6; i >= 0; i--, q += 8) {
        if (func_0037052C(*(int *)(q + 332)) & 255) {
            int v = func_003704E8(*(int *)(q + 332));
            func_001E74AC(v, p[412] ? 1.0f : 0.0f);
        }
        if (func_0037052C(*(int *)(q + 336)) & 255) {
            int v = func_003704E8(*(int *)(q + 336));
            func_001E74AC(v, p[412] ? 1.0f : 0.0f);
        }
    }
}
