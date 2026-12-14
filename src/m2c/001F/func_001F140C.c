#include "common.h"

typedef struct {
    u8 b;
} Dbg;

extern u8 D_006DC520[];
extern u8 D_0073A1F0[];
extern Dbg *func_0015DA88(void);
extern void func_0015DAD0(Dbg *, s32);
extern void func_0015DAD8(Dbg *, s32, s32);
extern void func_0015DAE0(Dbg *, s32);
extern void func_0015DAE8(Dbg *, const char *, ...);

void func_001F140C(void) {
    Dbg d = *func_0015DA88();
    func_0015DAD8(&d, 0, 200);
    func_0015DAE0(&d, -14);
    func_0015DAD0(&d, 0x80000000);
    func_0015DAE8(&d, (const char *)D_006DC520, D_0073A1F0);
}
