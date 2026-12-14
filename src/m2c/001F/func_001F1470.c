#include "common.h"

typedef struct {
    u8 b;
} Dbg;

extern Dbg *func_0015DA88(void);
extern void func_0015DAD8(Dbg *, s32, s32);

void func_001F1470(s32 x, s32 y) {
    Dbg d = *func_0015DA88();
    func_0015DAD8(&d, x, y);
}
