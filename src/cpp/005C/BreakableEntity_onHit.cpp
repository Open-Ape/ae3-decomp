#include "game/entity/BreakableEntity.h"
#include "m2c_ee_packed.h"

/* matching device: reduce four equal lanes to a single flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 halves = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &rhs) const { return equal(lo, rhs.lo) && equal(hi, rhs.hi); }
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
s32 func_0044BE58(BreakableEntityHits *, Hit *);
void func_0037C384(BreakableEntity *);
Name func_0037BDC8(const char *, const char *);
s32 func_002BFE18(Entity *);
Name *func_003A5AB8();
s32 func_00208CE8(void *, Hit *);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);
void func_0038417C(void *);
void func_00383BEC(void *);
Entity *getPlayer();
void MessagePipe_send(void *, const Name &);
void *_Znwj(u32);
void func_00373C18(void *, Entity *, s32, Hit *, f32);
void func_005C1AFC(void *, void **);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);
s32 func_0037BBAC(const char *);
}

static inline bool matches(Entity *source, Name *pattern)
{
    return equal(source->name.lo, pattern->lo) && equal(source->name.hi, pattern->hi);
}

static inline void *logger()
{
    return func_003704E8(func_001E11E8(D_00716100));
}

extern "C" s32 BreakableEntity_onHit(BreakableEntity *self, Entity *source, s32 type, Hit *hit)
{
    BreakableEntityHits *ring = &self->hits;
    if (!func_0044BE58(ring, hit))
        return 0;
    s32 index = self->hits.next;
    s32 slot = ring->next;
    self->hits.next = index == 7 ? 0 : index + 1;
    (HitWords &)ring->entries[slot] = (const HitWords &)*hit;

    func_0037C384(self);
    Name key = func_0037BDC8(D_007160F0, D_007160F8);
    Name first;
    first = D_00716070;
    Name temp;
    if (key == first) {
        if (!func_002BFE18(source))
            return 0;
    } else {
        temp = D_00716090;
        if (key == temp && source != getPlayer())
            return 0;
    }

    s32 accept = true;
    if (self->settings.vehicleOnly && !matches(source, func_003A5AB8())) {
        temp = D_007160B0;
        accept = equal(source->name.lo, temp.lo) && equal(source->name.hi, temp.hi);
    }
    func_00208CE8(self->reactions, hit);
    f32 amount = hit->power;
    func_001E0D74(logger(), D_00716108, &self->name, self->settings.points, amount);
    if (accept) {
        if (self->event) {
            func_0038417C(self->event);
            func_00383BEC(self->event);
        }
        self->time = 0;
        self->damaged = true;
        if (source != getPlayer())
            self->hitByOther = true;
        func_001E0D74(logger(), D_00716130, &self->name);
        temp = D_007160D0;
        MessagePipe_send(self->messages, temp);
        void *created = _Znwj(4);
        func_00373C18(created, source, type, hit, amount);
        void *item = created;
        func_005C1AFC(&self->damages, &item);
        if (self->settings.shake >= 0.0f)
            func_002464B0(&self->shake, func_002460BC(), 0.1f, 1.25f);
        func_0037C384(self);
        return !func_0037BBAC(D_00716140);
    } else {
        self->time = 0;
        func_001E0D74(logger(), D_00716158, &self->name);
        return 0;
    }
}
