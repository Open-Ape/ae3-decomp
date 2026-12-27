#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef long long v2di __attribute__((vector_size(16)));

/* matching device: replace one packed component without spilling the vector. */
static inline s128 set_lane(s128 v, s32 i, f32 f)
{
    v2di mask;
    /* matching device: reserve t5 for the rotated component. */
    register v2di bits asm("t5");
    s32 sh = 16 - i * 4;

    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: only the low 32 bits of the transferred scalar are defined. */
    asm("pand %0,%1,%2" : "=&r"(bits) : "r"(f), "r"(mask));
    /* matching device: rotate the masked scalar and the mask into the same lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(sh));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

typedef struct { s128 *p; int i; } Ref;

extern void *D_006A5AA0, *D_006A5AA8;
extern s128 D_00730DC0;
extern void spriteLayers_create(int, int, int);
extern void screenFade_fromBlack(f32);
extern void CinemaState_showScene(CinemaState *, int);
extern void studioKeeper_showAuditionRoom(void *, u8);
extern void cameraKeeper_setPosition(void *, s128);
extern void cameraKeeper_setTarget(void *, s128);
extern void cameraKeeper_setFieldOfView(void *, f32);
extern void CinemaState_setNext(CinemaState *, void (*)(void));
extern void castRemoval_moveCameraIn(void);
extern void *D_006A5AA4, *D_006A5AAC, *D_006A5BA0;
extern s8 D_00730E08;

/* The selection index addresses a table of signed halfwords. */
typedef struct { u8 pad[0x24]; s32 index; } Selection;
typedef struct { u8 pad[0x64]; s16 ids[]; } Cast;

Selection *CinemaMenu_getItem(void *, s32);
Cast *FilmList_getCurrentFilm(void *);
void castKeeper_requestActor(void *, s32, s32, s32);
void castKeeper_createActor(void *, s32);
void castKeeper_setActorPosition(void *, s32, s128);
void castKeeper_setActorDirection(void *, s32, s128);
void castKeeper_afterCreateActor(void *, s32);

/* First step for taking a monkey out of the film: fades in, sets the camera and loads the monkey of the selected role. */
void castRemoval_open(void)
{
    if (start(cinema())) {
        s128 pos;
        spriteLayers_create(16, 16, 0);
        screenFade_fromBlack(0.3f);
        CinemaState_showScene(cinema(), 1);
        studioKeeper_showAuditionRoom(D_006A5AA8, 1);
        cameraKeeper_setPosition(D_006A5AA0, D_00730DC0);
        pos = D_00730DC0;
        Ref r = { &pos, 2 };
        *r.p = set_lane(*r.p, r.i, 0.0f);
        cameraKeeper_setTarget(D_006A5AA0, pos);
        cameraKeeper_setFieldOfView(D_006A5AA0, 60.0f);
        Selection *selection = CinemaMenu_getItem(D_006A5BA0, 2);
        Cast *cast = FilmList_getCurrentFilm(D_006A5AAC);
        D_00730E08 = 0;
        int id = cast->ids[selection->index];
        if (id != -1) {
            D_00730E08 = 1;
            castKeeper_requestActor(D_006A5AA4, 0, id, 1);
            castKeeper_createActor(D_006A5AA4, 0);
            /* matching device: both packed vectors use only the low word of each scalar. */
            castKeeper_setActorPosition(D_006A5AA4, 0, m2c_ee_vec4_bits(0, 7, 0, 0));
            void *actor = D_006A5AA4;
            castKeeper_setActorDirection(actor, 0, m2c_ee_vec4_bits(0, 7, 1, 0));
            castKeeper_afterCreateActor(D_006A5AA4, 0);
        }
    }
    if (in_phase(cinema(), 3))
        CinemaState_setNext(cinema(), castRemoval_moveCameraIn);
}
