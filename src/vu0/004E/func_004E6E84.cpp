#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* vf0 holds {0, 0, 0, 1}. */
register Vec unit asm("vf0");

struct Name { u128 a, b; };
struct Model;

extern "C" {
extern s32 D_00649910;
extern const Name D_006E4480, D_006E44A0, D_006E44C0, D_006E44E0, D_006E4500;
extern const char D_006E4520[];
void *_Znwj(u32) throw();
void func_00275460(Model *, void *, s128, s128, const Name &, const Name &) throw();
s32 func_00276780(Model *, const Name &);
s32 func_00276B68(Model *, const Name &, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
Name Octaword_fromText(const char *) throw();
void func_00441F40(void *);
f32 func_0044BD5C(s128, s32);
s128 func_0044BD80(s128, s32, f32);
}

/* A reference to one component of a vector. */
struct Component {
    s128 *vector;
    s32 axis;
    Component(s128 *v, s32 i) : vector(v), axis(i) {}
    f32 get() const { return func_0044BD5C(*vector, axis); }
    const Component &operator=(f32 f) const
    {
        s128 *v = vector;
        *v = func_0044BD80(*v, axis, f);
        return *this;
    }
    const Component &operator=(const Component &o) const { return *this = o.get(); }
};

struct Vector {
    s128 q;
    Component operator[](s32 i) { return Component(&q, i); }
};

struct Model {
    u8 data[0x180];
    Model(void *owner, s128 position, s128 direction, Name key, const Name &motion) throw()
    {
        func_00275460(this, owner, position, direction, key, motion);
    }
    void run(const Name &motion, f32 rate)
    {
        if (func_00276B68(this, motion, 0, 0, rate))
            func_002767F4(this);
        func_002773D4(this, 0, 0);
    }
    void play(const Name &source, f32 rate)
    {
        Name motion = source;
        run(motion, rate);
    }
};

/* matching device: the union makes the pointer store alias the name copy, so the store stays after it. */
union ModelSlot { Model *model; char bytes[4]; };

/* Partial layout. Field names are placeholders. */
struct Prop {
    ModelSlot slot;
    u8 pad4[12];
    Vector position;
    f32 field20, field24;
    bool field28;
    f32 field2C;
    u8 matrix[0x40];
    s32 field70;
    f32 field74, field78;
};

/* matching device: one ppacw joins the low words of two floats without a conversion. */
static inline s128 pair(f32 high, f32 low)
{
    s128 lanes;
    __asm__("ppacw %0,%1,%2" : "=r"(lanes) : "r"(high), "r"(low));
    return lanes;
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = pair(y, x);
    s128 zw = pair(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The vector {0, 0, -1, 0}. */
static inline s128 backward()
{
    /* matching device: v and zero start unset; the masks together write every lane. */
    Vec v, zero;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return (s128)__builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Name toName(const char *text) { return Octaword_fromText(text); }

static inline Model *create(const Name &key)
{
    return new Model(0, vec4(0.0f, 0.0f, 0.0f, 1.0f), backward(), key, toName(D_006E4520));
}

static inline void start(ModelSlot &slot, Model *model, const Name &source)
{
    Name motion = source;
    slot.model = model;
    model->run(motion, 1.0f);
}

/* Creates the model that D_00649910 selects, starts its motion and resets the placement fields. */
extern "C" void func_004E6E84(Prop *self)
{
    func_00441F40(self->matrix);
    if (!D_00649910) {
        Model *model = create(D_006E4480);
        start(self->slot, model, D_006E44A0);
    } else {
        Model *model = create(D_006E44C0);
        self->slot.model = model;
        {
            Name motion = D_006E44E0;
            func_00276780(model, motion);
        }
        self->slot.model->play(D_006E4500, 1.0f);
    }
    self->position[0] = self->position[1] = self->position[2] = 0.0f;
    self->field20 = 0.0f;
    self->field24 = 0.0f;
    self->field2C = 0.0f;
    self->field74 = 0.0f;
    self->field78 = 0.01f;
    self->field28 = false;
    self->field70 = 0;
}
