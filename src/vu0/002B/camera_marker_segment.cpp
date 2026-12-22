/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 supplies the numerator for the inverse length. */
register v4sf vz asm("vf0");

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline float lane(v4sf v)
{
    float f;
    /* matching device: isolate the low word of a vector. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf set_y(v4sf v, float y)
{
    v4si xy;
    /* matching device: replace Y and keep the X lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    v2di zw = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4sf)__builtin_mips5900_pcpyld(zw, (v2di)xy);
}

static inline v4sf cross(v4sf a, v4sf b)
{
    v4sf p = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, vz, vz, 1, p);
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: build each scalar pair for the final interleave. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: z and w use the low word of each register. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline v4sf up_axis()
{
    v4sf u;
    /* matching device: reserve a fresh destination for the two masked writes. */
    asm("" : "=j"(u));
    u = __builtin_mips5900_vsub(13, vz, vz, u);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, u);
}

static inline f32 dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lane(d);
}

static inline v4sf add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf scale(v4sf a, f32 k) { return __builtin_mips5900_vmulf(15, a, k, a); }

/* Fields inferred from the reference joint, segment and collision calls. */
struct Name { u128 lo, hi; };
struct Matrix { u128 x, y, z, pos; };
struct Basis { v4sf x, y; v4si z; v4sf pos; };
struct Segment {
    u8 pad[0x20];
    s128 start, end;
};
struct Owner {
    u8 pad[0x210];
    s128 position;
    u8 gap220[0x120];
    v4sf facing, direction;
    v4sf base;
    u8 gap370[0x340];
    u128 tilt;
    u8 gap6C0[0x18];
    f32 factor;
    u8 gap6DC[0x18];
    u32 flags;
    u8 gap6F8[0x44];
    f32 side;
#ifdef VERSION_SCPS_15096
    u8 gap740[0x2C];
#else
    u8 gap740[0x34];
#endif
    s32 mask;
};

extern "C" {
extern const Name D_006F9010;
/* matching device: the definition returns the segment address as s32. */
Segment *func_002BD32C(s32);
void func_00441F40(void *);
/* matching device: express the name address and the output rows as a reference and a basis. */
s128 *func_00277D0C(Owner *, const Name &, Basis *);
s32 func_002BB9F8(Segment *, s32);
/* matching device: matrix pointers stand for pointers to their first vector row. */
Matrix *func_00359F44(Matrix *, const Basis *);
/* matching device: the product returns the destination row pointer as a basis address. */
Basis *func_00441F70(Basis *, Basis *, Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

template <class Rows> static inline v4sf apply(const Rows &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, (v4sf)m.x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.y, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)m.z, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (v4sf)m.pos, p, 8, t);
}

