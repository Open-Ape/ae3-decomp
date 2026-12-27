/* matching device: -mvu0-use-vf1-vf31 for the initial position. */
#include "game/entity/LimitCameraEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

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
extern void *stagePlaceholders;
/* The lookup passes the key in a1 and returns a record pointer in v0. */
Record *PlaceholderTable_find(void *, const Name *);
void MessagePipe_construct(void *);
void Entity_construct_base(LimitCameraEntity *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
}

static inline bool Empty(LimitCameraEntity *self)
{
    return sameNameAsm2(self->settings.place.lo, 0) && sameNameAsm2(self->settings.place.hi, 0);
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
    EntityTransform_construct(&self->place);
    MessagePipe_construct(self->messages);
    self->hasArea = false;
    self->alike = false;
    self->placed = false;
    self->sensor = true;
    Record *r = PlaceholderTable_find(stagePlaceholders, &self->settings.area);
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
        EntityTransform_constructFromName(&result, name, 1);
        self->place = result;
    }
}
