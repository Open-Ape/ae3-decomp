/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction scheduling and register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
struct Matrix { s128 q[3]; };
struct Settings {
    u8 pad[0x390];
    struct { u8 pad[6], enabled, tail; } component[4];
    s128 a;
    v4sf b;
    s128 c;
    v4sf d;
    u8 count, mode, type;
};

extern int D_006A60B8;
extern "C" {
void func_001664B8(void *, void *);
void *func_001657F8(u32);
v4si func_0044BD3C(float, float, float, float);
void func_0049E710(void *, s128, s128, void *);
}

/* The Japanese version has no generator of its own for the effects: it draws from the shared one. */
#ifdef VERSION_SCPS_15096
extern "C" v4sf func_00359DE4();
static inline v4sf randomVector() { return func_00359DE4(); }
#else
extern "C" v4sf func_00168DF0();
static inline v4sf randomVector() { return func_00168DF0(); }
#endif

struct B_0016B640 {
    void *table;
    u8 pad[0x13C];
    Matrix transform;
    int frame;
    u8 count, a, mode, b, c, type;
    void *buffer;
};

extern "C" void func_0016B640(B_0016B640 *self, void *owner)
{
    func_001664B8(self, owner);
    self->table = &D_006A60B8;
    self->a = 0;
    self->b = 1;
    self->c = 0;
    self->frame = 0;
    Settings *d = *(Settings **)owner;
    self->count = d->count;
    self->mode = d->mode;
    /* matching device: retain the byte load before allocating the buffer. */
    self->type = *(volatile u8 *)&d->type;
    int n = self->count + 1;

    void *mem = func_001657F8(n * 32);
    s128 lo = d->a;
    void *settings = d->component;
    v4sf delta = __builtin_mips5900_vsub(15, d->b, (v4sf)lo, d->b);
    self->buffer = mem;
    delta = __builtin_mips5900_vmul(15, delta, randomVector(), delta);
    s128 hi = d->c;
    v4sf other = __builtin_mips5900_vsub(15, d->d, (v4sf)hi, d->d);
    lo = (s128)__builtin_mips5900_vadd(15, (v4sf)lo, delta, delta);
    other = __builtin_mips5900_vmul(15, other, randomVector(), other);
    hi = (s128)__builtin_mips5900_vadd(15, (v4sf)hi, other, other);
    int x = d->component[0].enabled != 0;
    int y = d->component[1].enabled != 0;
    int z = d->component[2].enabled != 0;
    int w = d->component[3].enabled != 0;
    /* matching device: pack the unit vector */
    v4si pair;
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(1.0f));
    v4sf one = (v4sf)__builtin_mips5900_ppacw(pair, pair);
    /* matching device: keep the component mask in vf1 for the subtraction. */
    register v4sf t asm("vf1") = (v4sf)func_0044BD3C(x, y, z, w);
    t = __builtin_mips5900_vsub(15, one, t, t);
    v4sf low = (v4sf)lo;
    v4sf prod = __builtin_mips5900_vmul(15, low, t, t);
    v4sf value = __builtin_mips5900_vsub(15, (v4sf)hi, prod, prod);
    Matrix result;
    func_0049E710(&result, lo, (s128)value, settings);
    self->transform = result;
}
