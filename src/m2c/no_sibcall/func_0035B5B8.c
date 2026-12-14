#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 func_0037052C(void *);
void *func_003704E8(void *);
void func_0035C5DC(void *, void *);
void func_0035C4D0(void *, s32);

extern Name D_00713BD0;

typedef struct {
    u8 head[0x20];
    Name name;
} Query;

void func_0035B5B8(void *unused, void *target)
{
    if ((u8)func_0037052C(target)) {
        Query q;
        func_0035C5DC(&q, func_003704E8(target));
        q.name = D_00713BD0;
        func_0035C4D0(func_003704E8(target), 1);
    }
}
