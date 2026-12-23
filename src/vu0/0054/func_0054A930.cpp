#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below and from the matched attack functions. */
/* matching device: a name copied as aligned text, which does not conflict with the vector loads. */
struct Name { char text[32]; } __attribute__((aligned(16)));
struct Handle { u16 id, generation; };
struct Matrix {
    s128 x, y, z;
    Vec position;
    Matrix();
};
struct Missile;
struct Message {
    s128 direction;
    s128 position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(Vec direction, Vec position, f32 strength, s128 key, s64 serial)
        : direction((s128)direction), position((s128)position), strength(strength), key(key), serial(serial) {}
};
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 findJoint(s128, Matrix *) throw();
    virtual void v4();
    virtual void v5();
    virtual s32 onHit(Missile *, s32, Message *) throw();
};
struct Hit {
    Target *target;
    s32 part;
};
extern "C" void func_0044BE94(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    u8 active;
    ~HitList() { func_0044BE94(this); }
};
struct Settings {
    u8 pad[0x40];
    s128 key;
    u8 pad50[0x30];
    Name effect;
    u8 padA0[0xC0];
    Name sound;
    u8 pad180[0x24];
    f32 strength, radius;
};
struct Missile {
    u8 pad0[0x60];
    s128 position;
    u8 pad70[8];
    Settings *settings;
    u8 pad7C[4];
    f32 timer;
    s32 flags;

    bool has(s32 f) const { return flags & f; }
    bool isTriggered() const { return has(1); }
};
/* The noise other objects react to, with its priority. */
struct Noise { s128 position; s32 priority; };

extern "C" {
extern s64 D_006A2F28;
extern Noise D_00693E90;
extern const s128 D_006FB720;
extern const char D_006FB730[];
void func_002BD410(s128) throw();
/* matching device: the list is returned by value here; the definition takes its address as the first argument. */
HitList func_0028552C(s128, f32, Missile *, s32) throw();
void func_00441F40(Matrix *) throw();
void func_0035AB88(Name *, const char *) throw();
/* matching device: the last vector is passed as floats and the result is unused here; the definition takes integers and returns a pointer. */
void func_00165494(Handle *, const Name *, s128, s128, Vec) throw();
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void func_0020AF68(Missile *) throw();
/* matching device: the vector is returned as floats here; the definition returns integers. */
Vec func_002EA5F4() throw();
f32 func_004748AC(Vec, Vec) throw();
}

inline Matrix::Matrix() { func_00441F40(this); }

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline Vec axisZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

static inline void makeNoise(s128 position, s32 priority)
{
    if (D_00693E90.priority < priority) {
        D_00693E90.position = position;
        D_00693E90.priority = priority;
    }
}

extern "C" void func_0054A930(Missile *self)
{
    if (self->timer < 0.0f) {
        s64 serial = nextSerial();
        Handle effect;
        {
            Name name = self->settings->effect;
            func_00165494(&effect, &name, self->position, pack(3.0f, 3.0f, 3.0f, 0.0f), axisZ());
        }
        func_0036252C(&self->settings->sound, self->position, 64, 64, 0, 0, 0, 1.0f);
        func_002BD410(self->position);
        HitList hits = func_0028552C(self->position, self->settings->radius, self, 4);
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            Matrix joint;
            if (target != (Target *)self && (u8)target->findJoint(D_006FB720, &joint)) {
                s32 part = hits.data[i].part;
                f32 strength = self->settings->strength;
                s128 key = self->settings->key;
                Message message(normalized(sub(joint.position, (Vec)self->position)), (Vec)self->position,
                                strength, key, serial);
                target->onHit(self, part, &message);
            }
        }
        func_0020AF68(self);
        makeNoise(self->position, 9);
    } else if (!self->isTriggered()) {
        Vec offset = sub(func_002EA5F4(), (Vec)self->position);
        if (!(func_004748AC(offset, offset) > 100.0f)) {
            Name name;
            self->flags |= 1;
            self->timer = -1.0f;
            func_0035AB88(&name, D_006FB730);
            func_0036252C(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
        }
    }
}
