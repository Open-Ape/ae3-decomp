#include "common.h"

typedef int v4si_153C7C __attribute__((vector_size(16)));
typedef struct { u8 pad[0x40]; s32 f40; f32 f44; s32 f48; s32 f4C; f32 f50; } E_153C7C;
typedef struct { u8 pad[0x28]; f32 f28; u8 pad2[4]; } C_153C7C;
typedef struct { u8 pad[0x24]; s32 f24; u8 pad2[4]; u8 f2C; } S_153C7C;

extern s32 windowManager;
extern E_153C7C D_00633F38[];
extern C_153C7C D_00633C18[];
extern f32 D_00633EA0[];

s32 CinemaMenu_getItemIndex(u8 *, s32);
S_153C7C *CinemaMenu_getItem(u8 *, s32);
s32 operator_new(s32);
s32 WindowManager_construct(s32);
s32 WindowManager_setTextPlace(s32, s32, v4si_153C7C);
f32 WindowManager_setTextOpacity(s32, s32, f32);
s32 Layout_setFlags(s32, s32);
s32 Layout_setOffset(s32, f32, f32);
void Layout_setOpacity(s32, f32, u8);
extern E_153C7C D_006351B8[];

static inline v4si_153C7C Vec4_153C7C(f32 x, f32 y, f32 z, f32 w)
{
    v4si_153C7C xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}


static inline s32 GetH_153C7C(void)
{
    if (windowManager == 0) {
        s32 p = operator_new(0x1000);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}


static inline void Dec_153C7C(E_153C7C *p)
{
    if (p->f50 <= 0.16f) {
        p->f50 = 0.0f;
    } else {
        p->f50 -= 0.16f;
    }
}




/* Scrolls and fades the two entries below the item Return, title screen and Theater for one frame; the second argument
 * is the opacity from 0 to 1. */
void CinemaMenu_animateReturn(u8 *obj, f32 scale)
{
    s32 r = CinemaMenu_getItemIndex(obj, 9);
    S_153C7C *s = CinemaMenu_getItem(obj, 9);
    s32 h;
    s32 i;
    s32 idx;

    h = GetH_153C7C();
    for (i = 0; i < 2; i++) {
        E_153C7C *e = &D_006351B8[i];
        WindowManager_setTextPlace(h, e->f4C, Vec4_153C7C(D_00633C18[r].f28 + 0.05f, e->f44 + 0.5f - 0.02f, 1.0f, 1.0f));
        if (i == s->f24 && obj[0x17C] == 0) {
            if (e->f50 >= 0.84f) {
                e->f50 = 1.0f;
            } else {
                e->f50 += 0.16f;
            }
        } else {
            Dec_153C7C(&D_006351B8[i]);
        }
        WindowManager_setTextOpacity(h, D_006351B8[i].f4C, D_006351B8[i].f50 * scale);
    }
    if (!(scale <= 0.0f)) {
        for (i = 0; i < 2; i++) {
            idx = i - s->f24 + 3;
            if (idx <= 0) idx = 0; else if (idx > 6) idx = 7;
            if (s->f2C) {
                D_006351B8[i].f44 += (D_00633EA0[idx] - D_006351B8[i].f44) * 0.16f;
            } else {
                D_006351B8[i].f44 -= (D_006351B8[i].f44 - D_00633EA0[idx]) * 0.16f;
            }
            Layout_setFlags(D_006351B8[i].f40, 12);
            Layout_setOffset(D_006351B8[i].f40, D_00633C18[r].f28 - 0.51f, D_006351B8[i].f44);
            Layout_setOpacity(D_006351B8[i].f40, scale, 0);
        }
    }
}
