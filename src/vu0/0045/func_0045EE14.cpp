#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: hold the low pair in t5 until the final pack. */
    register v4si xy asm("t5");
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: -mvu0-use-vf1-vf31 enables the matrix transform on VU0. */
struct Matrix { Vec row[4]; };
/* matching device: accumulate the four matrix rows in column order. */
static inline Vec Transform(const Matrix *m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m->row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, m->row[3], v, 8, v);
}

/* The six names and the threshold field are inferred from the index and label tests. */
struct Names { const char *data[6]; };
struct Name { s128 data[2]; };
struct Meter { u8 pad[0x24]; f32 value; };
struct Link { u8 pad[0x124]; Meter *meter; };
struct Object { u8 pad[0xE0]; void *model; u8 gap[0x50]; Link *link; };

extern "C" {
extern const Names D_006BC728;
extern const char D_006BC740[], D_006BC750[], D_006BC760[];
s32 func_0010F894(void *);
Matrix func_00105710(s32, const char *);
Name Octaword_fromText(const char *);
/* matching device: pass the point as a vector and the axis as a packed integer. */
void *BulletEntity_006A4030_create(Name *, const char *, v4si, s128, Object *);

void func_0045EE14(Object *p, s32 index)
{
    Names names = D_006BC728;
    const char *label;
    if (index < 4)
        label = D_006BC740;
    else if (p->link->meter->value < 130.0f)
        label = D_006BC750;
    else
        label = D_006BC760;
    Matrix m = func_00105710(func_0010F894(p->model), names.data[index]);
    Vec forward = (Vec)Pack(0.0f, 0.0f, -1.0f, 0.0f);
    Vec origin = (Vec)Pack(0.0f, 0.0f, 0.0f, 1.0f);
    v4si axis = (v4si)Transform(&m, forward);
    v4si point = (v4si)Transform(&m, origin);
    Name name = Octaword_fromText(label);
    BulletEntity_006A4030_create(&name, label, point, (s128)axis, p);
}
}
