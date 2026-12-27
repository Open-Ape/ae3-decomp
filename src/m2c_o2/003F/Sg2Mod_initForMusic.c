#include "common.h"

typedef struct {
    s32 owner;   /* 0x2B4 */
    s32 unk4;    /* 0x2B8 */
    s32 unk8;    /* 0x2BC */
    s32 unkC;    /* 0x2C0 */
    s32 unk10;   /* 0x2C4 */
    s32 unk14;   /* 0x2C8 */
    s32 unk18;   /* 0x2CC */
    s32 unk1C;   /* 0x2D0 */
    s32 unk20;   /* 0x2D4 */
    s32 unk24;   /* 0x2D8 */
    s32 unk28;   /* 0x2DC */
    s32 unk2C;   /* 0x2E0 */
    s32 unk30;   /* 0x2E4 */
    s32 unk34;   /* 0x2E8 */
    s32 unk38;   /* 0x2EC */
    s32 unk3C;   /* 0x2F0 */
    s32 unk40;   /* 0x2F4 */
    s16 unk44;   /* 0x2F8 */
    s16 unk46;   /* 0x2FA */
    s32 unk48;   /* 0x2FC */
    s32 unk4C[4]; /* 0x300 */
    s16 unk5C[4]; /* 0x310 */
    s8 unk64[4]; /* 0x318 */
    s32 unk68;   /* 0x31C */
    s32 unk6C;   /* 0x320 */
} Sg2Track;

typedef struct {
    s32 unk0;
    s32 pad4[3];
    s32 unk10;
    s32 unk14;
    s32 pad18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 pad3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 pad4C[6];
    s32 unk64;
    s8 unk68;
    u8 pad69[0x2B0 - 0x69];
    s32 unk2B0;
    Sg2Track tracks[16];
} Sg2Seq;

Sg2Seq *sh_getPointer(s32);

/* Sets a player and its 16 channels to the start values for music in MIDI form. */
void Sg2Mod_initForMusic(s32 arg0) {
    Sg2Seq *seq = sh_getPointer(arg0);
    Sg2Track *t;
    s32 i;

    seq->unk2B0 = 1;
    seq->unk38 = 0;
    seq->unk68 = -0x80;
    seq->unk2C = 0x7F;
    seq->unk30 = 0x7F;
    seq->unk40 = 0x40;
    seq->unk14 = 1;
    seq->unk0 = -1;
    seq->unk34 = 0;
    seq->unk24 = 0;
    seq->unk48 = 0x1000;
    seq->unk28 = 0;
    seq->unk1C = 0;
    seq->unk20 = 0;
    seq->unk44 = 0;
    seq->unk64 = 0;
    seq->unk10 = 0;
    for (i = 0; i < 16; i++) {
        t = &seq->tracks[i];
        t->owner = arg0;
        t->unk4 = 0;
        t->unk8 = 0xFF;
        t->unkC = 0x40;
        t->unk10 = 0;
        t->unk14 = 0x7F;
        t->unk20 = 0x7F;
        t->unk24 = 0;
        t->unk30 = 0;
        t->unk34 = 0x40;
        t->unk64[0] = 0;
        t->unk64[1] = 0;
        t->unk64[2] = 0;
        t->unk64[3] = 0;
        t->unk48 = 0x1000;
        t->unk68 = 0;
        t->unk6C = 0;
        t->unk5C[0] = 0;
        t->unk5C[1] = 0;
        t->unk5C[2] = 0;
        t->unk5C[3] = 0;
        t->unk4C[0] = 0;
        t->unk4C[1] = 0;
        t->unk4C[2] = 0;
        t->unk4C[3] = 0;
        t->unk38 = 0;
        t->unk3C = 0;
        t->unk46 = 1;
        t->unk44 = 1;
        if (i == 9) {
            t->unk28 = 1;
        } else {
            t->unk28 = 0;
        }
        t->unk2C = 1 - t->unk28;
    }
}
