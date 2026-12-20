/* matching device: -mvu0-use-vf1-vf31 permits masked row updates. */
/* matching device: --param max-pending-list-length=6 interleaves the two matrices. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec row[4]; } Matrix;
/* matching device: use the homogeneous VU row. */
register Vec vf0 asm("vf0");

s32 func_00277170(s32 *, s32, s32);
f32 func_00271EB8(void);
void func_0020CAB0(Matrix *, void *);
void func_00441F40(void *);
Vec *func_00441F70(Vec *, Vec *, Vec *);
s32 func_00275F78(void *, Vec *);
void func_0017D2D8(void *);
void func_002764C8(void *);
void func_00278014(void *);
s32 func_00277C70(void *, s32, s128 *);
void func_00277E6C(Matrix *, void *, void *);
s32 func_00275ED4(void *, s32);
void func_00285774(s32, s128, s32, s32, f32);
void func_0018731C(void *);
extern u8 D_00732730[];
extern u8 D_006354E9, D_006354E0;

/* The update slot and the state address follow the virtual call at offset 0x54. */
typedef struct Obj Obj;
struct Obj {
    struct {
        u8 pad[0x54];
        s32 (*update)(Obj *, void *);
    } *vt;
};

s32 func_0018F6D4(u8 *self)
{
    Matrix out, source, scale, tmp;
    void *obj, *sourceObj;
    s128 initial;
    f32 factor;

    {
        s32 offset = M2C_FIELD(self, s32 *, 0xCCC) * 8;
        s32 arg = M2C_FIELD(self, s32 *, 0xCD0);
        s32 *target = M2C_FIELD(self, s32 **, 0x20);
        u8 *base = self;
        func_00277170(target, arg, M2C_FIELD(base + offset, s32 *, 0xCC0));
    }
    {
        s32 offset = M2C_FIELD(self, s32 *, 0xD24) * 8;
        s32 arg = M2C_FIELD(self, s32 *, 0xD28);
        s32 *target = M2C_FIELD(self, s32 **, 0x20);
        u8 *base = self;
        func_00277170(target, arg, M2C_FIELD(base + offset, s32 *, 0xD18));
    }
    obj = M2C_FIELD(self, void **, 0x20);
    initial = M2C_FIELD(self, s128 *, 0x80);
    factor = func_00271EB8();
    sourceObj = M2C_FIELD(self, void **, 0xD90);
    M2C_FIELD(obj, Vec *, 0x80) = __builtin_mips5900_vmulf(15, (Vec)initial, factor, (Vec)initial);
    if (sourceObj) {
        Vec input, x, y, z;
        /* matching device: share vf1 across the three row masks. */
        register Vec v asm("vf1");
        func_0020CAB0(&source, sourceObj);
        input = M2C_FIELD(M2C_FIELD(self, void **, 0x20), Vec *, 0x80);
        func_00441F40(&tmp);
        /* Leave only one input component in each of the first three rows. */
        v = input;
        scale.row[3] = vf0;
        tmp.row[3] = vf0;
        x = __builtin_mips5900_vsub(14, v, v, v);
        y = __builtin_mips5900_vsub(13, v, v, v);
        z = __builtin_mips5900_vsub(11, v, v, v);
        tmp.row[0] = x;
        scale.row[0] = x;
        scale.row[1] = y;
        tmp.row[2] = z;
        scale.row[2] = z;
        tmp.row[1] = y;
        func_00441F40(&out);
        /* matching device: pass the source matrix in a1. */
        register Vec *src asm("a1") = source.row;
        /* matching device: keep a1 live after setting up the output. */
        asm("" : "+r"(src));
        func_00441F70(out.row, src, scale.row);
        func_00275F78(M2C_FIELD(self, void **, 0x20), out.row);
    }
    func_0017D2D8(self + 0x7D0);
    if (!M2C_FIELD(self, s32 *, 0xD94))
        func_002764C8(M2C_FIELD(self, void **, 0x20));
    func_00278014(M2C_FIELD(self, void **, 0x20));
    func_00277C70(M2C_FIELD(self, void **, 0x20), M2C_FIELD(self, s32 *, 0x28), (s128 *)(self + 0x30));
    if (M2C_FIELD(self, s32 *, 0x7A8) == 1) {
        void *extra;
        Obj *o;
        u8 *state = self + 0x8A0;
        func_00277E6C(&tmp, M2C_FIELD(self, void **, 0x20), D_00732730);
        extra = M2C_FIELD(self, void **, 0x8BC);
        if (extra)
            func_00275F78(extra, tmp.row);
        o = M2C_FIELD(self, Obj **, 0x8A0);
        o->vt->update(o, state);
        if (M2C_FIELD(self, u8 *, 0xC74)) {
            void *body = M2C_FIELD(self, void **, 0x20);
            M2C_FIELD(body, u8 *, 0x176) = func_00275ED4(M2C_FIELD(self, void **, 0x8BC), 0) ^ 1;
        }
    }
    func_00285774(1, M2C_FIELD(self, s128 *, 0x60), M2C_FIELD(self, s32 *, 4), 0, 10.0f);
    s32 enabled = 0;
    if (D_006354E9)
        enabled = !D_006354E0;
    if (enabled & 0xFF)
        func_0018731C(self + 0x3D0);
    return 0;
}
