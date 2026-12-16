#include "common.h"

typedef struct { s32 a, b; } Pair;
extern const Pair D_00703F98;
extern char D_00703FA0[], D_006B0AD0[];
void *func_00556488(void *, s32, Pair, s32);
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_00256CD0(void *);

void func_003064D0(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B0AD0;
    func_0028E6A4(self + 0x23C);
    {
        u8 *p = self + 0x744;
        s32 i = 1;
        do {
            func_0028E6A4(p);
            p += 0x508;
        } while (--i != -1);
    }
    {
        u8 *p = self + 0x1154;
        s32 i = 1;
        do {
            func_0028E6A4(p);
            p += 0x508;
        } while (--i != -1);
    }
    {
        u8 *p = self + 0x1B90;
        s32 i = 1;
        do {
            func_00256CD0(p);
            p += 0x1C;
        } while (--i != -1);
    }
    s32 *row = (s32 *)(self + 0x1C08);
    s32 i = 1;
    do {
        s32 *p = row;
        s32 j = 1;
        do {
            *p++ = 0;
        } while (--j != -1);
        row += 2;
    } while (--i != -1);
    func_00556488(self, (s32)D_00703FA0, D_00703F98, 16);
}
