#include "common.h"

typedef struct Entry {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ u8 pad18[0x30 - 0x18];
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ f32 unk5C;
    /* 0x60 */ u8 pad60[4];
    /* 0x64 */ f32 unk64;
    /* 0x68 */ f32 unk68;
    /* 0x6C */ f32 unk6C;
    /* 0x70 */ f32 unk70;
    /* 0x74 */ u32 unk74;
    /* 0x78 */ u32 unk78;
    /* 0x7C */ u32 unk7C;
    /* 0x80 */ u32 unk80;
    /* 0x84 */ u8 unk84;
    /* 0x85 */ u8 unk85;
    /* 0x86 */ u8 pad86[2];
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ s32 unk90;
    /* 0x94 */ s32 unk94;
    /* 0x98 */ struct Entry *unk98;
} Entry;

typedef struct Table Table;
extern Table *D_00650BB0[];
Entry *func_0051FF88(Table *, s32);

Entry *func_002886C0(s32 index)
{
    Entry *p = 0;
    Table *table = D_00650BB0[index];
    if (table) {
        p = func_0051FF88(table, -2);
        s32 flags = 0x40000007;
        if (p) {
            p->unk85 = 5;
            p->unk88 = -1;
            p->unk5C = p->unk58 = p->unk48 = p->unk44 = p->unk34 = p->unk30 =
                p->unk14 = p->unk10 = p->unkC = p->unk8 = 0.0f;
            p->unk40 = p->unk3C = p->unk38 = 1.0f;
            p->unk7C = p->unk78 = p->unk74 = 0x80808080;
            p->unk80 = 0x80808080;
            p->unk54 = p->unk50 = p->unk4C = 0.0f;
            p->unk84 = 0;
            p->unk64 = 0.0f;
            p->unk6C = 1.0f;
            p->unk68 = 0.0f;
            p->unk70 = 1.0f;
            p->unk4 = flags;
        }
    }
    return p;
}
