#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 func_00403808(s32);
void *func_00403410(s32);
s32 func_003F9158(s32, s32, s32, s32);
s32 func_00403BA8(void *, s32, void *, void *);
extern char D_007277F8[];
extern char D_00727808[];
extern char D_00727818[];

typedef struct {
    s32 pad0[4];
    s32 unk10;
    s32 pad14[10];
    s32 unk3C;
    s32 unk40;
} Sg2Sep;

s32 Sg2SepSetParam(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 old = DIntr();
    Sg2Sep *p;

    if (func_00403808(arg0) != 0) {
        p = func_00403410(arg0);
        if (p->unk40 == 1) {
            p->unk3C = 0;
        }
        switch (arg1) {
        case 2:
            func_003F9158(p->unk10, 1, arg2, arg3);
            break;
        case 4:
            func_003F9158(p->unk10, 4, arg2, arg3);
            break;
        case 8:
            func_003F9158(p->unk10, 0x10, 1, 0);
            break;
        case 0x10:
            func_003F9158(p->unk10, 0x10, 0, 0);
            break;
        case 0x20:
            func_003F9158(p->unk10, 0x100, arg2, arg3);
            break;
        case 0x40:
            func_003F9158(p->unk10, 0x200, arg2, 0);
            break;
        case 0x80:
            func_003F9158(p->unk10, 0x400, arg2, arg3);
            break;
        case 0x100:
            func_003F9158(p->unk10, 0x800, arg2, arg3);
            break;
        case 0x200:
            func_003F9158(p->unk10, 0x1000, arg2, arg3);
            break;
        case 0x400:
            func_003F9158(p->unk10, 0x10000, arg2, arg3);
            break;
        }
    } else {
        func_00403BA8(D_007277F8, 0x42A, D_00727808, D_00727818);
    }
    if (old) {
        EIntr();
    }
    return 0;
}
