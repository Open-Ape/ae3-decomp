/* matching device: -mvu0-use-vf1-vf31 enables the vector transforms. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline s32 Eq128(s128 a, s128 b)
{
    u64 different = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline s32 IsZero(s128 a, s128 b = 0)
{
    s128 equal = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce all four comparison masks to a scalar flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* Names are compared as two consecutive 16-byte values. */
typedef int Words __attribute__((vector_size(16)));
struct None {
    Words q[2];
    None() { q[0] = (Words)(s128)0; q[1] = (Words)(s128)0; }
};

struct Name {
    s128 lo, hi;
    bool operator==(const Name &o) const { return Eq128(lo, o.lo) && Eq128(hi, o.hi); }
    bool operator!=(const Name &o) const { return !(*this == o); }
};

struct Matrix {
    f32 m[4][4];
    const Vec &row(s32 i) const { return *(const Vec *)m[i]; }
} __attribute__((aligned(16)));

struct Rows { s128 row[4]; };
struct Value { u8 pad[4]; bool set; };
struct Node {
    virtual void slot0();
    virtual void slot1();
    virtual Value *get(s128);
    virtual s32 fetch(s128, Matrix *);
};
struct Model { u8 pad[0x30]; bool active; };
struct Switch { s32 words[4]; };

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0026B5B4 and
   006058FC (result or argument type), 00359E74 and 0035A17C (128-bit integer instead of vector or string). */
extern "C" {
extern const char D_0071B5A0[], D_0071B5B0[], D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B590[],
    D_0071B608[], D_0071B618[], D_0071B100[], D_0071B198[];
extern s128 D_0071B200;
void func_00381ACC(Switch *);
s32 func_00381A78(Switch *);
s32 func_00381A94(Switch *);
s32 func_00381AB0(Switch *);
Name func_0035AB88(const char *);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_0028572C(s32, s128, const Matrix &, s128, void *, s32);
void func_003785C8(void *);
void func_0026B5B4(Matrix *, Model *, s32);
Matrix *func_0037A1CC(void *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00267F8C(Model *, Matrix *);
Node *func_0020B150(const Name *);
s128 func_0035A17C(const Name *);
void *func_00268A50(Model *);
void func_002460A0(void *, void *);
void *func_002689F8(Model *);
void func_00285C44(void *, void *, s32, s32);
s32 func_0037A7AC();
void func_00285C7C(void *, s32);
void func_00384EF8(void *, Matrix *, void *);
void func_00383024(void *);
}

/* Layout inferred from the calls that take each field. */
struct Object {
    u8 pad0[0x30];
    Vec position;
    u8 pad40[0xA0];
    Name state;
    u8 pad100[0x1D0];
    Name visibility;
    u8 pad2F0[0x130];
    Name name;
    u8 pad440[0xE0];
    Name parent;
    Name joint;
    u8 pad560[0x40];
    bool effect;
    u8 pad5A1[0x53];
    u8 enabled;
    u8 pad5F5[0xF];
    u8 f604, f605;
    u8 pad606[6];
    bool f60C;
    s128 effectPosition, effectRotation;
    Vec effectScale;
    void *handles[3];
    Model *model;
    u8 pad650[0x110];
    Matrix world;
    u8 transform[0x80];
    Matrix local;
    u8 pad860[0x20];
    bool locked;
    s32 count;
    u8 pad888[0x34];
    void *shadow;
    u8 pad8C0[4];
    void *child;
    Switch power;

    bool named(const Name &o) const { return Eq128(name.lo, o.lo) && Eq128(name.hi, o.hi); }
    bool inState(const Name &o) const { return Eq128(state.lo, o.lo) && Eq128(state.hi, o.hi); }
    bool seenBy(const Name &o) const { return Eq128(visibility.lo, o.lo) && Eq128(visibility.hi, o.hi); }
    bool seenBy(const None &o) const { return IsZero(visibility.lo, (s128)o.q[0]) && IsZero(visibility.hi, (s128)o.q[1]); }
    bool named(const None &o) const { return IsZero(name.lo, (s128)o.q[0]) && IsZero(name.hi, (s128)o.q[1]); }
    bool unseenBy(const None &o) const { return !seenBy(o); }
    bool isRoot() const { return IsZero(parent.lo) && IsZero(parent.hi); }
    bool powered(s32 on) { return on && func_00381AB0(&power); }
    s32 unlocked(Value *value)
    {
        s32 on = 0;
        if (value->set)
            on = func_00381AB0(&power) != 0;
        return on;
    }
    void show(s32 on)
    {
        if (!locked && model)
            model->active = powered(on);
    }
};

extern "C" s32 func_006058FC(Object *);

static inline Vec transform(Vec x, Vec y, Vec z, Vec w, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, x, p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, y, p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, z, p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, w, p, 8, v);
}

