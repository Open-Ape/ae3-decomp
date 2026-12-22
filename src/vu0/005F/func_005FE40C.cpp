/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the last row of the identity matrix. */
register Vec unit asm("vf0");

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack pairs of float lanes without a conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* The rows are an array: the copy then keeps each row load behind the previous row store. */
struct Matrix {
    Vec r[4];
    Matrix() {}
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};
struct Pose {
    s128 x, y, z, w;
};
struct Name {
    s128 a, b;
};
struct Placement {
    bool active;
    s128 point;
    s128 direction;
    Pose pose;
};
struct Source {
    struct Table {
        void *slot0, *slot4;
        Placement *(*find)(Source *, s128);
    } *vtable;
};
struct Object;
struct Owner {
    u8 pad[0x14];
    u8 *parts;
};

extern "C" {
extern const Name D_0071B440;
extern const s128 D_0071B460;
s32 func_00221668(Source *);
void func_0037A7D0(const Name &);
/* matching device: declared here on the local types; the definitions use their own names for the same data. */
const Matrix *func_0037A1CC(void *);
void func_00441F40(Pose *);
}

/* Moves a point by a matrix. */
static inline Vec Apply(const Matrix &m, Vec p)
{
    /* t and o only fill the unused pass-through operand; every lane is written. */
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], p, 8, o);
    return o;
}

/* Marks the output as active, then builds the identity pose through a scratch copy. The row order is the
   order of the stores in the retail code. */
struct IdentityPose : Pose {
    IdentityPose(bool &active)
    {
        Pose m;
        func_00441F40(&m);
        active = true;
        Words lastRow = __builtin_mips5900_prot3w((Words)unit);
        /* matching device: the vf0 result depends on the flag, so the flag is stored before the rows are built. */
        __asm__("" : "+r"(lastRow) : "m"(active));
        Pair zero = (Pair)(__int128_t)0;
        Pair rowW = __builtin_mips5900_pcpyud(zero, (Pair)lastRow);
        Pair rowY = __builtin_mips5900_pcpyud(rowW, zero);
        Words rowX = __builtin_mips5900_prot3w((Words)rowY);
        Words rowZ = __builtin_mips5900_prot3w(rowX);
        m.w = (s128)rowW;
        m.y = (s128)rowY;
        m.x = (s128)rowX;
        m.z = (s128)rowZ;
        this->w = m.w;
        this->y = m.y;
        this->x = m.x;
        this->z = m.z;
    }
};

static inline void Set(Placement *out, s128 point, s128 direction, const Pose &pose)
{
    out->point = point;
    out->direction = direction;
    out->pose = pose;
}

/* Finds the placement of a source and fills it with a point, a direction and the identity pose.
   Names are inferred; the third argument is unused. */
extern "C" void func_005FE40C(Owner *self, Source *source, s32, s128 point)
{
    if (func_00221668(source)) {
        Name name = D_0071B440;
        func_0037A7D0(name);
        Placement *out = source->vtable->find(source, D_0071B460);
        if (out) {
            Matrix m = *func_0037A1CC(self->parts + 0x660);
            Vec moved = Apply(m, (Vec)MakeVec4(0.0f, 0.0f, 1.0f, 1.0f));
            s128 direction = (s128)moved;
            Set(out, point, direction, IdentityPose(out->active));
        }
    }
}
