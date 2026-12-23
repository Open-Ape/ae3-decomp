/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "game/entity/LimitCameraEntity.h"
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

extern "C" {
extern const s128 D_00719340;
extern const char D_007193B8[], D_007193C0[], D_007193C8[];
void func_005E623C(LimitCameraEntity *, s128 *, s128 *);
View *func_003216BC();
Director *func_0032161C();
s128 func_0044C3C8(s128, f32);
s128 func_0037A948();
f32 func_0037B6E4(f32);
void func_0020BD78(void *, s32, f32);
void func_0020BC3C(View *, s32, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
s32 MessagePipe_takeText(void *, const char *);
void func_0037C384(LimitCameraEntity *);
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

static inline bool Empty(const LimitCameraEntity *self)
{
    return Zero(self->settings.place.lo) && Zero(self->settings.place.hi);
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

static inline bool finish(LimitCameraEntity *self)
{
    if (Timer_get(&self->touchTime) > 0.1f || MessagePipe_takeText(self->query((u128)D_00719340), D_007193C0)) {
        self->step = 0;
        Director *director = func_0032161C();
        director->vt->release(director);
        View *view = func_003216BC();
        func_0020BC3C(view, 0, func_0037B6E4(self->settings.blendOut));
        return true;
    }
    return false;
}

extern "C" void LimitCameraEntity_update(LimitCameraEntity *self)
{
    switch (self->step) {
    case 0:
        if (Timer_get(&self->touchTime) < 0.1f || MessagePipe_takeText(self->query((u128)D_00719340), D_007193B8)) {
            self->step = 1;
            self->alike = false;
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
            self->alike = true;
            self->step = 2;
            self->placed = false;
            return;
        }
        if (finish(self))
            return;
        break;
    }
    case 2: {
        s128 position, target;
        func_005E623C(self, &position, &target);
        if (!self->placed) {
            View *current = func_003216BC();
            if (current) {
                ((Camera *)self->camera)->position = setW(current->position, 1.0f);
                ((Camera *)self->camera)->target = func_0044C3C8(current->target, 1.0f);
                ((Camera *)self->camera)->side = func_0044C3C8(current->side, 0.0f);
                ((Camera *)self->camera)->up = func_0044C3C8(current->up, 0.0f);
            }
            (s128 &)self->origin = func_0037A948();
            View *latest = func_003216BC();
            if (Empty(self))
                self->offset = sub((Vec)setW(latest->position, 1.0f), self->origin);
            else
                self->offset = sub(self->place.position, self->origin);
            func_0020BD78(&self->settings, 0, func_0037B6E4(self->settings.blendIn));
            self->placed = true;
        }
        ((Camera *)self->camera)->position = position;
        ((Camera *)self->camera)->target = target;
        if (finish(self))
            return;
        break;
    }
    }
    Timer_advance(&self->touchTime, 1.0f);
}
