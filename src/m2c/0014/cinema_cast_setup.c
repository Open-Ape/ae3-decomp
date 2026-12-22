#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct {
    u8 unk0[0x24];
    s32 slot;
} Selection;

typedef struct {
    u8 unk0[0x64];
    s16 actor[4];
} Record;

typedef struct {
    s32 unk0;
    f32 speed;
    u8 unk8[8];
    s32 frame;
    u8 unk14[4];
    f32 time;
} Camera;

extern u8 D_00632748;
extern Camera *D_006A59F8;
/* matching device: weak linkage keeps this load out of a branch delay slot. */
extern void *D_006A5AA4 __attribute__((weak));
extern void *D_006A5AA8;
extern void *D_006A5AAC;
extern void *D_006A5BA0;
extern s32 D_007307C4;
extern s32 D_007307C8;
extern s32 D_007307D0[4];
extern s128 D_007307E0;
extern s128 D_007307F0;
extern s32 D_007308A0;
extern s32 D_007308A4;
extern s32 D_007308AC;
extern void *D_007308B0;

/* matching device: the pointer types are inferred here; the definitions spell some of these arguments as integers. */
extern s32 func_0011680C(void *, s32);
extern void func_001169DC(void *, s32, s32);
extern void func_001177C8(void *, s32, s32, s32);
extern void func_0011783C(void *, s32);
extern void func_00117A28(void *, s32, s128);
extern void func_00117A68(void *, s32, s128);
/* matching device: the caller passes two arguments that the definition does not use. */
extern void func_0011866C(void *, s32);
extern Record *func_0012FB3C(void *);
extern void func_001317A4(void *, u8);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_001329F4(CinemaState *, s32);
extern void func_0013FA78(s32);
extern void func_0014037C(void);
extern Selection *func_001524C0(void *, s32);
extern void func_0026CD6C(f32);
extern void func_00288498(s32, s32, s32);
extern void func_00498DA0(void *);

/* Sets up the cinema cast and camera when the phase starts. */
void func_00140054(void) {
    if (start(cinema())) {
        Camera *camera;
        void *cast;
        void *object;
        Selection *selection;
        Record *record;
        s32 i;

        func_001317A4(D_006A5AA8, 0);
        func_001329F4(cinema(), 1);
        func_00288498(16, 16, 0);
        object = _Znwj(0x64);
        func_00498DA0(object);
        D_007308B0 = object;
        func_0026CD6C(0.3f);
        selection = func_001524C0(D_006A5BA0, 2);
        record = func_0012FB3C(D_006A5AAC);
        D_007307C4 = selection->slot;
        D_007307C8 = record->actor[D_007307C4];
        /* matching device: an empty loop makes the compiler form the state address again. */
        while (0) {
        }
        if (D_007307C8 != -1) {
            func_0013296C(cinema(), func_0014037C);
            func_001177C8(D_006A5AA4, D_007307C4, D_007307C8, 1);
            func_0011783C(D_006A5AA4, D_007307C4);
            func_0011866C(D_006A5AA4, D_007307C4);
            D_007307E0 = m2c_ee_vec4_bits(D_007307C4 * 30 - 45, 0.0f, -50.0f, 0.0f);
            D_007307F0 = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
            func_00117A28(D_006A5AA4, D_007307C4, D_007307E0);
            /* matching device: load the first argument before the others. */
            cast = D_006A5AA4;
            func_00117A68(cast, D_007307C4, D_007307F0);
        }
        for (i = 0; i < 4; i++) {
            s32 actor = record->actor[i];

            D_007307D0[i] = actor;
            if ((i != D_007307C4) & (actor != -1)) {
                func_001177C8(D_006A5AA4, i, actor, 1);
                func_0011783C(D_006A5AA4, i);
                func_001169DC(D_006A5AA4, i, 0);
                func_0011866C(D_006A5AA4, i);
            }
        }
        camera = D_006A59F8;
        camera->frame = 0;
#ifndef VERSION_SCPS_15096
        camera->time = 0.0f;
#endif
        camera->speed = 0.016666666f;
        D_007308AC = -1;
        D_007308A0 = 0;
        D_007308A4 = 0;
        D_00632748 = 0;
        /* matching device: load the first argument before the others. */
        cast = D_006A5AA4;
        if (!func_0011680C(cast, D_007307C4)) {
            func_001169DC(D_006A5AA4, D_007307C4, 0);
        }
        func_0013FA78(0);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile("");
    }
}
