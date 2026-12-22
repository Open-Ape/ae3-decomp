#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the unit vector argument. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout shared with the constructor at func_005637E4; the track is its own object. The Japanese version has no owner. */
struct Name { u128 lo, hi; };
struct Matrix { u128 x, y, z, w; };
struct Handle { u16 low, high; };
struct Object {
    u8 pad0[0xD6];
    Handle slot;
    u8 padDA[6];
#ifndef VERSION_SCPS_15096
    void *owner;
    u8 padE4[0xC];
#endif
    u8 track[0x10];
    s128 point;
    s32 active;
    u8 pad114[0x1C];
    bool playing;
    f32 phase;
};

extern f32 D_00635488;
extern "C" {
extern const Name D_00706500;
#ifdef VERSION_SCPS_15096
extern const Name D_JP_006E3680;
void func_00277E6C(Matrix *, void *, const Name *);
#else
Matrix func_0030F634(void *);
#endif
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
#ifndef VERSION_SCPS_15096
void func_00563CA0(void **, void *, s32);
#endif
void func_00276274(void *, s128, f32);
void func_002464D0(void *);
void func_002762A0(void *);
f32 func_0036DA14(f32);
void func_00276240(void *, Words, f32);
s128 func_00468E24(Matrix *, Vec);
void func_00165578(void *, Name *, s128);
void func_00276258(void *);
#ifdef VERSION_SCPS_15096
void func_00563A54(Object *self, void *model, bool visible);
#else
void func_00563A54(Object *self, void *model, s32 mode, bool visible);
#endif
}

static inline f32 getW(s128 v)
{
    s128 lane = m2c_ee_prot3w(m2c_ee_pcpyud(v, 0));
    f32 w;
    /* matching device: extract the rotated low word without conversion. */
    asm("sll %0,%1,0" : "=r"(w) : "r"(lane));
    return w;
}

static inline s128 point(s128 v)
{
    /* matching device: set W while preserving the position lanes. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

/* matching device: truncate entirely in floating point registers. */
static inline f32 truncate(f32 x)
{
    f32 r;
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: pack the low words of two lanes. */
static inline Words makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

#ifdef VERSION_SCPS_15096
void func_00563A54(Object *self, void *model, bool visible)
#else
void func_00563A54(Object *self, void *model, s32 mode, bool visible)
#endif
{
    u8 *track = self->track;
    f32 step = D_00635488;
#ifdef VERSION_SCPS_15096
    Matrix m;
    {
        Name lamp;
        lamp = D_JP_006E3680;
        func_00277E6C(&m, model, &lamp);
    }
#else
    Matrix m = func_0030F634(model);
#endif
    func_0015DF6C(func_001652A8(&self->slot), &m);
#ifndef VERSION_SCPS_15096
    func_00563CA0(&self->owner, model, mode);
#endif
    if (self->active) {
        func_00276274(model, point(self->point), getW(self->point));
        self->playing = true;
        func_002464D0(track);
    } else if (self->playing) {
#ifdef VERSION_SCPS_15096
        /* matching device: a label whose address is taken keeps the scheduler from moving code between blocks. */
        asm("" : : "i"(&&stop));
    stop:
#endif
        func_002762A0(model);
        self->playing = false;
    }
    if (visible) {
        Words color = makeVector(1.0f, 0.0f, 0.0f, 1.0f);
        self->phase += step;
        func_00276240(model, color, func_0036DA14(self->phase * 8.0f) * 0.3f + 0.5f);
        f32 phase = self->phase;
        if (phase - truncate(phase / 0.6f) * 0.6f < step) {
#ifdef VERSION_SCPS_15096
            Name key = D_00706500;
            s32 handle[4];
            Name copy = key;
#else
            s32 handle[4];
            Name copy, key;
            key = D_00706500;
            copy = key;
#endif
            s128 position = func_00468E24(&m, unit);
            func_00165578(handle, &copy, position);
        }
    } else if (self->phase > 0.0f) {
        func_00276258(model);
        self->phase = 0.0f;
    }
}
