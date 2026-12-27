#include "cinema_state.h"

extern void *D_006A5AB0;
extern f32 D_007306F0, D_007306F4;
extern void CinemaClock_draw(void *, f32, f32, f32);
extern void wordScreen_showFrame(int);
extern void captionKeeper_clear(void *);
extern int D_007306A4;
extern s16 D_007306A8[2];
extern u8 D_007306EC;
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void wordScreen_chooseLineStart(void);
extern void wordScreen_askClearLines(void);

/* Slides the film clock into the picture, then goes to choosing the first line, or to a question if the film has words
 * already. */
void wordScreen_slideClockIn(void)
{
    if (start(cinema())) {
        D_007306F0 = 0;
        D_007306F4 = 0.08f;
    }
    /* matching device: split the state address lifetime */
    release_state_register();
    /* matching device: retain the saved camera register */
    preserve_camera_register();
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_007306F0 >= 1.0f) {
            D_007306F0 = 1.0f;
        } else {
            D_007306F0 += D_007306F4;
            D_007306F4 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        /* matching device: end the previous state address lifetime at the loop boundary. */
        int zero = 0;
        do {
            release_state_register();
            CinemaClock_draw(D_006A59F8, 0.0f, -((1.0f - D_007306F0) * 0.3f), 1.0f);
        } while (zero);
    }
    if (in_phase(cinema(), 3)) {
        wordScreen_showFrame(0);
        if (D_007306F0 >= 1.0f) {
            D_007306A4 = 0;
            D_007306A8[0] = 0;
            D_007306A8[1] = 0;
            if (D_007306EC) {
                captionKeeper_clear(D_006A5AB0);
                CinemaState_setNext(cinema(), wordScreen_chooseLineStart);
            } else {
                CinemaState_setNext(cinema(), wordScreen_askClearLines);
            }
        }
    }
}
