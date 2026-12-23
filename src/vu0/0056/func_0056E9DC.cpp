/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_0056E9DC: the step of an action that turns the model toward its target and plays one motion. The first call
// starts the motion, a voice and an effect at the marked joint; it reports 2 once the motion's length has passed.
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the joint's origin. */
register Vec unit asm("vf0");

/* matching device: writing the stack copy through a union orders it after the owner's loads. */
union Half { char text[16]; s128 q; };
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &o) { ((Half *)&lo)->q = o.lo; ((Half *)&hi)->q = o.hi; }
};
/* matching device: each name passed to 00165578 has its own type, so it keeps its own stack slot. */
template<int slot> struct Text { s128 lo, hi; };
struct Matrix { s128 r[4]; Matrix(const Matrix &); };
struct Effect { s32 id; } __attribute__((aligned(16)));

struct Model {
    u8 pad[0x40];
    s128 position;
};
struct Data {
    u8 pad[0x354];
    f32 level;
};
struct Target;
struct Owner {
    u8 pad[8];
    Data *data;
    u8 padC[8];
    Model *model;
    u8 pad18[8];
    Target *target;
};
struct Action {
    void *vt;
    Owner *owner;
    u8 pad8[0x58];
    f32 elapsed, length;
    bool alarmed;
};

extern "C" {
extern f32 D_00635488;
extern const Name D_00707960, D_00707980, D_007079A0, D_007079C0, D_007079E0, D_00707A00;
extern const Name D_00707A20, D_00707A40, D_00707A60;
Matrix func_00277E6C(Model *, const Name &);
s128 func_003167D4(Target *);
void func_00276538(Model *, Vec);
s32 func_00276B68(Model *, Name, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
f32 func_00310624(Owner *, f32);
s32 func_00310358(Owner *);
void func_003102D4(Owner *);
void func_003104CC(Owner *, Name, Name);
void func_00165578(Effect *, const void *, Vec);
s32 func_0036252C(const Name *, Vec, s32, s32, s32, s32, s32, f32);
}

static inline Vec operator*(const Matrix &m, Vec p)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], p, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], p, 8, o);
    return o;
}

template<int slot> static inline void spawn(const Name &source, Vec position)
{
    Effect effect;
    Name name(source);
    Text<slot> copy;
    copy.lo = source.lo;
    copy.hi = source.hi;
    func_00165578(&effect, &copy, position);
}

static inline void playSound(const Name &source, Vec position)
{
    Name name = source;
    func_0036252C(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

extern "C" s32 func_0056E9DC(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    /* matching device: the second flag is tested as a byte. */
    if ((flags & 1) == 1 || (u8)((flags >> 1) & 1))
        return 1;
    if (self->elapsed < 0.0f) {
        Model *model = owner->model;
        s128 position = model->position;
        Matrix m = func_00277E6C(model, Name(D_00707960));
        Vec mark = m * unit;
        Vec point = (Vec)func_003167D4(owner->target);
        func_00276538(model, __builtin_mips5900_vsub(15, point, (Vec)position, point));
        if (func_00276B68(model, D_00707980, 0, 0, 0.0f))
            func_002767F4(model);
        f32 length = func_002773D4(model, 0, 0);
        self->elapsed = 0.0f;
        self->length = length;
        if (self->alarmed) {
            func_00310624(owner, owner->data->level);
            if (func_00310358(owner))
                func_003102D4(owner);
            func_003104CC(owner, D_007079C0, D_007079A0);
            spawn<0>(D_007079E0, mark);
            playSound(D_00707A00, mark);
        } else {
            func_003104CC(owner, D_00707A40, D_00707A20);
            spawn<1>(D_00707A60, mark);
        }
    } else {
        self->elapsed += D_00635488;
    }
    if (self->elapsed >= self->length)
        return 2;
    return 0;
}
