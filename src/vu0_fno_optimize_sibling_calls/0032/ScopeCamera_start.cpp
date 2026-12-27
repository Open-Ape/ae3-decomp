/* matching device: the folder enables the VU0 vector registers and keeps the last call from becoming a jump. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 setW(u128 v, f32 w)
{
    Words hi;
    /* matching device: combine Z with the new W word. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (u128)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: take the low word of the vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(u128 v)
{
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)(__int128_t)0);
    f32 z;
    /* matching device: take the low word of the upper half. */
    asm("sll %0,%1,0" : "=r"(z) : "r"(hi));
    return z;
}

static inline u128 makeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec unit asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

/* Layouts and names are inferred from the calls and the field accesses. */
struct Track {
    f32 speed, speedTarget;
    u8 pad8[4];
    f32 value, start, end;
};

struct PositionTrack {
    f32 speed, speedTarget;
    u8 pad8[8];
    u128 value, start, end;
};

struct AngleTrack {
    f32 speed, speedTarget;
    u8 pad8[8];
    f32 value, start, end;
};

struct Mover {
    PositionTrack flat;
    Track height;
    u8 pad58[8];
};

struct Focus;

struct FocusTable {
    u8 pad0[8];
    u128 (*position)(Focus *);
};

struct Focus {
    FocusTable *table;
};

struct Subject {
    u8 pad0[0x30];
    u128 position;
};

struct Camera {
    u8 pad0[0x84];
    f32 fieldOfView;
    u8 pad88[4];
    Focus *focus;
    u8 pad90[0x70];
    Mover eye;
    u8 pad160[0x60];
    Mover target;
    AngleTrack heading, pitch, roll;
    u8 pad274[0x1B8];
    f32 lift;
};

extern "C" {
extern f32 D_006E0328;
u128 cameras_getEye();
void screenGhost_start(f32, f32);
f32 playerCamera_angleOf(f32, f32);
f32 simd_getY(u128);
void *FirstPersonHelp_get(s32);
void FirstPersonHelp_show(void *, s32);
void camera_playZoomUpSound();

/* Resets the camera so that it looks from the subject's side towards its focus. */
void ScopeCamera_start(Camera *self, Subject *subject)
{
    u128 focus = setW(self->focus->table->position(self->focus), 1.0f);
    u128 origin = subject ? setW(subject->position, 1.0f) : cameras_getEye();
    Vec offset = sub((Vec)focus, (Vec)origin);
    f32 zero = 0.0f;
    Vec dir = normalize((Vec)setY((u128)offset, zero));
    u128 direction = (u128)dir;
    self->pitch.value = zero;
    self->pitch.end = zero;
    self->pitch.start = zero;
    self->pitch.speedTarget = zero;
    self->pitch.speed = zero;
    self->roll.value = zero;
    self->roll.end = zero;
    self->roll.start = zero;
    self->roll.speedTarget = zero;
    self->roll.speed = zero;
    f32 heading = playerCamera_angleOf(getZ(direction), getX(direction));
    u128 lift = makeVec(zero, self->lift, zero, zero);
    u128 flat = setY(lift, zero);
    self->heading.speedTarget = zero;
    self->heading.speed = zero;
    self->heading.value = heading;
    self->target.flat.speedTarget = zero;
    self->heading.end = heading;
    self->target.flat.value = flat;
    self->target.flat.end = flat;
    self->target.flat.start = flat;
    self->heading.start = heading;
    self->target.flat.speed = zero;
    f32 height = simd_getY(lift);
    self->target.height.speedTarget = zero;
    self->target.height.value = height;
    self->target.height.speed = zero;
    self->eye.flat.value = flat;
    self->target.height.end = height;
    self->eye.flat.end = flat;
    self->target.height.start = height;
    self->eye.flat.start = flat;
    self->eye.flat.speedTarget = zero;
    self->eye.flat.speed = zero;
    f32 eyeHeight = simd_getY(lift);
    /* matching device: this read keeps the store order of the two height tracks. */
    asm("" : : "m"(self->eye.height.start));
    self->eye.height.start = eyeHeight;
    self->eye.height.value = eyeHeight;
    self->fieldOfView = D_006E0328;
    self->eye.height.end = eyeHeight;
    f32 near = 0.3f;
    f32 far = 0.5f;
    /* matching device: load both arguments after the stores above and before the two clears below. */
    asm("" : "+f"(near), "+f"(far), "+f"(zero) : : "memory");
    self->eye.height.speedTarget = zero;
    self->eye.height.speed = zero;
    screenGhost_start(near, far);
    FirstPersonHelp_show(FirstPersonHelp_get(0), 2);
    camera_playZoomUpSound();
}
}
