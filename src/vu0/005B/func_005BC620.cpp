#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Name { s128 lo, hi; };
struct Rows { s128 x, y, z, w; };
struct Matrix { s128 x, y, z, w; };
struct Entry { s128 pos, dir, scale; Rows matrix; };

struct Link { const char *vt; Entry entry; };
struct Child {
    const char *vt;
    u8 pad4[0x2C];
    s128 pos, dir;
    u8 pad50[0x3C];
    Link *link;
};

/* Layout from the constructor func_005BBD04. Field roles are inferred. */
struct Self {
    u8 pad0[0xE0];
    Name condition;
    u8 pad100[0x10];
    Entry base;
    void *owner;
    Entry first, second, third;
    f32 timer;
    void *items[3];
    f32 start, ratio, end;
    bool active;
    f32 time, elapsed, delay;
    Child *child;
    Link *link;
    Entry initial, from, to;
    bool ready;
    s128 origin;
};

struct State { u8 pad[0x90]; bool enabled; };
struct Registry { State *(**vt)(Registry *, s128); };

extern "C" {
extern const s128 D_00715AD0;
Registry *func_00221644();
void func_0028572C(s32, s128, Matrix *, s128, Self *, s32);
Matrix *func_00359E74(Matrix *, s128);
void func_00379EF8(Entry *, s128, s32);
f32 func_0037A6E4(f32 *);
s32 func_0037AB94(const Name &);
void func_00441F40(Matrix *);
void func_005BCD4C(Self *);
}

static inline bool unnamed(Self *self)
{
    bool r = false;
    if (equal(self->condition.lo, 0))
        r = equal(self->condition.hi, 0);
    return r;
}

static inline State *state()
{
    Registry *registry = func_00221644();
    State *state = 0;
    if (registry)
        state = registry->vt[2](registry, D_00715AD0);
    return state;
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the low word of the rotated lanes as a float. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline Matrix rotation(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, q);
}

static inline bool nonzero(f32 v)
{
    return v != 0.0f;
}

extern "C" void func_005BC620(Self *self)
{
    /* matching device: reserve the first name slot before the key. */
    Name spare;
    Name key;
    s32 ready;
    if (unnamed(self)) {
        ready = 1;
    } else {
        key = self->condition;
        ready = func_0037AB94(key);
    }
    if ((u8)ready) {
        if (state()->enabled)
            self->time = 0.0f;
        if (!state()->enabled && func_0037A6E4(&self->time) > 1.0f)
            func_005BCD4C(self);
        if (!nonzero(func_0037A6E4(&self->start))) {
            s128 size = MakeVec4(10.0f, getY(self->base.scale), 10.0f, 0.0f);
            Matrix m = rotation(self->base.dir);
            func_0028572C(1, self->base.pos, &m, size, self, 0x66);
        }
        if (self->child) {
            self->link->entry = self->to;
            self->child->link = self->link;
            func_00379EF8(&self->initial, MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), 0);
            self->child->pos = self->origin;
            self->child->dir = self->to.pos;
        }
    }
}
