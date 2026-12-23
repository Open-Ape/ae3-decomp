#include "game/entity/ObjspawnEntity.h"
#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

typedef simd::Octaword Name;

/* The state of the kind D_0071A050. */
struct SpawnState {
    const char *vt;
    u8 pad[0x3C];
    s32 a, b;
    f32 timer;
    u8 pad4C[4];
};

static inline bool matches(const ObjspawnEntity *self, const Name &key)
{
    return equal(self->settings.kind.lo, key.lo) && equal(self->settings.kind.hi, key.hi);
}

static inline bool empty(const ObjspawnEntity *self, int i)
{
    return equal(self->settings.entries[i].lo, 0) && equal(self->settings.entries[i].hi, 0);
}

extern "C" {
extern const char D_0071A040[], ObjspawnEntity_vtable[], D_0071A050[], D_0071A058[], BarrelClass_vtable[];
void Entity_construct_base(ObjspawnEntity *, const char *, s32, const Name *, s32);
void func_00378AEC(void *, ObjspawnEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(SpawnState *, const Name &);
void Timer_set(f32 *, f32);
void EntityStateMachine_change(void *, SpawnState *);

void ObjspawnEntity_construct(ObjspawnEntity *self, const ObjspawnEntitySettings *settings)
{
    Name key, name;
    Entity_construct_base(self, D_0071A040, 0x200, &settings->name, 5);
    *(const char **)self = ObjspawnEntity_vtable;
    self->settings = *settings;
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    Octaword_fromText(&key, D_0071A050);
    if (matches(self, key)) {
        SpawnState *listener = (SpawnState *)::operator new(sizeof(SpawnState));
        Octaword_fromText(&name, D_0071A058);
        EntityState_construct_base(listener, name);
        listener->vt = BarrelClass_vtable;
        Timer_set(&listener->timer, 0.0f);
        listener->b = 0;
        listener->a = 0;
        EntityStateMachine_change(self->states, listener);
    }
    if (!empty(self, 3))
        self->count = 4;
    else if (!empty(self, 2))
        self->count = 3;
    else if (!empty(self, 1))
        self->count = 2;
    else if (!empty(self, 0))
        self->count = 1;
}
}
