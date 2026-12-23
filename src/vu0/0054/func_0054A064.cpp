#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* Layouts inferred from the uses below and from the matched attack functions. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Matrix {
    s128 x, y, z;
    Vec position;
    Matrix() {}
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
struct Ray {
    s128 position, normal;
    u8 pad20[12];
    bool found;
};
struct Missile {
    u8 pad0[0x60];
    s128 previous, position;
    u8 pad80[0x50];
    void *owner;
    u8 padD4[8];
    s16 state;
    u16 flags;

    bool isDone() const { return flags & 1; }
};

extern "C" {
extern s64 D_006A2F28;
extern const s128 D_006FB5E0;
extern const char D_006FB5F0[], D_006FB608[];
Ray func_0028FFB0(s128, s128, void *, f32, s32, s32) throw();
void func_002BD410(s128) throw();
/* matching device: the list is returned by value here; the definition takes its address as the first argument. */
HitList func_0028552C(s128, f32, Missile *, s32) throw();
void func_00441F40(Matrix *) throw();
void func_0035AB88(Name *, const char *) throw();
/* matching device: the last vector is passed as floats and the result is unused here; the definition takes integers and returns a pointer. */
void func_00165494(Handle *, const Name *, s128, s128, Vec) throw();
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void func_0020AF68(Missile *) throw();
}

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
    s128 zw, xy;
    /* matching device: the lower pair waits for the upper pair. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x), "r"(zw));
    return m2c_ee_ppacw(zw, xy);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline Vec axisY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

extern "C" void func_0054A064(Missile *self)
{
    Ray ray = func_0028FFB0(self->previous, self->position, self->owner, 1.0f, 3, 0);
    if (ray.found) {
        self->position = setW(ray.position, 1.0f);
        self->flags |= 1;
    }
    if (self->isDone()) {
        s64 serial = nextSerial();
        func_002BD410(self->position);
        HitList hits = func_0028552C(self->position, 20.0f, self, 4);
        Matrix joint;
        for (s32 i = 0; i < hits.count; i++) {
            Target *target = hits.data[i].target;
            func_00441F40(&joint);
            if (target != (Target *)self) {
                target->findJoint(D_006FB5E0, &joint);
                s32 part = hits.data[i].part;
                f32 strength = 20.0f;
                Message message(normalized(sub(joint.position, (Vec)self->position)), (Vec)self->position, strength, 0, serial);
                target->onHit(self, part, &message);
            }
        }
        Handle effect;
        Name name;
        func_0035AB88(&name, D_006FB5F0);
        func_00165494(&effect, &name, self->position, pack(1.0f, 1.0f, 1.0f, 0.0f), axisY());
        func_0035AB88(&name, D_006FB608);
        func_0036252C(&name, self->position, 64, 64, 0, 0, 0, 1.0f);
        func_0020AF68(self);
    }
}
