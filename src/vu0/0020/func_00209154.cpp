#include "m2c_ee_packed.h"

typedef long long v2di __attribute__((vector_size(16)));

struct Lane;
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    Lane operator[](s32 i);
};
/* Layout inferred from the two positions. */
struct Camera {
    u8 pad0[0x30];
    Vec4 target; /* 0x30 */
    Vec4 eye;    /* 0x40 */
};

extern "C" {
Camera *func_0020BA94();
f32 atan2f(f32, f32);
f32 sinf(f32);
f32 cosf(f32);
u128 func_0044BD80(u128, s32, f32);
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 t;
        /* matching device: the lane is shifted down with the quadword funnel shift after the padding nops. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
        f32 f;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
    void operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }
    void operator=(const Lane &o) const { *this = (f32)o; }
    /* The inline form of func_0044BD80. */
    void insert(f32 value) const
    {
        u128 old = vector->q;
        v2di mask, word;
        s32 shift = 16 - index * 4;
        mask = (v2di)(u128)0xFFFFFFFF;
        /* matching device: mask the float as a raw register. */
        asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
        /* matching device: one shift amount rotates the value and its mask into the lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
        vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
    }
};
inline Lane Vec4::operator[](s32 i) { return Lane(this, i); }

/* The X, Y and Z of a vector with W set to one. */
static inline u128 Point(const Vec4 &v)
{
    s128 bits = (s128)v.q;
    s128 zw = m2c_ee_ppacw_bits(1.0f, bits);
    return (u128)m2c_ee_pcpyld(m2c_ee_prot3w(zw), bits);
}

/* Swings the camera around its target to the given angle in degrees. */
extern "C" void func_00209154(s32 degrees)
{
    Camera *camera = func_0020BA94();
    Vec4 target(Point(camera->target));
    Vec4 eye(Point(camera->eye));
    f32 ax = target[0], bx = eye[0], az = target[2], bz = eye[2];
    f32 dx = ax - bx;
    f32 dz = az - bz;
    f32 sum = dx * dx + dz * dz;
    f32 distance = __builtin_sqrtf(sum);
    /* matching device: keep both Z lanes alive past the distance. */
    asm("" : "+f"(distance) : "f"(az), "f"(bz));
    f32 qx = target[0] - eye[0];
    f32 qz = target[2] - eye[2];
    /* matching device: keep both X lanes alive past the second X difference. */
    asm("" : "+f"(qx) : "f"(ax), "f"(bx));
    f32 angle = atan2f(qx, qz) + (3.1415923f - (f32)degrees * 0.01745329f);
    f32 x = sinf(angle) * distance;
    f32 z = cosf(angle) * distance;
    Vec4 place;
    place[0].insert(target[0] + x);
    place[1] = target[1];
    place[2] = target[2] + z;
    camera->eye = place;
}
