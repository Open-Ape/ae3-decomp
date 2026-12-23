/* func_0028469C: game copy of sceGsSetDefDispEnv (PMODE/SMODE2/DISPFB/DISPLAY for both read circuits).
 * Built with the default compiler (EE GCC 3.2 040921) at -Os -G0 -mno-check-zero-division.
 * - The SMODE2 values are held in 64-bit constants and each branch stores one, then computes the FBW term
 *   (w >> 6) & 0x3F into "e"; the identical branch tails are merged, so the store, srl and andi end up after
 *   the join and the extension of "e" is folded into the dsll.
 * - "e" and "d" are also assigned h - 1 / h * 2 - 1 inside the DISPLAY expressions, so their sign is not known
 *   where they are widened to 64 bits.
 * - The DY tail increments "d" in place, which keeps the widening folded into addiu.
 * - DX is read through the s32 word of the union so the load is a sign-extending lw. */
#include "common.h"

typedef struct {
    u32 DX : 12;
    u32 DY : 11;
    u32 MAGH : 4;
    u32 MAGV : 2;
    u32 p0 : 3;
    u32 DW : 12;
    u32 DH : 11;
    u32 p1 : 9;
} __attribute__((aligned(8))) tGS_DISPLAY;

typedef union {
    u64 v;
    s32 w[2];
    tGS_DISPLAY display;
} GsReg;

typedef struct {
    GsReg pmode;
    GsReg smode2;
    GsReg dispfb1;
    GsReg dispfb2;
    GsReg display1;
    GsReg display2;
} DispEnv;

typedef struct {
    s16 interMode;
    s16 outMode;
    s16 ffMode;
    s16 version;
} GParam;

extern GParam *sceGsGetGParam(void);
extern u8 D_00635500;

void func_0028469C(DispEnv *env, u32 w, s32 h, u32 x, s32 y, u64 fbp, u8 flag)
{
    GParam *gp = sceGsGetGParam();
    s32 d;
    s32 e;
    const u64 smode2_frame = 1;
    const u64 smode2_progressive = 2;
    const u64 smode2_field = 3;

    env->pmode.v = 0x8063;
    if (gp->interMode != 0) {
        if (gp->ffMode != 0) {
            env->smode2.v = smode2_field;
            e = (w >> 6) & 0x3F;
        } else {
            env->smode2.v = smode2_frame;
            e = (w >> 6) & 0x3F;
        }
    } else {
        env->smode2.v = smode2_progressive;
        e = (w >> 6) & 0x3F;
    }
    env->dispfb1.v = ((u64)e << 9) | fbp;
    if (gp->outMode == 2) {
        if (gp->ffMode == 1) {
            u64 dx = x * (2560 / w);
            u64 dy = y + 50;
            env->display1.v = ((u64)((w + 2559) / w - 1) << 23) | ((dx + 652) & 0xFFF) | ((dy & 0xFFF) << 12) | ((u64)(d = h * 2 - 1) << 44) | ((u64)2559 << 32);
        } else {
            u64 dx = x * (2560 / w);
            u64 dy = y + 50;
            env->display1.v = ((u64)((w + 2559) / w - 1) << 23) | ((u64)(e = h - 1) << 44) | ((dx + 652) & 0xFFF) | ((dy & 0xFFF) << 12) | ((u64)2559 << 32);
        }
    } else if (gp->outMode == 3) {
        if (gp->ffMode == 1) {
            u64 dx = x * (2560 / w);
            u64 dy = y + 66;
            env->display1.v = ((u64)((w + 2559) / w - 1) << 23) | ((dx + 684) & 0xFFF) | ((dy & 0xFFF) << 12) | ((u64)(d = h * 2 - 1) << 44) | ((u64)2559 << 32);
        } else {
            u64 dx = x * (2560 / w);
            u64 dy = y + 66;
            env->display1.v = ((u64)((w + 2559) / w - 1) << 23) | ((u64)(e = h - 1) << 44) | ((dx + 684) & 0xFFF) | ((dy & 0xFFF) << 12) | ((u64)2559 << 32);
        }
    } else {
        env->display1.display.DH = 447;
        env->display1.display.DY = 35;
        if (D_00635500) {
            env->display1.display.DX = 184;
            env->display1.display.DW = 1535;
            env->display1.display.MAGH = 2;
        } else {
            env->display1.display.DX = 440;
            env->display1.display.DW = 1023;
            env->display1.display.MAGH = 1;
        }
    }
    env->dispfb2.v = env->dispfb1.v;
    env->display2.v = env->display1.v;
    if (gp->outMode != 0x50 && flag) {
        u64 dx = env->display2.w[0];
        u64 t;
        env->display2.v = (env->display2.v & ~0xFFFULL) | (dx & 0xFFF);
        d = env->display2.display.DY;
        d++;
        t = d;
        env->display2.v = (env->display2.v & ~0x7FF000ULL) | ((t & 0x7FF) << 12);
    }
}
