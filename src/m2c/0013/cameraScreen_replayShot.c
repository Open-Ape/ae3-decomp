#include "cinema_state.h"

/* The first and last frames are read together at startup. */
typedef struct { u8 pad[0x20]; int first, last; } Clip;
typedef struct { s128 words[2]; } CinemaName;

void cameraKeeper_showTrackFrame(void *, int, int);
void castKeeper_showFrame(void *, int);
void ButtonHelp_setKind(void *, int);
void CinemaClock_draw(CinemaClock *, f32, f32, f32);
void CinemaState_setNext(CinemaState *, void (*)(void));
void cameraScreen_poseCast(int);
void cameraScreen_askShotOk(void);
void cameraScreen_close(void);
int screenFade_isBusy(void);
void screenFade_fromBlack(f32);
s32 sound_play(const CinemaName *);
int MenuKeys_get(void *, int);
void *buttonHelp_getInstance(int);

extern u8 D_006326B0;
extern char menuKeys[];
extern void *D_006A5AA0, *D_006A5AA4;
extern CinemaName D_006C92A0;
extern Clip D_00730430;
extern int D_00730470, D_00730660, D_00730664, D_00730668;

/* matching device: truncate the inverted skip test to a byte. */
static inline u8 skipped(void)
{
    if (D_006326B0)
        return screenFade_isBusy() ^ 1;
    return 0;
}

/* Plays the recorded shot so that the player can check it; it can be run faster or skipped. */
void cameraScreen_replayShot(void)
{
    CinemaName name;
    if (start(cinema())) {
        screenFade_fromBlack(0.1f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        D_00730660 = D_00730430.first;
        D_00730664 = D_00730430.last;
        D_00730668 = D_00730470;
    }
    /* matching device: retain the startup save and separate the phase lookup. */
    release_state_register();
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        if (MenuKeys_get(menuKeys, 0) != 9) {
            if (MenuKeys_get(menuKeys, 0) == 5) {
                ++D_00730660;
            } else if (MenuKeys_get(menuKeys, 0) == 6) {
                name = D_006C92A0;
                sound_play(&name);
                D_00730660 = D_00730664;
            }
        }
        cameraKeeper_showTrackFrame(D_006A5AA0, D_00730668, D_00730660);
        castKeeper_showFrame(D_006A5AA4, D_00730660);
        set_clock(D_00730660);
    }
    if (in_phase(cinema(), 2))
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730660);
        if (skipped())
            CinemaState_setNext(cinema(), cameraScreen_close);
        int last = D_00730664;
        if (D_00730660 >= last)
            CinemaState_setNext(cinema(), cameraScreen_askShotOk);
        if (!D_006326B0)
            ++D_00730660;
    }
}