static inline Matrix rotation(s128 q)
{
    Matrix tmp;
    func_00441F40(&tmp);
    return *func_00359E74(&tmp, q);
}

static inline void multiply(Matrix *out, const Matrix &a, const Matrix &b)
{
    func_00441F40(out);
    func_00441F70(out, &a, &b);
}

extern "C" void func_0060190C(Object *self)
{
    self->f60C = false;
    ++self->count;
    if (self->f605)
        self->enabled = 1;
    else
        self->enabled = self->f604;
    func_00381ACC(&self->power);
    s32 ready = func_006058FC(self);
    if (func_00381A78(&self->power) && ready) {
        Name *name = &self->name;
        /* The name constructors are conditional even though the final result is discarded. */
#ifdef VERSION_SCPS_15096
        (void)(self->named(None()) ||
               self->named(func_0035AB88(D_0071B5A0)) ||
               self->named(func_0035AB88(D_0071B5C8)) ||
               self->named(func_0035AB88(D_0071B5D8)) ||
               self->named(func_0035AB88(D_0071B5E8)) ||
               self->named(func_0035AB88(D_0071B5F8)) ||
               self->named(func_0035AB88(D_0071B590)) ||
               self->named(func_0035AB88(D_0071B608)) ||
               self->named(func_0035AB88(D_0071B618)));
#else
        (void)(self->named(None()) ||
               self->named(func_0035AB88(D_0071B5A0)) ||
               self->named(func_0035AB88(D_0071B5B0)) ||
               self->named(func_0035AB88(D_0071B5C8)) ||
               self->named(func_0035AB88(D_0071B5D8)) ||
               self->named(func_0035AB88(D_0071B5E8)) ||
               self->named(func_0035AB88(D_0071B5F8)) ||
               self->named(func_0035AB88(D_0071B590)) ||
               self->named(func_0035AB88(D_0071B608)) ||
               self->named(func_0035AB88(D_0071B618)));
#endif
        if (*name != func_0035AB88(D_0071B5C8)) {
            if (self->effect) {
                if (!self->inState(func_0035AB88(D_0071B100)))
                    func_0028572C(1, self->effectPosition, rotation(self->effectRotation), (s128)self->effectScale, self, 0);
            }
        }
    }
    func_003785C8(self->handles[0]);
    func_003785C8(self->handles[1]);
    func_003785C8(self->handles[2]);
    if (self->inState(func_0035AB88(D_0071B198))) {
        Matrix m;
        func_0026B5B4(&m, self->model, 0);
        self->position = transform(m.row(0), m.row(1), m.row(2), m.row(3), unit);
    } else {
        self->position = transform(self->world.row(0), self->world.row(1), self->world.row(2), self->world.row(3), unit);
    }
    if (self->model) {
        Name *parent = &self->parent;
        if (self->isRoot()) {
            Matrix m;
            multiply(&m, self->world, *func_0037A1CC(self->transform));
            /* matching device: the volatile read keeps the first row load ahead of the other three. */
            s128 x = *(volatile s128 *)&m;
            s128 y = ((Rows &)m).row[1];
            s128 z = ((Rows &)m).row[2];
            s128 w = ((Rows &)m).row[3];
            ((Rows &)self->local).row[0] = x;
            ((Rows &)self->local).row[1] = y;
            ((Rows &)self->local).row[2] = z;
            ((Rows &)self->local).row[3] = w;
            func_00267F8C(self->model, &m);
        } else {
            Node *node = func_0020B150(parent);
            if (node) {
                Matrix m;
                func_00441F40(&m);
                if ((u8)node->fetch(func_0035A17C(&self->joint), &m)) {
                    func_00267F8C(self->model, &m);
                    self->world = m;
                }
            }
        }
        self->show(func_00381AB0(&self->power));
        Name *visibility = &self->visibility;
        if (self->unseenBy(None()))
            self->show(self->unlocked(func_0020B150(visibility)->get(D_0071B200)));
        if (ready && func_00381A94(&self->power))
            func_002460A0(func_00268A50(self->model), self);
        if (func_00381A78(&self->power) && ready) {
            func_00285C44(func_002689F8(self->model), self, -1, 0);
            if (func_0037A7AC())
                func_00285C7C(func_002689F8(self->model), -1);
        }
    }
    if (self->shadow && func_00381AB0(&self->power))
        func_00384EF8(self->shadow, &self->world, self);
    if (self->child)
        func_00383024(self->child);
}
