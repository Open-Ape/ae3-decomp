#include "common.h"

extern char D_007131B0[];
extern s32 func_00350970(void);
extern s32 func_00350988(void);
extern void func_00350C18(char *, const char *, s32, s32, s32);
extern s32 *func_0025F0CC(void);
extern s32 func_0025F14C(s32 *, s32);

s32 func_00350B7C(s32 id)
{
    char text[32];
    s32 a = func_00350970();
    s32 b = func_00350988();
    func_00350C18(text, D_007131B0, a, b, id);
    return func_0025F14C(func_0025F0CC(), (s32)text) >= 0;
}
