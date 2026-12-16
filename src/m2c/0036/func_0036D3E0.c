#include "common.h"

typedef struct { void **start, **end, **limit; } List;
extern List D_00698220;
void *_Znwj(u32);
void func_0036F150(void *, int, int, int);
void func_0036F18C(void *);
void func_005B9A94(void *, void *, const int *);
void func_005B9AB4(List *, void **, void **);

void func_0036D3E0(void **out)
{
    int zero;
    void *item;
    u8 *base = _Znwj(0x210);
    u8 *end = base + 0x200;
    func_0036F150(end, 0x30, 0x18, 0);
    func_0036F18C(end);
    zero = 0;
    func_005B9A94(base, end, &zero);
    item = base;
    if (D_00698220.end != D_00698220.limit) {
        if (D_00698220.end)
            *D_00698220.end = item;
        D_00698220.end++;
    } else {
        func_005B9AB4(&D_00698220, D_00698220.end, &item);
    }
    *out = base;
}
