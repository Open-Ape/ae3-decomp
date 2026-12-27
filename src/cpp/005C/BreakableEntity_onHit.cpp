#include "game/entity/BreakableEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

struct Name {
    s128 lo, hi;
    bool operator==(const Name &rhs) const { return sameName(lo, rhs.lo) && sameName(hi, rhs.hi); }
};

/* matching device: a hit as it is copied, without vector fields. */
struct HitWords {
    u128 direction, position;
    f32 power;
    u128 kind, serial;
};

extern "C" {
extern Name D_00716070, D_00716090, D_007160B0, D_007160D0;
extern const char D_007160F0[], D_007160F8[], D_00716100[], D_00716108[];
extern const char D_00716130[], D_00716140[], D_00716158[];
s32 boss_HitHistory_isNew(BreakableEntityHits *, Hit *);
void luaParam_setNamespaceFromEntity(BreakableEntity *);
Name luaParam_getName(const char *, const char *);
s32 MGSBombEntity_isBomb(Entity *);
Name *VehicleEntity_tank_getMissileName();
s32 DamageReceiver_getReaction(void *, Hit *);
void *scrollConsoles_find(const char *);
void *SHandle_h2p(void *);
void ScrollConsole_print(void *, const char *, ...);
void TrapBlut_start(void *);
void TrapBlut_update(void *);
Entity *getPlayer();
void MessagePipe_send(void *, const Name &);
void *_Znwj(u32);
void DamageRecord_construct(void *, Entity *, s32, Hit *, f32);
void deque_pushFront_DamageRecord(void *, void **);
s32 colorFlash_getDamageKeys();
void boss_ColorFlash_start(void *, s32, f32, f32);
s32 luaParam_getFlag(const char *);
}

static inline bool matches(Entity *source, Name *pattern)
{
    return sameName(source->name.lo, pattern->lo) && sameName(source->name.hi, pattern->hi);
}

static inline void *logger()
{
    return SHandle_h2p(scrollConsoles_find(D_00716100));
}

extern "C" s32 BreakableEntity_onHit(BreakableEntity *self, Entity *source, s32 type, Hit *hit)
{
    BreakableEntityHits *ring = &self->hits;
    if (!boss_HitHistory_isNew(ring, hit))
        return 0;
    s32 index = self->hits.next;
    s32 slot = ring->next;
    self->hits.next = index == 7 ? 0 : index + 1;
    (HitWords &)ring->entries[slot] = (const HitWords &)*hit;

    luaParam_setNamespaceFromEntity(self);
    Name key = luaParam_getName(D_007160F0, D_007160F8);
    Name first;
    first = D_00716070;
    Name temp;
    if (key == first) {
        if (!MGSBombEntity_isBomb(source))
            return 0;
    } else {
        temp = D_00716090;
        if (key == temp && source != getPlayer())
            return 0;
    }

    s32 accept = true;
    if (self->settings.vehicleOnly && !matches(source, VehicleEntity_tank_getMissileName())) {
        temp = D_007160B0;
        accept = sameName(source->name.lo, temp.lo) && sameName(source->name.hi, temp.hi);
    }
    DamageReceiver_getReaction(self->reactions, hit);
    f32 amount = hit->power;
    ScrollConsole_print(logger(), D_00716108, &self->name, self->settings.points, amount);
    if (accept) {
        if (self->event) {
            TrapBlut_start(self->event);
            TrapBlut_update(self->event);
        }
        self->time = 0;
        self->damaged = true;
        if (source != getPlayer())
            self->hitByOther = true;
        ScrollConsole_print(logger(), D_00716130, &self->name);
        temp = D_007160D0;
        MessagePipe_send(self->messages, temp);
        void *created = _Znwj(4);
        DamageRecord_construct(created, source, type, hit, amount);
        void *item = created;
        deque_pushFront_DamageRecord(&self->damages, &item);
        if (self->settings.shake >= 0.0f)
            boss_ColorFlash_start(&self->shake, colorFlash_getDamageKeys(), 0.1f, 1.25f);
        luaParam_setNamespaceFromEntity(self);
        return !luaParam_getFlag(D_00716140);
    } else {
        self->time = 0;
        ScrollConsole_print(logger(), D_00716158, &self->name);
        return 0;
    }
}
