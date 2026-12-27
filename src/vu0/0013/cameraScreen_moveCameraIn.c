/* matching device: -mvu0-use-vf1-vf31 enables the VU0 interpolation. */
#include "cinema_state.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef struct { u128 *vec; s32 index; } Component;

void cameraKeeper_setPosition(void *, s128);
s128 cameraKeeper_getPosition(void *);
void cameraKeeper_setTarget(void *, s128);
s128 cameraKeeper_getTarget(void *);
void cameraKeeper_setFieldOfView(void *, f32);
s32 FilmList_getCurrentFilm(void *);
void CinemaClock_draw(void *, f32, f32, f32);
void CinemaState_setNext(CinemaState *, void (*)(void));
void cameraScreen_poseCast(s32);
s32 screenFade_isBusy(void);
void *MenuKeys_get(void *, s32);
u128 simd_Vector_with(u128, s32, f32);
void cameraScreen_askExistingShot(void);
void cameraScreen_chooseStartPlace(void);
void cameraScreen_close(void);

extern u8 D_006326B0;
extern char menuKeys[];
extern void *D_006A5AA0;
extern void *D_006A5AAC;
extern s32 D_00730450;
extern u128 D_00730460;
extern s32 D_00730470;
extern u128 D_00730480;
extern Vec D_007304C0, D_007304D0;
extern s128 D_007304E0;
/* matching device: store the target before reading the next cinema state. */
extern volatile s128 D_007304F0;
extern f32 D_00730500, D_00730504;

static inline f32 lane(u128 v, s32 i)
{
    u128 t;
    f32 f;
    /* matching device: wait for the shift register and extract a single lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    /* matching device: transfer only the low word to the scalar result. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline u128 replace(u128 v, s32 i, f32 f)
{
    /* matching device: keep the masked word in t7. */
    register Pair bits asm("t7");
    Pair mask = (Pair)(u128)0xffffffff;
    /* matching device: mask the defined low word before rotating it. */
    asm("pand %0,%1,%2" : "=&r"(bits) : "r"(f), "r"(mask));
    /* matching device: rotate both registers using the same shift distance. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(bits), "+r"(mask) : "r"(16 - i * 4));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)v, mask), bits);
}

/* matching device: give the skip path an independent address lifetime. */
extern CinemaState *skipState __asm__("D_006A5A98") __attribute__((weak));

/* matching device: order the state test after the camera target store. */
static inline CinemaState *transition_state(CinemaState *volatile *slot)
{
    if (!*slot) {
        CinemaState *state = _Znwj(sizeof(CinemaState));
        CinemaState_construct(state);
        *slot = state;
    }
    return *slot;
}

/* Moves the view to the cameraman and the clock onto the screen; goes on to a question if this camera already has a
 * recording. */
void cameraScreen_moveCameraIn(void)
{
    /* Lane references inferred from the stack pairs of vector address and index. */
    Component out, in, eye, height;
    u128 pos;
    if (start(cinema())) {
        D_00730500 = 0.0f;
        extern const f32 D_006C8A9C;
        /* matching device: preserve the address register used by the step constant. */
        register const f32 *constant asm("t1") = &D_006C8A9C;
        /* matching device: form the scalar address before loading its value. */
        asm("" : "+r"(constant));
        D_00730504 = *constant;
    }
    if (in_phase(cinema(), 0)) {
        void *owner;
        Vec from = D_007304C0;
        Vec to = D_007304D0;
        Vec diff = __builtin_mips5900_vsub(15, to, from, to);
        /* matching device: transfer the interpolation factor through t5. */
        register f32 factor asm("t5") = D_00730500;
        Vec scaled = __builtin_mips5900_vmulf(15, diff, factor, diff);
        Vec v = __builtin_mips5900_vadd(15, from, scaled, scaled);
        cameraKeeper_setPosition(D_006A5AA0, (s128)v);
        D_00730480 = (u128)v;
        in.vec = &D_00730460;
        out.vec = &D_00730480;
        out.index = 1;
        in.index = 1;
        D_00730480 = replace(D_00730480, 1, lane(D_00730460, 1) + 8.0f);
        pos = D_00730460;
        eye.vec = &pos;
        eye.index = 1;
        height.vec = &D_00730460;
        height.index = 1;
        pos = simd_Vector_with(pos, 1, lane(D_00730460, 1) + 8.0f);
        owner = D_006A5AA0;
        cameraKeeper_setTarget(owner, pos);
        cameraKeeper_setFieldOfView(D_006A5AA0, 60.0f);
        if (!D_006326B0) {
            if (D_00730500 >= 1.0f) {
                D_00730500 = 1.0f;
            } else {
                D_00730500 += D_00730504;
                D_00730504 *= 0.93f;
            }
        }
    }
    if (in_phase(cinema(), 1)) {
        MenuKeys_get(menuKeys, 0);
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, -((1.0f - D_00730500) * 0.3f), 1.0f);
    }
    if (in_phase(cinema(), 3)) {
        s32 done = 0;
        if (D_006326B0) {
            done = (screenFade_isBusy() ^ 1) & 0xFF;
        }
        if (done) {
            CinemaState_setNext(transition_state(&skipState), cameraScreen_close);
        }
        cameraScreen_poseCast(D_00730450);
        if (D_00730500 >= 1.0f) {
            if (((s8 *)((u32)D_00730470 + FilmList_getCurrentFilm(D_006A5AAC)))[0x6C] == 0) {
                D_007304E0 = cameraKeeper_getPosition(D_006A5AA0);
                D_007304F0 = cameraKeeper_getTarget(D_006A5AA0);
                CinemaState_setNext(transition_state(&D_006A5A98), cameraScreen_chooseStartPlace);
            } else {
                CinemaState_setNext(cinema(), cameraScreen_askExistingShot);
            }
        }
    }
}
