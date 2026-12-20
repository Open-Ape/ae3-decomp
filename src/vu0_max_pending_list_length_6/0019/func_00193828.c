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
void func_0018C1CC(void *, s128 *, f32);

s32 func_00193828(u8 *self)
{
    Matrix out, source, scale, tmp;
    void *obj, *sourceObj;
    s128 initial;
    f32 factor;

    {
        s32 offset = M2C_FIELD(self, s32 *, 0x86C) * 8;
        s32 arg = M2C_FIELD(self, s32 *, 0x870);
        s32 *target = M2C_FIELD(self, s32 **, 0x2C);
        u8 *base = self;
        func_00277170(target, arg, M2C_FIELD(base + offset, s32 *, 0x860));
    }
    {
        s32 offset = M2C_FIELD(self, s32 *, 0x8C4) * 8;
        s32 arg = M2C_FIELD(self, s32 *, 0x8C8);
        s32 *target = M2C_FIELD(self, s32 **, 0x2C);
        u8 *base = self;
        func_00277170(target, arg, M2C_FIELD(base + offset, s32 *, 0x8B8));
    }
    func_0017D2D8(self + 0x760);
    func_002764C8(M2C_FIELD(self, void **, 0x2C));
    obj = M2C_FIELD(self, void **, 0x2C);
    initial = M2C_FIELD(self, s128 *, 0x90);
    factor = func_00271EB8();
    sourceObj = M2C_FIELD(self, void **, 0x1C);
    M2C_FIELD(obj, Vec *, 0x80) = __builtin_mips5900_vmulf(15, (Vec)initial, factor, (Vec)initial);
    if (sourceObj) {
        Vec input, x, y, z;
        /* matching device: share vf1 across the three row masks. */
        register Vec v asm("vf1");
        func_0020CAB0(&source, sourceObj);
        input = M2C_FIELD(M2C_FIELD(self, void **, 0x2C), Vec *, 0x80);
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
        func_00275F78(M2C_FIELD(self, void **, 0x2C), out.row);
    }
    func_00278014(M2C_FIELD(self, void **, 0x2C));
    func_00277C70(M2C_FIELD(self, void **, 0x2C), M2C_FIELD(self, s32 *, 0x30), (s128 *)(self + 0x40));
    s128 point = M2C_FIELD(M2C_FIELD(self, void **, 0x2C), s128 *, 0x40);
    func_0018C1CC(self + 0x900, &point, 1.0f);
    return 0;
}
