#include "common.h"

typedef struct VObj VObj;
typedef struct VTbl { void (*fn)(VObj *, s32); } VTbl;
struct VObj { VTbl *vt; };

typedef struct Tgt { u8 pad[0x10]; void *unk10; } Tgt;


typedef struct S {
    s32 unk0;
    Tgt *unk4;
    u8 unk8[8];
    s32 unk10;
    VObj *unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} S;

void func_00276EEC(Tgt *, s32, s32, u8);
void func_00276E70(Tgt *, s32, s32, u8);
void func_00276DF4(Tgt *, s32, s32, u8);
void func_00276D7C(Tgt *, s32, s32, u8);

s32 func_0017EF18(S *s, s32 a) {
    s->unk4->unk10 = s->unk8;
    s->unk14->vt->fn(s->unk14, a);
    s->unk10 = a;
    if (s->unk29) {
        if (s->unk2A) {
            func_00276EEC(s->unk4, s->unk20, s->unk24, s->unk28);
        } else {
            func_00276E70(s->unk4, s->unk1C, s->unk24, s->unk28);
        }
    } else {
        if (s->unk2A) {
            func_00276DF4(s->unk4, s->unk20, s->unk24, s->unk28);
        } else {
            func_00276D7C(s->unk4, s->unk1C, s->unk24, s->unk28);
        }
    }
    return 1;
}
