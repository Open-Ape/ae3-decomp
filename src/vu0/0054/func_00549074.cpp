#include "common.h"
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
register v4sf vz asm("vf0");

/* matching device: use the VU accumulator for XYZ and clear W separately. */
static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    v4sf z = vz;
    return __builtin_mips5900_vmulbc(8, z, z, 1, v);
}

static inline v4sf UnitY()
{
    /* matching device: reserve a VU destination. The two masks define XZW and Y
       before any component is read by the cross product. */
    v4sf v;
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, vz, vz, v);
    return __builtin_mips5900_vaddbc(2, vz, vz, 8, v);
}

/* Inferred from the basis updates and model calls. */
struct Matrix { v4sf x, y, z, pos; };
struct Obj {
    u8 pad0[0x30];
    u128 previous;
    u8 pad40[0x20];
    u128 pos, dir;
    u8 pad80[0x264 - 0x80];
    void *model;
    u8 pad268[0x300 - 0x268];
    u8 part[0x20];
    s32 flag;
    u8 pad324[0x354 - 0x324];
    s32 index, mode;
};

extern "C" {
void func_00441F40(Matrix *);
u128 func_0044BE04(u128);
u128 func_0044C3C8(u128, f32);
void func_002CA174(Matrix *, u128 *);
s32 func_0026B0CC(void *, s32, s32);
void func_00267F8C(void *, Matrix *);
void func_002C7874(u128 *);
void *func_002689F8(void *);
void *func_00268A50(void *);
s32 func_00285C44(void *, Obj *, s32, s32);
s32 func_002460A0(void *, Obj *);
void func_00246604(void *);
void func_0026B3A4(void *, s32);

void func_00549074(Obj *self)
{
    Matrix m;
    func_00441F40(&m);
    u128 *pos = &self->pos;
    m.z = (v4sf)func_0044BE04(self->dir);
    v4sf v = Cross(UnitY(), m.z);
    u128 x = func_0044BE04((u128)v);
    /* matching device: reload the Z row into vf2 before transferring the new X row. */
    register v4sf z asm("vf2") = m.z;
    asm("" : "+r"(x) : "j"(z));

    m.x = (v4sf)x;
    m.y = Cross(z, (v4sf)x);
    m.pos = (v4sf)func_0044C3C8(*pos, 1.0f);
    self->previous = *pos;
    func_002CA174(&m, pos);
    s32 mode = self->mode;
    /* The slot table starts at 0x348 and is indexed in eight-byte steps. */
    func_0026B0CC(self->model, mode, *(s32 *)((u32)self + ((u32)self->index << 3) + 0x348));
    func_00267F8C(self->model, &m);
    func_002C7874(pos);
    func_00285C44(func_002689F8(self->model), self, -1, 0);
    func_002460A0(func_00268A50(self->model), self);
    func_00246604(self->part);
    if (!self->flag)
        func_0026B3A4(self->model, 0);
}
}
