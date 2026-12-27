#include "common.h"

typedef struct SepTrack {
    s32 x0;
    s32 x4;
    u8 pad8[0x4];
    s32 xC;   /* 0xC */
    s32 x10;  /* 0x10 */
    s32 x14;  /* 0x14 */
    s32 x18;  /* 0x18 */
    f32 x1C;  /* 0x1C */
    s32 x20;  /* 0x20 */
    s32 x24;  /* 0x24 */
    s32 x28;  /* 0x28 */
    s32 x2C;  /* 0x2C */
    s32 x30;  /* 0x30 */
    u8 pad34[0x3C - 0x34];
    s32 x3C;  /* 0x3C */
    s32 x40;  /* 0x40 */
    s32 x44;  /* 0x44 */
} SepTrack;

s32 sh_getNullHandle(void);
s32 DIntr(void);
s32 vab_isOpen(s32);
s32 Sg2Sep_allocate(void);
/* matching device: the definition returns a 32-bit 0 or 1. With long the test needs no widening before
   __builtin_expect. */
long sh_isValid(s32);
SepTrack *sh_getPointer(s32);
s32 Sg2SepSetParam(s32, s32, s32, s32);
s32 vab_get_seseq(s32, s32, s32);
s32 Sg2Mod_openEffect(s32, s32);
s32 sh_testHandle(s32, void *);
s32 Sg2Sep_free(s32);
s32 sg2_getTickRate(void);
s32 EIntr(void);
s32 Sg2Sep_collectSame(s32, s32, s32, s32);

extern u8 D_007277E0[];

s32 Sg2SepSetForceDsp(s32 vab, s32 prog, s32 flags, s32 dsp, s32 port)
{
    s32 id;
    s32 intr;
    SepTrack *t;
    s32 seq;

    id = sh_getNullHandle();
    intr = DIntr();
    if (vab_isOpen(vab) != 0) {
        id = Sg2Sep_allocate();
        if (sh_isValid(id) != 0) {
            t = sh_getPointer(id);
            if (flags & 0x10000) {
                flags &= ~0x10000;
                Sg2SepSetParam(id, 0x200, 1, 0);
            }
            t->xC = vab;
            seq = vab_get_seseq(vab, prog, flags);
            t->x30 = seq;
            if (seq != 0) {
                port = Sg2Mod_openEffect(vab, port);
                sh_testHandle(port, D_007277E0);
                if (__builtin_expect(sh_isValid(port), 1)) {
                    goto ok;
                }
            }
            Sg2Sep_free(id);
        }
    }
    sh_getNullHandle();
end:
    if (intr != 0) {
        EIntr();
    }
    return id;
ok:
    t->x10 = port;
    t->x2C = t->x30;
    t->x20 = 0;
    t->x24 = 0;
    t->x1C = 480.0f / (f32)sg2_getTickRate();
    t->x44 = 0;
    t->x28 = 0;
    t->x14 = prog;
    t->x18 = flags;
    t->x4 = 0;
    t->x0 = 1;
    t->x3C = 0;
    t->x40 = 1;
    if (dsp != 0) {
        Sg2Sep_collectSame(vab, prog, flags, dsp);
    }
    goto end;
}
