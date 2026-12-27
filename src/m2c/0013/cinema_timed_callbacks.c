#include "cinema_state.h"

void CinemaState_setNext(CinemaState *, void (*)(void));
void screenFade_toBlack(float);

static inline float scalar(const float *p)
{
    register const float *ptr asm("t7") = p;
    __asm__("" : "+r"(ptr));
    return *ptr;
}

extern int D_00730698;
extern unsigned char D_006326B0;
extern void *D_00730454, *D_006A5AA0, *D_006A5AA4;
extern int D_00730474;
extern const float D_006C94C8[], D_006C94CC[];
void *buttonHelp_getInstance(int);
void ButtonHelp_setKind(void *, int);
void cameraScreen_poseCast(void *);
void cameraKeeper_setFieldOfView(void *, float);
void castKeeper_removeActor(void *, int);
void cameraScreen_unloadCast(void);
void spriteLayers_delete(int);
void cinemaMenu_announceNewIcons(void);

/* Last state of the camera screen: fades out, releases the actors, resets the field of view and hands over to the
 * check for new film mode features. */
void cameraScreen_close(void)
{
    if (start(cinema())) {
        preserve_camera_register();
        release_state_register();
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
        if (!D_006326B0)
            screenFade_toBlack(scalar(D_006C94C8));
        D_00730698 = 0;
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730454);
        if (D_00730698++ < 20) return;
        cameraKeeper_setFieldOfView(D_006A5AA0, scalar(D_006C94CC));
        castKeeper_removeActor(D_006A5AA4, D_00730474);
        cameraScreen_unloadCast();
        spriteLayers_delete(16);
        CinemaState_setNext(cinema(), cinemaMenu_announceNewIcons);
    }
}
