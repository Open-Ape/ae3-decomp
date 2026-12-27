/* matching device: -mvu0-use-vf1-vf31 for the vector subtraction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the sector list, angle bounds and distance test. */
struct Name { u128 a, b; };
struct Actor;
struct Sector {
    Actor *owner;
    f32 start, end;
};
struct Marker {
    u8 pad[0x30];
    s128 color, position;
};
struct Actor {
    u8 pad[0x30];
    Vec position;
    u8 gap40[0x40];
    Name name;
    u8 gapA0[0x20];
    f32 radius;
    u8 gapC4[0x19C];
    f32 fadeOut, fadeIn;
    u8 gap268[0x80];
    Marker *marker;
    u8 gap2EC[0x14];
    s128 color;
    u8 gap310[0x14];
    Sector **first, **last;
};

extern "C" {
u128 getPlayerPosition();
f32 simd_getZ(Vec);
f32 simd_getX(Vec);
f32 stationCamera_angleOfXY(f32, f32);
s128 StationCameraEntitySector_getTarget(Sector *);
}

static inline Vec setY(Vec input, f32 y)
{
    s128 v = (s128)input;
    s128 hi = m2c_ee_pcpyud(v, v);
    s128 lo;
    /* matching device: insert Y into the low pair while preserving X. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "0"(v));
    return (Vec)m2c_ee_pcpyld(hi, lo);
}

static inline Vec delta(Actor *a)
{
    Vec target = setY((Vec)getPlayerPosition(), 8.0f);
    return __builtin_mips5900_vsub(15, target, a->position, target);
}

static inline bool contains(Sector *s, Actor *a)
{
    Vec d = delta(a);
    f32 z = simd_getZ(d);
    f32 angle = stationCamera_angleOfXY(simd_getX(d), z) * 57.29577637f;
    return s->start < angle && angle < s->end;
}

struct StationCamera_VWaitingForEscape {
    u8 pad[0x14];
    Actor *actor;
    u8 gap18[0x28];
    f32 timer;
    s32 index;
    bool flag;
};
struct EntityState {
    void *table;
    u8 pad[0x3C];
    f32 timer;
    u8 gap44[0xC];
};

extern "C" {
extern char D_0071C990[], D_0071C9C8[], D_0071CA50[], StationCamera_VWaitingForTouchState_vtable[];
f32 Vector_dot(Vec, Vec);
s32 playerCamera_find();
struct Item;
Item *cameras_change(Item *, s32, f32);
void cameras_changeByName(const Name *, s32, f32);
Name Octaword_fromText(const char *);
void EntityState_construct_base(EntityState *, Name);
void EntityState_changeTo(void *, void *);
void Timer_set(f32 *, f32);
void Timer_advance(f32 *, f32);
f32 Timer_get(f32 *);
void luaParam_setNamespaceFromEntity(s32);
f32 luaParam_getNumber(const char *, f32);
}

static inline bool inRange(Actor *a)
{
    Vec d = delta(a);
    return __builtin_sqrtf(Vector_dot(d, d)) < a->radius;
}

/* Picks the view for the sector in which the player stands and gives the view back to the normal camera when he has
 * left the radius. */
extern "C" void StationCamera_VWaitingForEscape_onUpdate(StationCamera_VWaitingForEscape *self)
{
    Timer_advance(&self->timer, 1.0f);
    s32 index = 0;
    Sector **it = self->actor->first;
    Actor *owner;
    Sector *s;
    /* matching device: enter the loop at the end test to keep the sector body out of line. */
    goto scan;
    do {
        s = *it;
        if (contains(s, owner)) {
            self->actor->marker->position = StationCameraEntitySector_getTarget(s);
            /* matching device: finish writing the marker before reloading its owner. */
            __asm__ volatile("" ::: "memory");
            self->actor->marker->color = self->actor->color;
            break;
        }
        ++index;
        ++it;
scan:
        owner = self->actor;
    } while (it != owner->last);

    Actor *a = self->actor;
    if (it == a->last)
        index = -1;
    if (index != self->index) {
        if (index == -1) {
            cameras_changeByName(&a->name, 0, a->fadeOut);
        } else if (self->flag) {
            luaParam_setNamespaceFromEntity((s32)a);
            const Name &key = Octaword_fromText(D_0071C9C8);
            cameras_changeByName(&key, 0, luaParam_getNumber(D_0071CA50, 0.0f));
        } else {
            const Name &key = Octaword_fromText(D_0071C9C8);
            cameras_changeByName(&key, 0, a->fadeIn);
        }
    }
    self->index = index;
    if (Timer_get(&self->timer) > 0.1f && !inRange(self->actor)) {
        Actor *actor = self->actor;
        /* matching device: the caller also clears the second integer argument. */
        cameras_change((Item *)playerCamera_find(), 0, actor->fadeOut);
        EntityState *e = (EntityState *)operator new(sizeof(EntityState));
        EntityState_construct_base(e, Octaword_fromText(D_0071C990));
        e->table = StationCamera_VWaitingForTouchState_vtable;
        Timer_set(&e->timer, 0.0f);
        EntityState_changeTo(self, e);
    }
}
