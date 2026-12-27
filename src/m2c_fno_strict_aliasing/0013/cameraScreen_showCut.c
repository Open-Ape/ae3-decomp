#include "cinema_state.h"
#include "record_state.h"
#include "m2c_macros.h"

extern void *boss_cutinLoader;
s32 LayoutFinder_find(void *, const void *, const void *, const void *);
void Layout_setFile(RecordState *, s32);
s32 Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
void Layout_setFlags(RecordState *, s32);
void Layout_setFrame(RecordState *, f32);
void Layout_clear(RecordState *);
void _ZdlPv(void *);
void ButtonHelp_setText(void *, s32, void *, s32, f32);
void ButtonHelp_setKind(void *, s32);
void *MenuKeys_get(void *, s32);
/* The name is copied as two quadwords before the lookup. */
typedef struct { u128 a, b; } Name;
s32 sound_play(const Name *);
void CinemaClock_draw(void *, f32, f32, f32);
void cameraScreen_poseCast(s32);
s32 screenFade_isBusy(void);
void CinemaState_setNext(CinemaState *, void (*)(void));
void cameraScreen_close(void);
void cameraScreen_announceReplay(void);

extern char D_006C90A8[], D_006C90C0[], D_006C9220[], D_006C8B88[], menuKeys[];
extern RecordState *D_00730644;
extern Name D_006C9200;
extern s32 D_00730454, D_00730650;
extern f32 D_00730648, D_0073064C;
extern u8 D_006326B0;

/* matching device: inline the short-circuit skip check inside the last phase. */
static inline u8 skipped(void)
{
    if (D_006326B0)
        return screenFade_isBusy() ^ 1;
    return 0;
}

/* matching device: inline both cleanup paths so each reloads the global after the call. */
static inline void release(void)
{
    RecordState *state;
    Layout_clear(D_00730644);
    state = D_00730644;
    if (state) {
        Layout_clear(state);
        _ZdlPv(state);
    }
}

/* Plays the picture of the director calling cut after a recording and keeps it for one second. */
void cameraScreen_showCut(void)
{
    /* matching device: -fno-strict-aliasing orders the timer stores before the name copy. */
    Name name;
    if (start(cinema())) {
        RecordState *state = allocate_record_state();
        D_00730644 = state;
        if (!boss_cutinLoader)
            boss_cutinLoader = _Znwj(1);
        Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, D_006C9220, D_006C90A8, D_006C90C0));
        Layout_createSprites(state, 16);
        Layout_clearFlags(D_00730644, 12);
        D_00730648 = M2C_FIELD(D_00730644->resource, f32 *, 8) - 1.0f;
        D_0073064C = 0;
        D_00730650 = -1;
        /* matching device: form the destination before copying both halves. */
        Name *ptr = &name;
        *ptr = D_006C9200;
        sound_play(&name);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        MenuKeys_get(menuKeys, 0);
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        Layout_setFlags(D_00730644, 8);
        Layout_setFrame(D_00730644, D_0073064C);
        if (D_00730650 == -1) {
            if (D_00730648 <= D_0073064C) {
                D_0073064C = D_00730648;
                D_00730650 = 60;
            } else {
                D_0073064C += 1.0f;
            }
        }
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730454);
        if (skipped()) {
            release();
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (!D_006326B0) {
            if (D_00730650 == 0) {
                release();
                CinemaState_setNext(cinema(), cameraScreen_announceReplay);
            } else if (D_00730650 != -1) {
                --D_00730650;
            }
        }
    }
}
