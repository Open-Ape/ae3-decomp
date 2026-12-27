#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 sh_isValid(s32);
void *sh_getPointer(s32);
s32 Sg2Mod_setParam(s32, s32, s32, s32);
s32 sg2_debugPrint(void *, s32, void *, void *);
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

    if (sh_isValid(arg0) != 0) {
        p = sh_getPointer(arg0);
        if (p->unk40 == 1) {
            p->unk3C = 0;
        }
        switch (arg1) {
        case 2:
            Sg2Mod_setParam(p->unk10, 1, arg2, arg3);
            break;
        case 4:
            Sg2Mod_setParam(p->unk10, 4, arg2, arg3);
            break;
        case 8:
            Sg2Mod_setParam(p->unk10, 0x10, 1, 0);
            break;
        case 0x10:
            Sg2Mod_setParam(p->unk10, 0x10, 0, 0);
            break;
        case 0x20:
            Sg2Mod_setParam(p->unk10, 0x100, arg2, arg3);
            break;
        case 0x40:
            Sg2Mod_setParam(p->unk10, 0x200, arg2, 0);
            break;
        case 0x80:
            Sg2Mod_setParam(p->unk10, 0x400, arg2, arg3);
            break;
        case 0x100:
            Sg2Mod_setParam(p->unk10, 0x800, arg2, arg3);
            break;
        case 0x200:
            Sg2Mod_setParam(p->unk10, 0x1000, arg2, arg3);
            break;
        case 0x400:
            Sg2Mod_setParam(p->unk10, 0x10000, arg2, arg3);
            break;
        }
    } else {
        sg2_debugPrint(D_007277F8, 0x42A, D_00727808, D_00727818);
    }
    if (old) {
        EIntr();
    }
    return 0;
}
