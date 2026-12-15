#include "common.h"

typedef struct { s32 a; s32 b; s32 c; s32 pad[2]; } T;
extern s32 *D_00649090;
extern s32 D_00649094, D_00649098;
void func_004F2210(void *, void *);
void func_004F21A4(void *);

void func_00234F7C(void) {
    T t;
    s32 *p;
    t.a = 0;
    p = D_00649090;
    t.b = 0;
    t.c = 0;
    t.a = p[0];
    p[0] = 0;
    func_004F2210(&t.b, p + 1);
    func_004F2210(&t.c, p + 2);
    func_004F21A4(&t);
    D_00649094 = 0;
    D_00649098 = 0;
}
