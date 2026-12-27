#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 pad20[4];
    double unk30;
    double unk38;
    double unk40;
    double unk48;
    s32 pad50[4];
    s32 unk60;
    s32 unk64;
    s8 unk68;
    s8 unk69;
    s8 pad6A[2];
    s32 unk6C;
    s32 unk70;
    s32 pad74;
    double unk78;
} Sg2Voice;

s32 DIntr(void);
s32 EIntr(void);
s32 vab_isOpen(s32);
s32 Sg2Sequence_allocate(void);
s32 Sg2Sequence_readFileHeader(Sg2Voice *);
s32 Sg2Sequence_skipTrackHeader(Sg2Voice *);
s32 Sg2Mod_openMusic(s32, s32);
u32 sg2_getTickRate(void);
extern Sg2Voice D_0074E440[];
extern double D_0072C558;

/* Prepares a MIDI file for playing with a sound bank and returns the sequence number, or -2 to -7 for the step that
 * failed. */
s32 Sg2Sequence_open(s32 arg0, s32 arg1, s32 arg2) {
    s32 ret;
    s32 intr;
    s32 idx;
    Sg2Voice *v;
    s32 r;
    double d;
    double k = 100.0;

    ret = -2;
    intr = DIntr();
    if (vab_isOpen(arg0) == 0) {
        goto out;
    }
    idx = Sg2Sequence_allocate();
    if (idx == -1) {
        ret = -3;
        goto out;
    }
    v = &D_0074E440[idx];
    ret = idx;
    if (v->unk0 != 1) {
        ret = -4;
        goto out;
    }
    v->unk60 = arg1;
    if (Sg2Sequence_readFileHeader(v) != 0) {
        ret = -5;
        goto out;
    }
    if (Sg2Sequence_skipTrackHeader(v) != 0) {
        ret = -6;
        goto out;
    }
    r = Sg2Mod_openMusic(arg0, arg2);
    if (r == -1) {
        ret = -7;
        goto out;
    }
    v->unkC = arg0;
    v->unk78 = k;
    v->unk8 = r;
    v->unk30 = 120.0;
    d = 1.9999999999999998;
    d = d * v->unk38;
    v->unk40 = d * (1.0 / (double)sg2_getTickRate()) * v->unk78 * D_0072C558;
    v->unk10 = 0x7F;
    v->unk14 = 0x7F;
    v->unk18 = 0x40;
    v->unk1C = 0x40;
    v->unk6C = v->unk60;
    v->unk69 = 0;
    v->unk70 = 0x7F;
    v->unk48 = 0.0;
    v->unk64 = v->unk60;
out:
    if (intr != 0) {
        EIntr();
    }
    return ret;
}
