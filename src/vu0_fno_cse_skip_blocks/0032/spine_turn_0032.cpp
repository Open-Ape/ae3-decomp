/* Per-frame update of a character that turns its spine joint while it aims and carries a hat (or another model) on
   its hat point. Field names are inferred.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 registers, and -fno-cse-skip-blocks keeps the joint address
   that is formed after the angle choice apart from the one formed before it. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair64 __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = Pair(x, y);
    Words zw = Pair(z, w);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 WithW(u128 v, f32 w)
{
    Words t;
    /* matching device: insert the scalar straight from its general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((Pair64)__builtin_mips5900_prot3w(t), (Pair64)v);
}

struct Row { u128 q; };
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Row r[4];
    Matrix() { func_00441F40(this); }
};
struct Name { u128 q[2]; };

struct Part { u8 pad0[0x30]; u8 hat; u8 pad31[0xFC - 0x31]; void *skeleton; };
struct Rig { Part *part; };
struct Slot { u8 pad0[4]; Rig *rig; };
struct Body { u8 pad0[0x2E4]; Slot *slot; };
struct Attachment { void *vtable; void *model; void *carrier; };
struct State {
    u8 pad0[4];
    Body *body;
    u8 pad8[0x2C];
    Attachment *hat;
    u8 pad38[0x10];
    u8 sight[0x68];
    s32 aimHand;
};
struct Global { u8 pad0[0x120]; u8 leanForward; };

extern "C" {
extern const Name D_0070A170;     /* "jnt_spin1" */
extern const char D_0070A190[];   /* "jnt_hatpoint" */
extern Global *D_0069712C;
s32 func_003439A0(Body *, s32);
Matrix *func_0023CDB4(void *);
s32 func_0023C168(void *, Name *);
void func_0023CF80(void *);
void func_00342B88(Body *);
s32 func_00350970();
void func_0033A950(void *, s32);
s32 func_0033A4D0(Rig *, const char *);
const Matrix *func_0033A6D4(Rig *, s32);
const Matrix *func_00344E88(Body *);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0033A404(void *, const Matrix &);
void func_0033C3E0(Attachment *);
void func_00353694(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = Pack(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

extern "C" void func_003269B0(State *self)
{
    Body *body = self->body;
    if (func_003439A0(body, 2) && self->aimHand >= 0) {
        f32 angle = 0.3141592f;
        void *skeleton = body->slot->rig->part->skeleton;
        Matrix *joints = func_0023CDB4(skeleton);
        Name name = D_0070A170;
        s32 index = func_0023C168(skeleton, &name);
        const Matrix *before = &joints[index];
        Row position = before->r[3];
        if (!D_0069712C->leanForward)
            angle = -0.20943949f;
        /* matching device: the scaled index is the first operand of this second address. */
        Matrix *joint = (Matrix *)(index * sizeof(Matrix) + (u32)joints);
        Matrix turn = RotY(angle);
        joint->r[0] = turn.r[0];
        joint->r[1] = turn.r[1];
        joint->r[2] = turn.r[2];
        joint->r[3] = position;
        func_0023CF80(skeleton);
        func_00342B88(body);
    }
    if (func_00350970() == 1) {
        Attachment *hat = self->hat;
        void *model = hat->model;
        if (!hat->carrier) {
            bool shown = body->slot->rig->part->hat != 0;
            func_0033A950(model, shown);
            if (shown) {
                Rig *rig = body->slot->rig;
                const Matrix *point = func_0033A6D4(rig, func_0033A4D0(rig, D_0070A190));
                Matrix world = *func_00344E88(body) * *point;
                world.r[3].q = WithW(world.r[3].q, 1.0f);
                func_0033A404(model, world);
            }
        } else {
            func_0033A950(model, 1);
            func_0033C3E0(hat);
        }
    }
    func_00353694(self->sight);
}
