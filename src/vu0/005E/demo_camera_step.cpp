/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

/* The controlled camera and the view it starts from use the same offsets. */
struct Camera {
    u8 pad[0x30];
    s128 position, target, unused, up, side;
};
struct View {
    u8 pad[0x30];
    s128 position, target, unused, up, side;
};
struct Director;
struct DirectorMethods { void *slots[6]; void (*release)(Director *); };
struct Director { DirectorMethods *vt; };
struct Self;
struct SelfMethods { void *slots[2]; void *(*find)(Self *, s128); };
/* Layout shared with func_005E595C. */
struct Self {
    SelfMethods *vt;
    u8 pad[0x5C];
    u8 settings[0x60];
    s128 name[2];
    f32 blendIn, blendOut;
    u8 padE8[0x38];
    f32 timer;
    s32 state;
    u8 active;
    Camera *camera;
    s128 focus;
    Vec offset;
    u8 pad150[0x10];
    s128 place;
    u8 pad170[0x69];
    bool seen, started;
};

extern "C" {
extern const s128 D_00719340;
extern const char D_007193B8[], D_007193C0[], D_007193C8[];
void func_005E623C(Self *, s128 *, s128 *);
View *func_003216BC();
Director *func_0032161C();
s128 func_0044C3C8(s128, f32);
s128 func_0037A948();
f32 func_0037B6E4(f32);
void func_0020BD78(void *, s32, f32);
void func_0020BC3C(View *, s32, f32);
f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
s32 func_0037E060(void *, const char *);
void func_0037C384(Self *);
f32 func_0037B960(const char *, f32);
}

static inline s32 Zero(s128 n)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(n, 0));
    s32 result;
    /* matching device: reduce the packed equality mask to a boolean. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool Empty(const Self *self)
{
    return Zero(self->name[0]) && Zero(self->name[1]);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec normalize(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return r;
}

static inline f32 dot(Vec a, Vec b)
{
    f32 f;
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(d));
    return f;
}

static inline bool finish(Self *self)
{
    if (func_0037A6E4(&self->timer) > 0.1f || func_0037E060(self->vt->find(self, D_00719340), D_007193C0)) {
        self->state = 0;
        Director *director = func_0032161C();
        director->vt->release(director);
        View *view = func_003216BC();
        func_0020BC3C(view, 0, func_0037B6E4(self->blendOut));
        return true;
    }
    return false;
}

extern "C" void func_005E5D78(Self *self)
{
    switch (self->state) {
    case 0:
        if (func_0037A6E4(&self->timer) < 0.1f || func_0037E060(self->vt->find(self, D_00719340), D_007193B8)) {
            self->state = 1;
            self->seen = false;
        }
        break;
    case 1: {
        s128 from, to;
        func_005E623C(self, &from, &to);
        Vec direction = normalize(sub((Vec)to, (Vec)from));
        s128 target = setW(func_003216BC()->target, 1.0f);
        s128 position = setW(func_003216BC()->position, 1.0f);
        Vec toward = sub((Vec)target, (Vec)position);
        func_0037C384(self);
        f32 facing = dot(normalize(direction), normalize(toward));
        if (func_0037B960(D_007193C8, 0.0f) < facing) {
            self->seen = true;
            self->state = 2;
            self->started = false;
            return;
        }
        if (finish(self))
            return;
        break;
    }
    case 2: {
        s128 position, target;
        func_005E623C(self, &position, &target);
        if (!self->started) {
            View *current = func_003216BC();
            if (current) {
                self->camera->position = setW(current->position, 1.0f);
                self->camera->target = func_0044C3C8(current->target, 1.0f);
                self->camera->side = func_0044C3C8(current->side, 0.0f);
                self->camera->up = func_0044C3C8(current->up, 0.0f);
            }
            self->focus = func_0037A948();
            View *latest = func_003216BC();
            if (Empty(self))
                self->offset = sub((Vec)setW(latest->position, 1.0f), (Vec)self->focus);
            else
                self->offset = sub((Vec)self->place, (Vec)self->focus);
            func_0020BD78(self->settings, 0, func_0037B6E4(self->blendIn));
            self->started = true;
        }
        self->camera->position = position;
        self->camera->target = target;
        if (finish(self))
            return;
        break;
    }
    }
    func_0037A738(&self->timer, 1.0f);
}
