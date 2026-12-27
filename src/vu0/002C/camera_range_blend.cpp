/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

/* Places the camera eye and look-at points between the player and the vehicle. Closer than 140 units in depth both
   points follow the vehicle, beyond 200 they follow the player, and in between the two placements are blended. The
   vehicle placement keeps the player's X. Names are inferred from the arithmetic and the two offsets. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack each pair of scalar components in a general register. */
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }

    f32 X() const
    {
        f32 f;
        /* matching device: read the low word as a scalar. */
        __asm__("sll %0,%1,0" : "=r"(f) : "r"(q));
        return f;
    }

    f32 Z() const
    {
        f32 f;
        u128 high = (u128)__builtin_mips5900_pcpyud((v2di)q, (v2di)(u128)0);
        /* matching device: read the low word of the upper half as a scalar. */
        __asm__("sll %0,%1,0" : "=r"(f) : "r"(high));
        return f;
    }

    void SetX(f32 x)
    {
        u128 xy;
        /* matching device: interleave the new X with the old pair, then rotate it into place. */
        __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(x), "r"(q));
        u128 low = (u128)__builtin_mips5900_prot3w((v4si)xy);
        u128 high = (u128)__builtin_mips5900_pcpyud((v2di)q, (v2di)q);
        q = (u128)__builtin_mips5900_pcpyld((v2di)high, (v2di)low);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

/* The eye offset of the blended placement in MGSMetalBody_cameraFromAbove. */
static inline Vec4 EyeOffset(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: hold the XY pair in t2, which moves the vehicle eye pair from t5 to t2 as well. */
    register u128 xy asm("t2");
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Vec4((u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

struct Self {
    Vec4 position;
    u8 pad10[0x80];
    Vec4 eye, target;
};

extern "C" {
u128 mgsPlayer_getPosition();

/* Chooses a camera place that shows the robot from above when the player is near, and the normal place behind the
 * player when he is far. */
void MGSMetalBody_cameraFromAbove(Self *self)
{
    Vec4 player = mgsPlayer_getPosition();
    Vec4 position = self->position;
    f32 depth = position.Z() - player.Z();

    if (depth > 200.0f) {
        self->eye = player + Vec4(0, 20, -60, 0);
        self->target = player + Vec4(0, 10, 0, 0);
    } else if (depth > 140.0f) {
        f32 t = depth - 140.0f;
        t *= 0.016666666f;
        Vec4 nearEye = player + EyeOffset(0, 20, -60, 0);
        Vec4 nearTarget = player + Vec4(0, 10, 0, 0);
        Vec4 eye = position + Vec4(0, 90, -190, 0);
        Vec4 target = position + Vec4(0, 10, -120, 0);
        eye.SetX(player.X());
        target.SetX(player.X());
        self->eye = eye * (1.0f - t) + nearEye * t;
        self->target = target * (1.0f - t) + nearTarget * t;
    } else {
        Vec4 eye = position + Vec4(0, 90, -190, 0);
        Vec4 target = position + Vec4(0, 10, -120, 0);
        eye.SetX(player.X());
        target.SetX(player.X());
        self->eye = eye;
        self->target = target;
    }
}

/* Chooses a low camera place that looks up at the robot when the player is near, and a place behind the player when he
 * is far. */
void MGSMetalBody_cameraFromBelow(Self *self)
{
    Vec4 player = mgsPlayer_getPosition();
    Vec4 position = self->position;
    f32 depth = position.Z() - player.Z();

    if (depth > 200.0f) {
        self->eye = player + Vec4(0, 5, -60, 0);
        self->target = player + Vec4(0, 10, 0, 0);
    } else if (depth > 140.0f) {
        f32 t = depth - 140.0f;
        t *= 0.016666666f;
        Vec4 nearEye = player + Vec4(0, 5, -60, 0);
        Vec4 nearTarget = player + Vec4(0, 10, 0, 0);
        Vec4 eye = position + Vec4(0, 10, -200, 0);
        Vec4 target = position + Vec4(0, 80, 0, 0);
        eye.SetX(player.X());
        target.SetX(player.X());
        self->eye = eye * (1.0f - t) + nearEye * t;
        self->target = target * (1.0f - t) + nearTarget * t;
    } else {
        Vec4 eye = position + Vec4(0, 10, -200, 0);
        Vec4 target = position + Vec4(0, 80, 0, 0);
        eye.SetX(player.X());
        target.SetX(player.X());
        self->eye = eye;
        self->target = target;
    }
}
}
