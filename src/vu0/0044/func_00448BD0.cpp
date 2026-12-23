#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: -mvu0-use-vf1-vf31 enables the matrix transform on VU0. */
struct Matrix { Vec row[4]; };
static inline Vec Transform(const Matrix *m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m->row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, m->row[3], v, 8, v);
}

/* Inferred from the position row, paired effect updates and count-controlled loop. */
struct Name { s128 data[2]; };
struct Object {
#ifdef VERSION_SCPS_15096
    u8 owner[0x1E0];
#else
    u8 pad[0x10];
    u8 owner[0x200];
#endif
    void *model;
    u8 gap214[0x6DC];
    u8 effect[0xA50], first[0x80], last[0x480], part[0x52C];
    s32 count;
    f32 scale;
};
extern "C" {
extern const char D_006B9540[], D_006B9558[];
Matrix func_0010F56C(void *, const char *);
s128 func_001063BC(s128);
f32 func_00107000(s128, s128);
void func_0010D080(void *, s128);
void func_0010CD14(void *);
s128 func_00359D08();
Name Octaword_fromText(const char *);
void BulletEntity_006AEAB8_create(Name *, const char *, s128, s128, void *);
void *func_00107118(s32, void *, void *, void *, void *, s32);

void func_00448BD0(Object *p)
{
    Matrix m = func_0010F56C(p->model, D_006B9540);
    s128 pos = (s128)m.row[3];
    Vec axis = Transform(&m, (Vec)Pack(-1.0f, 0.0f, 0.0f, 0.0f));
    s128 dir = func_001063BC(pos);
    if (func_00107000((s128)axis, dir) < 0.5f)
        dir = (s128)axis;
    func_0010D080(p->effect, pos);
    func_0010CD14(p->effect);
    for (s32 i = 0; i < p->count; ++i) {
        Vec delta = (Vec)func_00359D08();
        delta = __builtin_mips5900_vmulf(15, delta, p->scale, delta);
        Vec target = __builtin_mips5900_vadd(15, (Vec)dir, delta, delta);
        Name name = Octaword_fromText(D_006B9558);
        BulletEntity_006AEAB8_create(&name, D_006B9558, pos, (s128)target, p->owner);
    }
    func_0010CD14(func_00107118(0, p->first, p->first, p->first, p->last, 0));
    func_0010CD14(p->part);
}
}
