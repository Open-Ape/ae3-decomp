#include "cinema_state.h"

typedef struct UiGroup UiGroup;
typedef struct { s128 name[2]; } CinemaName;

extern void sound_play(CinemaName *);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void Layout_setFlags(UiGroup *, int);
extern void Layout_setOpacity(UiGroup *, float, u8);
extern void Layout_clearPictureFlags(UiGroup *, int, u32);
extern void Layout_setPictureTextureFrame(UiGroup *, int, float);
extern int audition_getNextStage(int);
extern void audition_close(void);

extern CinemaName D_006CABE0;
extern UiGroup *D_007309B0;
extern f32 D_007309BC;
extern int D_007309C4;
extern int D_007309C8[], D_007309D0[];
extern int D_007309FC;
extern int D_00730D44;
extern signed char D_00633428[];

/* Lets the chosen monkey dance for a second with a happy sound while the pictures fade out, then closes the audition. */
void audition_celebrateChoice(void) {
    CinemaName name;
    if (start(cinema())) {
        D_00730D44 = 0;
    }
    if (in_phase(cinema(), 2)) {
        Layout_setFlags(D_007309B0, 8);
        if (D_007309FC > 20) {
            Layout_clearPictureFlags(D_007309B0, D_007309C4, 8);
        } else {
            Layout_setPictureTextureFrame(D_007309B0, D_007309C4, D_00633428[D_007309FC]);
        }
        if (D_007309FC == 0) {
            Layout_clearPictureFlags(D_007309B0, D_007309D0[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309D0[1], 8);
        }
        if (audition_getNextStage(D_007309FC) == -1) {
            Layout_clearPictureFlags(D_007309B0, D_007309C8[0], 8);
            Layout_clearPictureFlags(D_007309B0, D_007309C8[1], 8);
        }
        Layout_setOpacity(D_007309B0, D_007309BC, 0);
        if (D_007309BC <= 0.02f) {
            D_007309BC = 0;
        } else {
            D_007309BC -= 0.02f;
        }
    }
    if (in_phase(cinema(), 3)) {
        if (D_00730D44 == 8) {
            name = D_006CABE0;
            sound_play(&name);
        }
        if (D_00730D44++ >= 60) {
            CinemaState_setNext(cinema(), audition_close);
        }
    }
}
