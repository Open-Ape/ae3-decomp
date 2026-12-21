#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for camera vectors and vf0 for the unit W lane. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the camera call and the model refresh sequence. */
struct Camera { Vec eye; u128 target; };
struct Actor { void *model; };
struct Task { s32 state; u8 entered; };

extern "C" {
extern Task D_00647B98;
extern Actor *D_00647BA0;
extern Camera *D_00647BA4;
extern void *D_0064943C;
extern s8 D_0073B598, D_0073B5A0, D_0073B5A8;
extern f32 D_0073B5B0;
extern Vec D_0073B5C0, D_0073B5D0;
extern u128 D_0073B5E0;
void func_0026CF50(f32);
void func_002540E4(void *, u128, u128, u128, f32);
void func_004E429C(Actor *, f32);
void func_002782D0(void *);
void func_002782E0(void *);
void func_0021F9F4(f32);
void func_002201C8();
void func_0038BE60(Task *, void (*)());
}

static inline u128 point(f32 y, f32 z)
{
    Words xy, zw;
    /* matching device: pack the float pairs before interleaving their low words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline void updateScene(f32 speed)
{
    Vec up, down;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    down = __builtin_mips5900_vsub(15, unit, unit, down);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    Camera *cam = D_00647BA4;
    u128 target = cam->target;
    func_002540E4(D_0064943C, (u128)cam->eye, target, (u128)down, 0.0f);
    func_004E429C(D_00647BA0, speed);
    Actor *actor = D_00647BA0;
    func_002782D0(actor->model);
    func_002782E0(actor->model);
}

/* matching device: -fno-optimize-sibling-calls preserves the common return after the task switch. */
extern "C" void func_002202D8()
{
    if (!D_0073B598) {
        D_0073B5C0 = (Vec)point(38.0f, 260.2f);
        D_0073B598 = 1;
    }
    if (!D_0073B5A0) {
        D_0073B5D0 = (Vec)point(38.0f, 326.2f);
        D_0073B5A0 = 1;
    }
    if (!D_0073B5A8) {
        D_0073B5E0 = point(-240.0f, -975.1f);
        D_0073B5A8 = 1;
    }
    if (!D_00647B98.entered) {
        D_0073B5B0 = 0.0f;
        func_0026CF50(1.0f);
        D_00647B98.entered = 1;
    }
    Vec delta = __builtin_mips5900_vsub(15, D_0073B5D0, D_0073B5C0, delta);
    delta = __builtin_mips5900_vmulf(15, delta, D_0073B5B0, delta);
    Vec eye = __builtin_mips5900_vadd(15, D_0073B5C0, delta, eye);
    if (!(D_0073B5B0 >= 0.997999966f)) {
        D_00647BA4->eye = eye;
        D_00647BA4->target = D_0073B5E0;
    }
    updateScene(0.0f);
    func_0021F9F4(0.0f);
    if (D_0073B5B0 >= 0.997999966f) {
        D_0073B5B0 = 1.0f;
        func_0038BE60(&D_00647B98, func_002201C8);
    } else {
        D_0073B5B0 += (1.0f - D_0073B5B0) * 0.1f <? 0.016f;
    }
}

/* The frame limit and current frame follow two words in each track. */
struct Track { void *model; s32 unk4; f32 limit, frame; };

extern "C" {
extern s32 D_0073B4FC, D_0073B500;
extern u8 D_0073B504;
extern void *D_00647BAC, *D_00647BB0, *D_00647BB4, *D_00647BB8, *D_00647BBC;
extern Track *D_00647BC0, *D_00647BC4, *D_00647BC8;
void func_004E442C(void *);
void func_004E48C0(void *);
void func_004E4AD4(void *);
void func_004E4E58(void *);
void func_004E4F60(void *);
void func_004E5104(void *);
void func_004E5238(void *);
void func_004E5360(void *);
void func_004E5468(void *);
void func_004E5568(void *);
void func_004E5644(Track *);
void func_004E5B04(Track *);
s32 func_00236928();
void func_0038D9CC(void *, s32);
void func_0038EFC8(void *, f32);
}

static inline void advance(Track *track)
{
    if (track->limit <= track->frame)
        track->frame = 0.0f;
    else
        track->frame += 1.0f;
}

/* matching device: separate reads keep the comparisons with 8 and 7 distinct. */
static inline s32 trackId() { return D_0073B500; }

/* matching device: specialize both paths at the call sites. */
static inline __attribute__((always_inline)) void updateTracks(bool alternate)
{
    if (trackId() == 0) {
        if (alternate || D_0073B504) {
            func_004E442C(D_00647BAC);
            func_004E48C0(D_00647BAC);
        } else {
            func_004E4AD4(D_00647BB0);
            func_004E4E58(D_00647BB0);
        }
    } else if (trackId() == 8 || trackId() == 7) {
        func_004E4F60(D_00647BB4);
        func_004E5104(D_00647BB4);
    } else if (trackId() == 6) {
        func_004E5238(D_00647BB8);
        func_004E5360(D_00647BB8);
    } else {
        func_004E5468(D_00647BBC);
        func_004E5568(D_00647BBC);
    }
}

void func_0021F9F4(f32 speed)
{
    updateScene(speed);
    if (D_0073B4FC == 0) {
        updateTracks(false);
        if (func_00236928()) {
            Track *track = D_00647BC8;
            func_0038D9CC(track->model, 8);
            func_0038EFC8(track->model, track->frame);
            advance(D_00647BC8);
        }
    } else if (D_0073B4FC == 3) {
        updateTracks(true);
        func_004E5644(D_00647BC0);
        advance(D_00647BC0);
    } else if (D_0073B4FC == 4) {
        func_004E5B04(D_00647BC4);
        advance(D_00647BC4);
    }
}
