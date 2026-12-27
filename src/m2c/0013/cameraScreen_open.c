#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct { s128 name[2]; } CinemaName;
extern void *D_006A5AA0, *D_006A5AA4, *D_006A5AA8, *D_006A5BA0;
extern CinemaName D_006C8A70;
extern int D_007303E8, D_007303F0, D_00730450, D_00730470, D_00730474;
extern s128 D_00730460;
extern u8 D_006326B0, D_007304B4;

void studioKeeper_showAuditionRoom(void *, int);
void CinemaState_showScene(CinemaState *, int);
void screenFade_fromBlack(float);
void spriteLayers_create(int, int, int);
int *CinemaMenu_getItem(void *, int);
void cameraKeeper_select(void *, int);
int cameraKeeper_getCameramanSlot(void *, int);
void castKeeper_requestActor(void *, int, int, u8);
void castKeeper_createActor(void *, int);
void castKeeper_setActorPosition(void *, int, s128);
void castKeeper_setActorDirection(void *, int, s128);
void castKeeper_playNamedMotion(void *, int, CinemaName *, float);
void cameraScreen_loadCast(void);
void cameraScreen_poseCast(int);
void cameraScreen_moveCameraIn(void);
void CinemaState_setNext(CinemaState *, void (*)(void));

/* First step of the camera screen: takes the chosen camera, places the monkey with the film camera and loads the actors. */
void cameraScreen_open(void) {
    CinemaName name;
    if (start(cinema())) {
        int id;
        studioKeeper_showAuditionRoom(D_006A5AA8, 0);
        CinemaState_showScene(cinema(), 1);
        spriteLayers_create(16, 16, 0);
        screenFade_fromBlack(0.3f);
        {
            void *list = D_006A5BA0;

            D_00730450 = 0;
            D_00730470 = CinemaMenu_getItem(list, 4)[9];
        }
        D_007303E8 = 0;
        D_007303F0 = 0;
        cameraKeeper_select(D_006A5AA0, D_00730470);
        D_00730460 = m2c_ee_vec4_bits(0, 0, 50.0f, 0);
        id = cameraKeeper_getCameramanSlot(D_006A5AA0, 0);
        castKeeper_requestActor(D_006A5AA4, D_00730474 = id, 0x16F, 1);
        castKeeper_createActor(D_006A5AA4, D_00730474);
        {
            s128 v = D_00730460;

            /* matching device: the "m" operand is one more reference of %hi(D_006A5AA4), which gives it s2 */
            __asm__ ("" : "+r"(v) : "m"(D_006A5AA4));
            castKeeper_setActorPosition(D_006A5AA4, D_00730474, v);
        }
        castKeeper_setActorDirection(D_006A5AA4, D_00730474, m2c_ee_vec4_bits(0, 0, -1.0f, 0));
        name = D_006C8A70;
        castKeeper_playNamedMotion(D_006A5AA4, D_00730474, &name, 1.0f);
        set_clock(0);
        cameraScreen_loadCast();
        D_006326B0 = 0;
        D_007304B4 = 0;
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(0);
        CinemaState_setNext(cinema(), cameraScreen_moveCameraIn);
    }
}
