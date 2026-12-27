#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u128 a, b; } N;
typedef struct { s32 h0; } C;
typedef struct { u8 pad[0x38]; C *h38; s32 h3C; } B;
typedef struct { u8 pad[0x40]; v4si q40; } Q;
typedef struct { u8 pad[0x38]; Q *h38; u8 pad3C[0x78]; B *hB4; u8 padB8[0x980]; u8 hA38[0x1038]; s32 h1A70; } T;
extern N D_006D40F0;
void ClutAnimation_setClip(void *, s32);
void srb_playSound(N *, v4si, f32);
void zak_srb_nrm_Machine_dispatch(s32, s32);

/* Starts the robot light animation and startup sound, switches its display to the subcamera picture and requests idle. */
s32 enemy_MonkeyRobot_enterBoot(T *p, s32 a1) {
    B *b = p->hB4;
    s32 x;
    if (b->h3C > 0) {
        x = b->h38->h0;
    } else {
        x = 0;
    }
    ClutAnimation_setClip(p->hA38, x);
    {
        N n;
        v4si q = p->h38->q40;
        n = D_006D40F0;
        srb_playSound(&n, q, 1.0f);
    }
    p->h1A70 = 1;
    zak_srb_nrm_Machine_dispatch(a1, 6);
    return 0;
}
