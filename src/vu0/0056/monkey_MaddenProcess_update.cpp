/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// monkey_MaddenProcess_update: the step of an action that turns the model toward its target and plays one motion. The first call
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
extern f32 game_pictureTime;
extern const Name D_00707960, D_00707980, D_007079A0, D_007079C0, D_007079E0, D_00707A00;
extern const Name D_00707A20, D_00707A40, D_00707A60;
Matrix Puppet_markMatrixByName(Model *, const Name &);
s128 senses_getTarget(Target *);
void Puppet_setDirection(Model *, Vec);
s32 Puppet_setMotion(Model *, Name, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
f32 monkeyBody_addMadness(Owner *, f32);
s32 monkeyBody_canThrowGadget(Owner *);
void monkeyBody_throwGadget(Owner *);
void monkeyBody_showEmotionWithSound(Owner *, Name, Name);
void effects_playAt(Effect *, const void *, Vec);
s32 sound_playAt(const Name *, Vec, s32, s32, s32, s32, s32, f32);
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
    effects_playAt(&effect, &copy, position);
}

static inline void playSound(const Name &source, Vec position)
{
    Name name = source;
    sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
}

extern "C" s32 monkey_MaddenProcess_update(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    /* matching device: the second flag is tested as a byte. */
    if ((flags & 1) == 1 || (u8)((flags >> 1) & 1))
        return 1;
    if (self->elapsed < 0.0f) {
        Model *model = owner->model;
        s128 position = model->position;
        Matrix m = Puppet_markMatrixByName(model, Name(D_00707960));
        Vec mark = m * unit;
        Vec point = (Vec)senses_getTarget(owner->target);
        Puppet_setDirection(model, __builtin_mips5900_vsub(15, point, (Vec)position, point));
        if (Puppet_setMotion(model, D_00707980, 0, 0, 0.0f))
            Puppet_applyMotions(model);
        f32 length = Puppet_getMotionLength(model, 0, 0);
        self->elapsed = 0.0f;
        self->length = length;
        if (self->alarmed) {
            monkeyBody_addMadness(owner, owner->data->level);
            if (monkeyBody_canThrowGadget(owner))
                monkeyBody_throwGadget(owner);
            monkeyBody_showEmotionWithSound(owner, D_007079C0, D_007079A0);
            spawn<0>(D_007079E0, mark);
            playSound(D_00707A00, mark);
        } else {
            monkeyBody_showEmotionWithSound(owner, D_00707A40, D_00707A20);
            spawn<1>(D_00707A60, mark);
        }
    } else {
        self->elapsed += game_pictureTime;
    }
    if (self->elapsed >= self->length)
        return 2;
    return 0;
}
