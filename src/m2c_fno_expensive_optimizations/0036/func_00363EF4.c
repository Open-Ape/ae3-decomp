/* matching device: -fno-expensive-optimizations preserves the retail instruction order. */
#include "common.h"
typedef struct { u128 a, b; } Name;
void Octaword_fromText(Name *, const char *);
void func_00363C94(void *, Name *, s32);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(void *, void *);
extern s32 D_00697F90;
extern u8 D_00697FA0[];
extern const char D_00714618[];
extern u8 *D_00744CD0;
extern s32 D_00744CD8;
extern s32 D_00744CE0;
extern u8 *D_00744CE8;
typedef struct { s32 length, capacity, refs; } StringRep;
extern StringRep D_00772900;

void func_00363EF4(s32 initialize, s32 order) {
    u8 sp[0x50] __attribute__((aligned(16)));
    s32 priority;
    u8 *empty;

    priority = order ^ 0xFFFF;
    if ((priority | (initialize ^ 1)) == 0) {
        StringRep *rep = &D_00772900;
        empty = (u8 *)(rep + 1);
        D_00744CD0 = empty;
        rep->refs++;
        func_00626C70(sp);
        rep->refs++;
        D_00744CE8 = empty;
        D_00697F90 = 0;
        D_00744CD8 = 0;
        D_00744CE0 = 0;
        func_00626C70(sp);
        Octaword_fromText((Name *)(sp + 0x30), D_00714618);
        func_00363C94(D_00697FA0, (Name *)(sp + 0x30), 0);
    }
    if ((priority | initialize) == 0) {
        func_00626D48(D_00744CE8 - 0xC, sp);
        func_00626C70(sp);
        func_00626C68(&D_00744CE8);
        func_00626D48(D_00744CD0 - 0xC, sp);
        func_00626C70(sp);
        func_00626C68(&D_00744CD0);
    }
}
