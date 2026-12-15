#include "common.h"

typedef struct { u8 pad[0x3AC]; s32 f3AC; } S;
extern char D_0070C7B8[];
void func_0032A458(S *, char *, s32, s32, f32);

void func_0032BD54(S *p, u8 big) {
    if (big) {
        p->f3AC = 3;
        func_0032A458(p, D_0070C7B8, 6, 0, 2.5f);
    } else {
        p->f3AC = 1;
        func_0032A458(p, D_0070C7B8, 10, 0, 1.0f);
    }
}
