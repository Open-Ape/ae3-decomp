#include "common.h"
#include "m2c_macros.h"
void mgsSaveScreen_initTrack(void *, s32, const char *, s32);
int sprintf(char *, const char *, ...);
extern char D_006FCAD8;
extern char D_006FCAE8;
extern char D_006FCAF8;
extern char D_006FCB08;
extern char D_006FCB18;
extern char D_006FCB28;
extern char D_006FCB38;
extern char D_006FCB48;
extern char D_006FCB58;
extern char D_006FCB68;
extern char D_006FCB78;
extern char D_006FCB88;
extern char D_006FCB90;
extern char D_006FCB98;
extern char D_006FCBA8;
extern char D_006FCBB8;
extern char D_006FCBC8;
extern char D_006FCBD8;
extern char D_006FCBE8;
extern char D_006FCBF8;
extern char D_006FCC08;
extern char D_006FCC18;
extern char D_006FCC20;
extern char D_006FCC38;

/* Prepares the animation records of the list: names, lines, title, message, and for each of the five files time,
 * clears and difficulty. */
void mgsSaveScreen_findListTracks(s32 input0, u8 *input1) {
    /* matching device: preserve alignment. */ char sp[0x20] __attribute__((aligned(16)));
    u8 *temp_s0;
    u8 *temp_s0_2;
    s32 temp_s1;
    s32 var_s4;

    /* matching device: pin the register. */ register s32 var_s2 asm("s2") = input0;
    /* matching device: constrain instruction scheduling. */ __asm__("" : "+r"(var_s2));
    /* matching device: pin the register. */ register u8 *var_s3 asm("s3") = input1;

    /* Repeated calls at successive offsets suggest 16-byte entries. */
    var_s4 = 0;
    mgsSaveScreen_initTrack(var_s3, var_s2, &D_006FCAD8, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x10, var_s2, &D_006FCAE8, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x20, var_s2, &D_006FCAF8, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x30, var_s2, &D_006FCB08, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x40, var_s2, &D_006FCB18, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x50, var_s2, &D_006FCB28, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x60, var_s2, &D_006FCB38, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x70, var_s2, &D_006FCB48, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x80, var_s2, &D_006FCB58, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0x90, var_s2, &D_006FCB68, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0xA0, var_s2, &D_006FCB78, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0xB0, var_s2, &D_006FCB88, 0x1E);
    mgsSaveScreen_initTrack(var_s3 + 0xC0, var_s2, &D_006FCB90, 0x1E);
    do {
        temp_s1 = var_s4 + 1;
        s32 step0 = var_s4 * 0x60;
        sprintf(sp, &D_006FCB98, temp_s1);
        temp_s0 = var_s3 + step0;
        mgsSaveScreen_initTrack(temp_s0 + 0x260, var_s2, sp, 0);
        sprintf(sp, &D_006FCBA8, temp_s1);
        mgsSaveScreen_initTrack(temp_s0 + 0x270, var_s2, sp, 0);
        sprintf(sp, &D_006FCBB8, temp_s1);
        mgsSaveScreen_initTrack(temp_s0 + 0x280, var_s2, sp, 0);
        sprintf(sp, &D_006FCBC8, temp_s1);
        mgsSaveScreen_initTrack(temp_s0 + 0x290, var_s2, sp, 0);
        sprintf(sp, &D_006FCBD8, temp_s1);
        mgsSaveScreen_initTrack(temp_s0 + 0x2A0, var_s2, sp, 0);
        sprintf(sp, &D_006FCBE8, temp_s1);
        mgsSaveScreen_initTrack(temp_s0 + 0x2B0, var_s2, sp, 0);
        /* matching device: pin the register. */ register s32 step1 asm("s0") = var_s4 << 5;
        sprintf(sp, &D_006FCBF8, temp_s1);
        temp_s0_2 = var_s3 + step1;
        u8 *entry = temp_s0_2 + 0x1C0;
        /* matching device: constrain instruction scheduling. */ __asm__("" : "+r"(entry));
        mgsSaveScreen_initTrack(entry, var_s2, sp, 0);
        sprintf(sp, &D_006FCC08, temp_s1);
        mgsSaveScreen_initTrack(temp_s0_2 + 0x1D0, var_s2, sp, 0);
        sprintf(sp, &D_006FCC18, temp_s1);
        /* matching device: seed the offset before indexing to keep the shifted value in a0. */
        s32 which = var_s4 << 4;
        which = (s32)&((u8 (*)[16])var_s3)[var_s4];
        mgsSaveScreen_initTrack((u8 *)which + 0x170, var_s2, sp, 0);
        var_s4 = temp_s1;
        sprintf(sp, &D_006FCC20, temp_s1);
        mgsSaveScreen_initTrack(temp_s0_2 + 0xD0, var_s2, sp, 0x1E);
        sprintf(sp, &D_006FCC38, temp_s1);
        mgsSaveScreen_initTrack(temp_s0_2 + 0xE0, var_s2, sp, 0x1E);
    } while (temp_s1 < 5);
}
