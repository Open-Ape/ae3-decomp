/* Two neighbouring character handlers: the mantle and hair joint chains (func_00328048) and the glow that pulses
   beside the character (func_003283D8). They share one constant pool. */
/* matching device: enable VU0 for the vector math. */
#include "link_chain.h"

/* Link with its last two fields typed: the joint whose body the link must stay clear of, and that body's radius.
   Field meanings are inferred from the values. */
struct BodyLink {
    const char *name;
    s32 parent;
    f32 length, first, second;
    const char *body;
    f32 radius;
};

/* (0, 1, 0) as UnitY in link_chain.h. The W lane is zero. */
static inline u128 UpAxis()
{
    /* matching device: read the last operand of each step through a copy of vf0. */
    Vec base = unit;
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, base, v);
    v = __builtin_mips5900_vaddbc(2, unit, base, 8, v);
    return (u128)v;
}

extern "C" void func_00328048(State *self)
{
    if (func_00350970() == 0) {
        {
            const BodyLink links[] = {
                { "FL1", -1, 1.0f, 0.6f, 0.6f, NULL, 0.0f },
                { "FL2", 0, 0.9f, 1.0f, 1.0f, "jnt_legL2", 3.2f },
                { "FL3", 1, 0.8f, 0.0f, 0.0f, "jnt_legL2", 2.0f },
                { "FR1", -1, 1.0f, 0.6f, 0.6f, NULL, 0.0f },
                { "FR2", 3, 1.0f, 1.0f, 1.0f, "jnt_legR2", 3.5f },
                { "FR3", 4, 0.8f, 0.0f, 0.0f, "jnt_legR2", 3.0f },
            };
            void *chains = self->actor->slot->chains;
            func_0033BC38(chains, 0, MakeChain(6, (const Link *)links, "jnt_mantle", "jnt_root",
                                               Pack(0.0f, 0.0f, -10.0f, 0.0f), UpAxis(), 0.3490658f, 0.0f), 0);
        }
        {
            const BodyLink links[] = {
                { "BL1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "BL2", 0, 0.8f, 0.8f, 0.8f, "jnt_spin2", 2.0f },
                { "BL3", 1, 0.5f, 0.8f, 1.0f, "jnt_pelvis", 2.5f },
                { "BL4", 2, 0.3f, 0.0f, 0.0f, NULL, 0.0f },
                { "BR1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "BR2", 4, 0.8f, 0.8f, 0.8f, "jnt_spin2", 2.0f },
                { "BR3", 5, 0.5f, 0.8f, 1.0f, "jnt_pelvis", 2.5f },
                { "BR4", 6, 0.3f, 0.0f, 0.0f, NULL, 0.0f },
            };
            void *chains = self->actor->slot->chains;
            func_0033BC38(chains, 1, MakeChain(8, (const Link *)links, "jnt_mantle", "jnt_spin2",
                                               Pack(0.0f, 0.0f, 10.0f, 0.0f), UpAxis(), 0.3490658f, 0.0f), 0);
        }
    } else {
        {
            const BodyLink links[] = {
                { "L1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "L2", 0, 0.6f, 1.0f, 1.0f, "jnt_pelvis", 1.7f },
                { "L3", 1, 0.5f, 0.0f, 0.0f, "jnt_legL2", 2.0f },
                { "LF1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "LF2", 3, 0.8f, 1.0f, 1.0f, "jnt_legL1", 1.7f },
                { "LF3", 4, 0.3f, 0.0f, 0.0f, "jnt_legL2", 1.5f },
                { "B1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "B2", 6, 0.8f, 1.0f, 1.0f, "jnt_pelvis", 2.0f },
                { "B3", 7, 0.4f, 0.0f, 0.0f, "jnt_pelvis", 3.0f },
                { "R1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "R2", 9, 0.6f, 1.0f, 1.0f, "jnt_pelvis", 2.0f },
                { "R3", 10, 0.4f, 0.0f, 0.0f, "jnt_legR2", 2.0f },
                { "RF1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "RF2", 12, 0.8f, 1.0f, 1.0f, "jnt_legR1", 2.0f },
                { "RF3", 13, 0.3f, 0.0f, 0.0f, "jnt_legR2", 1.5f },
            };
            void *chains = self->actor->slot->chains;
            func_0033BC38(chains, 0, MakeChain(15, (const Link *)links, "jnt_mant", "jnt_spin1",
                                               Pack(0.0f, -1.0f, 0.0f, 0.0f), UpAxis(), 0.3490658f, 0.0f), 0);
        }
        {
            const BodyLink links[] = {
                { "L1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "L2", 0, 0.4f, 0.8f, 1.05f, NULL, 0.0f },
                { "L3", 1, 0.2f, 0.0f, 0.0f, NULL, 0.0f },
                { "R1", -1, 1.0f, 1.0f, 1.0f, NULL, 0.0f },
                { "R2", 3, 0.4f, 0.6f, 1.0f, NULL, 0.0f },
                { "R3", 4, 0.2f, 0.0f, 0.0f, NULL, 0.0f },
            };
            void *chains = self->actor->slot->chains;
            func_0033BC38(chains, 1, MakeChain(6, (const Link *)links, "jnt_hair", "jnt_head",
                                               Pack(0.0f, 2.0f, 0.0f, 0.0f), UpAxis(), 0.26179934f, 0.0f), 0);
        }
    }
}

struct Row { u128 q; };
struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Row r[4];
    Matrix() { func_00441F40(this); }
};

/* Field names are inferred. */
struct Body {
    u8 pad0[0x210];
    u128 velocity;
    u8 pad220[0x24C - 0x220];
    f32 rise;
    u8 pad250[0x460 - 0x250];
    f32 scale;
    u8 pad464[0x477 - 0x464];
    u8 glowing;
    u8 pad478[0x680 - 0x478];
    Vec anchor;
};
struct BodyRef { u8 pad0[4]; Body *body; };
struct GlowModel { void *material; };
struct Glow {
    u8 pad0[4];
    GlowModel *model;
    u8 pad8[0x64];
    BodyRef *owner;
    u8 pad70[0xC];
    f32 size;
    u8 pad80[8];
    f32 time;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00344E88(Body *);
u128 func_00468E24(Matrix *, u128);
u128 func_0047DACC(u128, f32);
u128 func_0044C3C8(u128, f32);
void func_0033A404(GlowModel *, const Matrix &);
void func_0026AEEC(void *, u128, f32);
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

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix Scale(f32 x, f32 y, f32 z)
{
    Matrix m;
    Vec s = (Vec)func_0044BD3C(x, y, z, 0.0f);
    m.r[0].q = (u128)__builtin_mips5900_vsub(14, s, s, s);
    m.r[1].q = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.r[2].q = (u128)__builtin_mips5900_vsub(11, s, s, s);
    m.r[3].q = (u128)unit;
    return Matrix(m);
}

static inline Vec Times(Vec a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, a, s, o);
    return o;
}

static inline Vec Plus(Vec a, Vec b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, a, b, o);
    return o;
}

/* Pulses the glow size and alpha and places the glow midway between the leading body point and the anchor. */
extern "C" void func_003283D8(Glow *self)
{
    GlowModel *model = self->model;
    f32 size = self->size + func_0036DA14(self->time * 3.1415927f) * 0.1f;
    if (!self->owner->body->glowing)
        size = 0.0f;
    Matrix local = Scale(size, size, size) * RotX(-1.5707961f) * RotY(-1.5707961f);
    Matrix world = *func_00344E88(self->owner->body) * local;

    Body *body = self->owner->body;
    u128 point = func_00468E24(func_00344E88(body), func_0044BD3C(2.5f, 13.0f, 8.0f, 1.0f));
    f32 rise = body->rise;
    Vec ahead = Plus((Vec)point, Times((Vec)func_0047DACC(body->velocity, rise), body->scale));
    Vec middle = Plus(Times(ahead, 0.5f), Times(body->anchor, 0.5f));
    world.r[3].q = func_0044C3C8((u128)middle, 1.0f);
    func_0033A404(model, world);

    f32 alpha = func_0036DA14(self->time * 4.712389f) * 0.5f + 0.7f;
    func_0026AEEC(model->material, Pack(1.0f, 1.0f, 1.0f, alpha), 0.5f);
}
