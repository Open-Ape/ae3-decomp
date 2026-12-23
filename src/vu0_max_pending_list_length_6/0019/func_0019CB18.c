/* matching device: -mvu0-use-vf1-vf31 permits masked row updates. */
/* matching device: --param max-pending-list-length=6 interleaves the two matrices. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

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
s32 func_0019D028(void *);
void func_002764C8(void *);
void func_00278014(void *);
s32 func_00277C70(void *, s32, s128 *);
void func_0018C1CC(void *, s128 *, f32);

typedef struct { s128 lo, hi; } Name;
typedef struct Obj Obj;
struct Obj {
    struct {
        void *pad[2];
        s32 (*lookup)(Obj *, s128);
    } *vt;
};

Obj *entities_find_0020B130(Name *);
void Octaword_fromText(Name *, const char *);
void func_00285774(s32, s128, f32, s32, s32);
extern s128 D_006D2790;

s32 func_0019CB18(u8 *self)
{
    Name cleared;
    Matrix out, source, scale, tmp;
    void *obj, *sourceObj;
    s128 initial;
    f32 factor;
    s32 empty = 0;

    /* matching device: test each quadword with the packed zero comparison. */
    s32 lo = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x790));
    Name *name = (Name *)(self + 0x790);
    if (lo)
        empty = EQ128_ZERO(M2C_FIELD(self, s128 *, 0x7A0)) != 0;
    if (!(empty & 0xFF)) {
        Obj *o = entities_find_0020B130(name);
        M2C_FIELD(self, s32 *, 0x10) = o->vt->lookup(o, D_006D2790);
        Octaword_fromText(&cleared, 0);
        M2C_FIELD(self, Name *, 0x790) = cleared;
    }

    {
        s32 offset = M2C_FIELD(self, s32 *, 0x8FC) * 8;
        s32 arg = M2C_FIELD(self, s32 *, 0x900);
        s32 *target = M2C_FIELD(self, s32 **, 0x1C);
        u8 *base = self;
        func_00277170(target, arg, M2C_FIELD(base + offset, s32 *, 0x8F0));
    }
    {
        s32 offset = M2C_FIELD(self, s32 *, 0x954) * 8;
        s32 arg = M2C_FIELD(self, s32 *, 0x958);
        s32 *target = M2C_FIELD(self, s32 **, 0x1C);
        u8 *base = self;
        func_00277170(target, arg, M2C_FIELD(base + offset, s32 *, 0x948));
    }
    func_0017D2D8(self + 0x7F0);
    func_0019D028(self + 0x660);
    func_002764C8(M2C_FIELD(self, void **, 0x1C));
    obj = M2C_FIELD(self, void **, 0x1C);
    initial = M2C_FIELD(self, s128 *, 0x80);
    factor = func_00271EB8();
    sourceObj = M2C_FIELD(self, void **, 0x9A0);
    M2C_FIELD(obj, Vec *, 0x80) = __builtin_mips5900_vmulf(15, (Vec)initial, factor, (Vec)initial);
    if (sourceObj) {
        Vec input, x, y, z;
        /* matching device: share vf1 across the three row masks. */
        register Vec v asm("vf1");
        func_0020CAB0(&source, sourceObj);
        input = M2C_FIELD(M2C_FIELD(self, void **, 0x1C), Vec *, 0x80);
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
        func_00275F78(M2C_FIELD(self, void **, 0x1C), out.row);
    }
    func_00278014(M2C_FIELD(self, void **, 0x1C));
    func_00277C70(M2C_FIELD(self, void **, 0x1C), M2C_FIELD(self, s32 *, 0x20), (s128 *)(self + 0x30));
    func_00285774(1, M2C_FIELD(self, s128 *, 0x60), 10.0f, M2C_FIELD(self, s32 *, 4), 0);
    s128 point = M2C_FIELD(M2C_FIELD(self, void **, 0x1C), s128 *, 0x40);
    func_0018C1CC(self + 0x974, &point, 1.0f);
    return 0;
}
