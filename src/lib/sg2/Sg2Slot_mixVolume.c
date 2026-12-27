#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 mode;
    /* 0x08 */ u8 pad8[0x30];
    /* 0x38 */ s32 volL;
    /* 0x3C */ s32 volR;
    /* 0x40 */ s32 vol40;
    /* 0x44 */ s32 vol44;
    /* 0x48 */ u8 pad48[8];
    /* 0x50 */ s32 vol50;
    /* 0x54 */ s32 pan54;
    /* 0x58 */ s32 pan58;
    /* 0x5C */ s32 pan5C;
    /* 0x60 */ u8 pad60[0x1C];
    /* 0x7C */ s16 invL;
    /* 0x7E */ s16 invR;
} Sg2Voice;

s32 D_0072C680;
s32 D_0072C684;
extern u16 D_0069DD60[];

void Sg2Slot_mixVolume(Sg2Voice *v, s32 *outL, s32 *outR) {
    s32 pan = 0x40;

    s32 l, r;

    if (!(D_0072C680 & 1)) {
        pan = v->pan54 + v->pan58 + v->pan5C - 0x80;
        if (pan >= 0x80) {
            pan = 0x7F;
        }
        if (pan < 1) {
            pan = 1;
        }
    }
    pan = D_0069DD60[pan];
    l = v->volL * v->vol44 * v->vol50 / 0x3F01;
    if (v->mode == 2) {
        l = l * v->vol40 / 0x7F;
    }
    if (l < 0) {
        l = 0;
    }
    r = v->volR * v->vol44 * v->vol50 / 0x3F01;
    if (v->mode == 2) {
        r = r * v->vol40 / 0x7F;
    }
    if (r < 0) {
        r = 0;
    }
    *outL = (l * ((pan >> 8) & 0xFF)) >> D_0072C684;
    *outR = (r * (pan & 0xFF)) >> D_0072C684;
    if (*outL >= 0x4000) {
        *outL = 0x3FFF;
    }
    if (*outR >= 0x4000) {
        *outR = 0x3FFF;
    }
    if (v->invL == -1) {
        *outL = -*outL;
    }
    if (v->invR == -1) {
        *outR = -*outR;
    }
}
