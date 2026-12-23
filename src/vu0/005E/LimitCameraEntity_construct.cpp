/* matching device: -mvu0-use-vf1-vf31 for the initial position. */
#include "game/entity/LimitCameraEntity.h"
#include "m2c_ee_packed.h"

typedef simd::Octaword Name;
typedef LimitCameraEntityTransform Entry;

typedef float Vec __attribute__((vector_size(16)));
/* matching device: load the unit position from the VU constant register. */
register Vec basis asm("vf0");

struct Record {
    u8 pad[0x20];
    u128 first, second, third;
};
extern "C" {
extern const char D_00719330[], LimitCameraEntity_vtable[];
extern void *D_00649D60;
/* The lookup passes the key in a1 and returns a record pointer in v0. */
Record *func_0027240C(void *, const Name *);
void func_0037D5C0(void *);
void Entity_construct_base(LimitCameraEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_00379B9C(Entry *, const Name &, s32);
}

static inline s32 Zero(u128 n)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(n, 0));
    s32 result;
    /* matching device: reduce the packed equality mask to a boolean. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool Empty(LimitCameraEntity *self)
{
    return Zero(self->settings.place.lo) && Zero(self->settings.place.hi);
}

extern "C" void LimitCameraEntity_construct(LimitCameraEntity *self, const LimitCameraEntitySettings *settings)
{
    Entry result;
    Name name;
    f32 time;
    Entity_construct_base(self, D_00719330, sizeof(LimitCameraEntity), settings, 5);
    *(const char **)self = LimitCameraEntity_vtable;
    self->settings = *settings;
    Timer_set(&self->touchTime, 0.0f);
    self->step = 0;
    self->started = 0;
    self->camera = 0;
    self->origin = basis;
    func_00379864(&self->place);
    func_0037D5C0(self->messages);
    self->hasArea = false;
    self->alike = false;
    self->placed = false;
    self->sensor = true;
    Record *r = func_0027240C(D_00649D60, &self->settings.area);
    if (r) {
        u128 first = r->first;
        u128 second = r->second;
        /* matching device: publish the first vector before setting the validity byte. */
        *(volatile u128 *)&self->areaPosition = first;
        *(volatile bool *)&self->hasArea = true;
        /* matching device: read the third vector after setting the validity byte. */
        __asm__("" : "+r"(r) : "m"(self->hasArea));
        u128 third = r->third;
        (u128 &)self->areaRotation = second;
        (u128 &)self->areaScale = third;
    } else {
        self->hasArea = false;
    }
    Timer_set(&time, 100.0f);
    /* matching device: schedule the timer write independently of the packed comparison. */
    __asm__("swc1 %1,%0" : "=m"(self->touchTime) : "f"(time));
    if (!Empty(self)) {
        name = self->settings.place;
        func_00379B9C(&result, name, 1);
        self->place = result;
    }
}
