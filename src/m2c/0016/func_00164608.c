#include "common.h"

typedef struct { u8 pad[0xC8]; s32 hC8; s32 hCC; } S;
void func_00163C14(S *, s32);

void func_00164608(S *p) {
    if (p->hC8 != 0) {
        if (p->hC8 != 0 && p->hC8 != -1) {
            p->hC8--;
        }
        if (p->hC8 == 0 && p->hCC != 0) {
            func_00163C14(p, p->hCC);
        }
    }
}
