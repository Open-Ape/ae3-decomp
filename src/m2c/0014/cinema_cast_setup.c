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

extern u8 D_00632748;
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
extern s32 castKeeper_isTrackEmpty(void *, s32);
extern void castKeeper_showActorFrame(void *, s32, s32);
extern void castKeeper_requestActor(void *, s32, s32, s32);
extern void castKeeper_createActor(void *, s32);
extern void castKeeper_setActorPosition(void *, s32, s128);
extern void castKeeper_setActorDirection(void *, s32, s128);
/* matching device: the caller passes two arguments that the definition does not use. */
extern void castKeeper_afterCreateActor(void *, s32);
extern Record *FilmList_getCurrentFilm(void *);
extern void studioKeeper_showAuditionRoom(void *, u8);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void CinemaState_showScene(CinemaState *, s32);
extern void monkeyScreen_updateCamera(s32);
extern void monkeyScreen_slideClockIn(void);
extern Selection *CinemaMenu_getItem(void *, s32);
extern void screenFade_fromBlack(f32);
extern void spriteLayers_create(s32, s32, s32);
extern void MotionMenu_construct(void *);

/* Sets up the cinema cast and camera when the phase starts. */
void monkeyScreen_open(void) {
    if (start(cinema())) {
        CinemaClock *clock;
        void *cast;
        void *object;
        Selection *selection;
        Record *record;
        s32 i;

        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        spriteLayers_create(16, 16, 0);
        object = _Znwj(0x64);
        MotionMenu_construct(object);
        D_007308B0 = object;
        screenFade_fromBlack(0.3f);
        selection = CinemaMenu_getItem(D_006A5BA0, 2);
        record = FilmList_getCurrentFilm(D_006A5AAC);
        D_007307C4 = selection->slot;
        D_007307C8 = record->actor[D_007307C4];
        /* matching device: an empty loop makes the compiler form the state address again. */
        while (0) {
        }
        if (D_007307C8 != -1) {
            CinemaState_setNext(cinema(), monkeyScreen_slideClockIn);
            castKeeper_requestActor(D_006A5AA4, D_007307C4, D_007307C8, 1);
            castKeeper_createActor(D_006A5AA4, D_007307C4);
            castKeeper_afterCreateActor(D_006A5AA4, D_007307C4);
            D_007307E0 = m2c_ee_vec4_bits(D_007307C4 * 30 - 45, 0.0f, -50.0f, 0.0f);
            D_007307F0 = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
            castKeeper_setActorPosition(D_006A5AA4, D_007307C4, D_007307E0);
            /* matching device: load the first argument before the others. */
            cast = D_006A5AA4;
            castKeeper_setActorDirection(cast, D_007307C4, D_007307F0);
        }
        for (i = 0; i < 4; i++) {
            s32 actor = record->actor[i];

            D_007307D0[i] = actor;
            if ((i != D_007307C4) & (actor != -1)) {
                castKeeper_requestActor(D_006A5AA4, i, actor, 1);
                castKeeper_createActor(D_006A5AA4, i);
                castKeeper_showActorFrame(D_006A5AA4, i, 0);
                castKeeper_afterCreateActor(D_006A5AA4, i);
            }
        }
        /* Not set_clock(): the time is stored last here. */
        clock = D_006A59F8;
        clock->frame = 0;
#ifndef VERSION_SCPS_15096
        clock->position = 0.0f;
#endif
        clock->seconds = 0.016666666f;
        D_007308AC = -1;
        D_007308A0 = 0;
        D_007308A4 = 0;
        D_00632748 = 0;
        /* matching device: load the first argument before the others. */
        cast = D_006A5AA4;
        if (!castKeeper_isTrackEmpty(cast, D_007307C4)) {
            castKeeper_showActorFrame(D_006A5AA4, D_007307C4, 0);
        }
        monkeyScreen_updateCamera(0);
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile("");
    }
}
