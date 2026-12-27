#include "cinema_state.h"

typedef struct UiGroup UiGroup;

extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void Layout_setFlags(UiGroup *, int);
extern void Layout_setOpacity(UiGroup *, float, u8);
extern void Layout_clearPictureFlags(UiGroup *, int, u32);
extern void Layout_setPictureTextureFrame(UiGroup *, int, float);
extern int audition_getNextStage(int);

extern UiGroup *D_007309B0;
extern f32 D_007309BC;
extern int D_007309C4;
extern int D_007309C8[], D_007309D0[];
extern int D_007309FC;
extern int D_00730D48;
extern signed char D_00633428[];

extern void *D_006A5AA4, *D_006A5AA8, *D_006A5BA0;
extern char D_006CAC08[];
extern s32 **buttonHelp_getInstance(int);
extern void ButtonHelp_setText(void *, int, void *, int, float);
extern void ButtonHelp_setKind(void *, int);
extern void screenFade_toBlack(float);
extern void castKeeper_removeActor(void *, int);
extern void Layout_clear(UiGroup *);
extern void _ZdlPv(void *);
extern void CinemaState_showScene(CinemaState *, int);
extern void studioKeeper_showAuditionRoom(void *, u8);
extern void cinemaMenu_open(void);
extern void CinemaMenu_refreshActors(void *);
extern void spriteLayers_delete(int);

/* Last step of the audition: fades to black, frees the monkey and the pictures after 20 frames and returns to the
 * studio menu. */
void audition_close(void)
{
    if (start(cinema())) {
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006CAC08, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        screenFade_toBlack(0.3f);
        D_00730D48 = 0;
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
        if (D_00730D48++ >= 20) {
            UiGroup *group;
            castKeeper_removeActor(D_006A5AA4, 0);
            group = D_007309B0;
            if (group) {
                Layout_clear(group);
                _ZdlPv(group);
            }
            CinemaState_showScene(cinema(), 1);
            studioKeeper_showAuditionRoom(D_006A5AA8, 0);
            CinemaState_setNext(cinema(), cinemaMenu_open);
            CinemaMenu_refreshActors(D_006A5BA0);
            spriteLayers_delete(16);
        }
    }
}
