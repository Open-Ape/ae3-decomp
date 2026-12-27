#include "cinema_state.h"
#include "record_state.h"
#include "m2c_macros.h"

extern void *boss_cutinLoader;
void *LayoutFinder_find(void *, const void *, const void *, const void *);
void Layout_setFile(RecordState *, void *);
s32 Layout_createSprites(RecordState *, s32);
void Layout_clearFlags(RecordState *, s32);
void Layout_setFlags(RecordState *, s32);
void Layout_setFrame(RecordState *, f32);
void Layout_clear(RecordState *);
void _ZdlPv(void *);
M2C_UNK **buttonHelp_getInstance(s32);
void ButtonHelp_setText(void *, s32, void *, s32, f32);
void ButtonHelp_setKind(void *, s32);
void *MenuKeys_get(void *, s32);
typedef struct { u128 a, b; } Name;
s32 sound_play(const Name *);
void CinemaClock_draw(void *, f32, f32, f32);
void cameraScreen_poseCast(s32);
s32 screenFade_isBusy(void);
void CinemaState_setNext(CinemaState *, void (*)(void));
void cameraScreen_close(void);
void cameraScreen_record(void);

extern char D_006C90A8[], D_006C90C0[], D_006C9190[], D_006C8B88[], menuKeys[];
extern RecordState *D_007305F0;
extern Name D_006C9170;
extern s32 D_00730450, D_00730600;
extern f32 D_007305F4, D_007305F8;
extern u8 D_007305FC, D_006326B0;

static inline u8 skipped(void)
{
    if (D_006326B0)
        return screenFade_isBusy() ^ 1;
    return 0;
}

static inline void release(void)
{
    RecordState *state;
    Layout_clear(D_007305F0);
    state = D_007305F0;
    if (state) {
        Layout_clear(state);
        _ZdlPv(state);
    }
}

/* Plays the picture of the director calling action, then the recording starts. */
void cameraScreen_showAction(void)
{
    Name name;
    if (start(cinema())) {
        RecordState *state = allocate_record_state();
        D_007305F0 = state;
        if (!boss_cutinLoader)
            boss_cutinLoader = _Znwj(1);
        Layout_setFile(state, LayoutFinder_find(boss_cutinLoader, D_006C9190, D_006C90A8, D_006C90C0));
        Layout_createSprites(state, 16);
        Layout_clearFlags(D_007305F0, 12);
        D_007305F4 = M2C_FIELD(D_007305F0->resource, f32 *, 8) - 1.0f;
        D_007305F8 = 0;
        D_007305FC = 0;
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        D_00730600 = 0;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        MenuKeys_get(menuKeys, 0);
        if (++D_00730600 == 101) {
            name = D_006C9170;
            sound_play(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        Layout_setFlags(D_007305F0, 8);
        Layout_setFrame(D_007305F0, D_007305F8);
        if (D_007305F4 <= D_007305F8) {
            D_007305FC = 1;
            D_007305F8 -= D_007305F4;
        } else {
            D_007305F8 += 1.0f;
        }
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730450);
        if (skipped()) {
            release();
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_007305FC) {
            release();
            CinemaState_setNext(cinema(), cameraScreen_record);
        }
    }
}
