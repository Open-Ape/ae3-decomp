#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the unit vector argument. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout shared with the constructor at MonkeyBodyState_construct; the track is its own object. */
struct Name { u128 lo, hi; };
struct Matrix { u128 x, y, z, w; };
struct Handle { u16 low, high; };
struct Object {
    u8 pad0[0xD6];
    Handle slot;
    u8 padDA[6];
#ifndef VERSION_SCPS_15096
    void *owner; /* the Japanese version has no owner */
    Handle third;
    u8 padE8[8];
#endif
    u8 track[0x10];
    s128 point;
    s32 active;
    u8 pad114[0x1C];
    bool playing;
    f32 phase;
};

extern f32 game_pictureTime;
extern "C" {
extern const Name D_00706500;
void *EffectHandle_placement(Handle *);
void EffectPlacement_setMatrix(void *, const Matrix *);
void MonkeySwimRipple_update(void **, void *, s32);
void Puppet_setFog(void *, s128, f32);
void boss_ColorFlash_update(void *);
void Puppet_clearFog(void *);
f32 fastSin(f32);
void Puppet_setTint(void *, Words, f32);
s128 multiplyMatrixVector(Matrix *, Vec);
void effects_playAt(void *, Name *, s128);
void Puppet_clearTint(void *);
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

/* The matrix of the lamp on the model; the later versions also scale it about the center of the model. */
#ifdef VERSION_SCPS_15096
extern "C" const Name D_JP_006E3680;
extern "C" Matrix Puppet_markMatrixByName(void *, const Name &);
static inline Matrix lampMatrix(void *model)
{
    Name lamp;
    lamp = D_JP_006E3680;
    return Puppet_markMatrixByName(model, lamp);
}
#else
extern "C" Matrix monkeyModel_getLampMatrix(void *);
static inline Matrix lampMatrix(void *model) { return monkeyModel_getLampMatrix(model); }
#endif

#ifdef VERSION_SCPS_15096
extern "C" void MonkeyBodyState_update(Object *self, void *model, bool visible)
#else
extern "C" void MonkeyBodyState_update(Object *self, void *model, s32 mode, bool visible)
#endif
{
    u8 *track = self->track;
    f32 step = game_pictureTime;
    Matrix m = lampMatrix(model);
    EffectPlacement_setMatrix(EffectHandle_placement(&self->slot), &m);
#ifndef VERSION_SCPS_15096
    MonkeySwimRipple_update(&self->owner, model, mode);
#endif
    if (self->active) {
        Puppet_setFog(model, point(self->point), getW(self->point));
        self->playing = true;
        boss_ColorFlash_update(track);
    } else if (self->playing) {
#ifdef VERSION_SCPS_15096
        /* matching device: a label whose address is taken keeps the scheduler from moving code between blocks. */
        asm("" : : "i"(&&stop));
    stop:
#endif
        Puppet_clearFog(model);
        self->playing = false;
    }
    if (visible) {
        Words color = makeVector(1.0f, 0.0f, 0.0f, 1.0f);
        self->phase += step;
        Puppet_setTint(model, color, fastSin(self->phase * 8.0f) * 0.3f + 0.5f);
        f32 phase = self->phase;
        if (phase - truncate(phase / 0.6f) * 0.6f < step) {
            /* The order of the locals sets their places on the stack. */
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
            s128 position = multiplyMatrixVector(&m, unit);
            effects_playAt(handle, &copy, position);
        }
    } else if (self->phase > 0.0f) {
        Puppet_clearTint(model);
        self->phase = 0.0f;
    }
}