static inline void identity(Matrix &m)
{
    v2di zero = (v2di)(u128)0;
    v2di pos = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(pos, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    m.pos = (u128)pos;
    m.y = (u128)y;
    m.x = (u128)x;
    m.z = (u128)__builtin_mips5900_prot3w(x);
}

static inline Matrix rotate_y(f32 angle)
{
    Matrix tmp;
    func_00441F40(&tmp);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = pack(c, 0, -s, 0);
    u128 y = func_0044BD3C(0, 1, 0, 0);
    u128 z = func_0044BD3C(s, 0, c, 0);
    u128 pos = func_0044BD3C(0, 0, 0, 1);
    tmp.x = x;
    tmp.y = y;
    tmp.z = z;
    tmp.pos = pos;
    return Matrix(tmp);
}

/* matching device: form the absolute value directly in the FPU. */
static inline f32 abs_f(f32 x) { asm("abs.s %0,%1" : "=f"(x) : "f"(x)); return x; }

static inline void put(s128 &out, v4sf value) { out = (s128)value; }

/* Place the camera, resolve collisions and optionally pivot it around the named joint. */
extern "C" void func_002BCCAC(Owner *self, s32 index)
{
    Segment *out = func_002BD32C(index);
    v4sf to = (v4sf)self->position;
    put(out->end, to);
    v4sf from = (v4sf)self->position;
    put(out->start, from);
    v4sf place;
    v4sf displacement;
    if (self->flags & 0x4000) {
        v4sf retreat = scale(self->direction, 2);
        v4sf down = (v4sf)pack(0, -2, 0, 0);
        retreat = add(retreat, down);
        put(out->end, sub(to, retreat));

        /* matching device: the duplicate vector input reserves two reload slots.
           Both read the same offset, so only one transfer survives. */
        u128 half, zeros;
        asm("ppacw %0,%1,%2" : "=r"(half) : "r"(18.0f), "r"(0.0f), "j"(down), "j"(down));
        asm("ppacw %0,%1,%2" : "=r"(zeros) : "r"(0.0f), "r"(0.0f));
        u128 bits = (u128)__builtin_mips5900_ppacw((v4si)zeros, (v4si)half);
        v4sf rise = (v4sf)bits;
        v4sf spot = (v4sf)self->position;
        v4si raw = (v4si)self->base;
        f32 height = lane((v4sf)__builtin_mips5900_prot3w(raw));
        v4sf base = set_y(spot, height);
        v4sf forward = scale(self->direction, 18);
        displacement = add(base, forward);
        place = add(displacement, rise);
    } else {
        v4sf lift = (v4sf)pack(0, 5, 0, 0);
        v4sf rise = (v4sf)pack(0, 2, 0, 0);
        put(out->end, add(to, lift));
        v4sf forward = scale(self->direction, 25);
        displacement = add(forward, rise);
        place = add(from, displacement);
    }
    put(out->start, place);
    func_002BB9F8(out, self->mask);
    if (self->flags & 2) {
        Basis basis;
        func_00441F40(&basis);
        Name key = D_006F9010;
        func_00277D0C(self, key, &basis);
        v4sf delta = set_y(sub(basis.pos, (v4sf)self->position), 0);
        f32 distance = __builtin_sqrtf(dot(delta, delta)) * 1.9753964f;
        v4sf side = scale(cross(self->facing, up_axis()), self->side);
        v4sf offset = scale(normalized(side), distance);
        put(out->end, add((v4sf)out->end, offset));
        put(out->start, add((v4sf)out->start, offset));

        Matrix inverse, rotation;
        func_00441F40(&inverse);
        func_00441F40(&rotation);
        v4si facing = (v4si)self->facing;
        basis.z = facing;
        v4sf up = up_axis();
        basis.y = up;
        basis.x = cross((v4sf)facing, up);
        func_00359F44(&inverse, &basis);
        v4si end = (v4si)apply(inverse, (v4sf)out->end);
        v4si start = (v4si)apply(inverse, (v4sf)out->start);
        identity(rotation);
        f32 angle = lane((v4sf)self->tilt) * self->factor * -0.7853982f * abs_f(self->side);
        rotation = rotate_y(angle);
        func_00441F70(&basis, &basis, &rotation);

        /* matching device: keep both local endpoints in the VU for the two transforms. */
        register v4sf target asm("vf4") = (v4sf)end;
        register v4sf eye asm("vf5") = (v4sf)start;
        asm("" : "+j"(target), "+j"(eye));
        /* matching device: zero shares its register with the later normal copy. */
        register v4sf zero asm("vf3") = sub(vz, vz);
        asm("" : "+j"(zero));

        /* matching device: preserve the transformed endpoints in separate registers. */
        v4sf worldTarget = apply(basis, target);
        asm("" : "=j"(target) : "0"(worldTarget));
        put(out->end, target);
        register v4sf worldEye asm("vf6");
        asm("" : "=j"(worldEye) : "0"(apply(basis, eye)));
        put(out->start, worldEye);

        /* matching device: the ray stays live across both dot products. */
        register v4sf ray asm("vf7");
        asm("" : "=j"(ray) : "0"(sub(target, worldEye)));
        /* matching device: reuse the local eye register for the facing direction. */
        register v4sf direction asm("vf5") = self->facing;
        asm("" : "+j"(direction));
        /* matching device: each reduction overwrites its own copy of the plane normal. */
        register v4sf normal asm("vf2") = sub(zero, direction);
        v4sf gap = sub((v4sf)self->position, worldEye);
        register v4sf copy asm("vf3") = __builtin_mips5900_vmove(15, normal, normal);
        asm("" : "+j"(normal), "+j"(copy));
        f32 denominator = dot(normal, ray);
        f32 numerator = dot(copy, gap);
        /* matching device: release the ray register here to schedule the denominator first. */
        asm("" : "=j"(target) : "0"(add(scale(ray, numerator / denominator), worldEye)) : "vf7");
        put(out->end, target);
        func_002BB9F8(out, self->mask);
    }
}
