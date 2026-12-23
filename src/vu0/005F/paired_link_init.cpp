/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/RangeCameraEntity.h"
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");
struct Link { const char *vt; u8 pad[12]; Entry entry; };
struct Child {
    const char *vt;
    u8 pad[0x2C];
    u128 pos, dir;
    u8 pad50[0x3C];
    Link *link;
    u8 pad90[16];
    Entry entry;
    u128 origin;
};
struct CameraState {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    u8 end[0xC];
};
/* The names at the start of the settings. */
struct Keys { Name keys[6]; };
struct Record { Name key; u128 pos, dir, scale; };
extern "C" {
extern const char D_0071AE70[], RangeCameraEntity_vtable[], D_006B5ED8[], D_006B5E58[], D_0071AE80[],
                  VIdleState_006B5E68_vtable[], D_006B5EF0[], D_006B5F18[], D_0071AE90[], WaitingForComeInState_vtable[];
extern void *D_00649D60;
/* matching device: a few matched definitions elsewhere use plainer types for these calls
   (func_0027240C, func_005F8DC8 and func_005F9040 as word functions); the registers are the same. */
void Entity_construct_base(RangeCameraEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
/* matching device: the 32-byte name is a value in the matched definition; it is passed here by
   reference to a copy the caller makes, which is the same call. */
void func_00379B9C(Entry *, const Name &, s32);
void func_00378AEC(void *, RangeCameraEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(CameraState *, const Name &);
void EntityStateMachine_change(void *, CameraState *);
void func_0020B498(Child *, const Name &);
void func_0020B8F0(Child *);
void func_0037D5C0(void *);
void func_00381CCC(void *, RangeCameraEntity *);
Record *func_0027240C(void *, const Name *);
void func_005F7DB8(RangeCameraEntitySettings *);
bool func_005F9040(RangeCameraEntity *);
void func_005F8DC8(RangeCameraEntity *);
}

static inline int Equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 bits = packed;
    u64 inverted = ~bits;
    int result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverted));
    return result;
}

static inline bool Blank(const RangeCameraEntity *self, int i)
{
    return Equal(((const Keys &)self->settings).keys[i].lo, 0) && Equal(((const Keys &)self->settings).keys[i].hi, 0);
}

static inline bool Present(const RangeCameraEntity *self, int i)
{
    bool same = Blank(self, i);
    return !same;
}

/* The same test with the first half already loaded. */
static inline bool BlankFrom(u128 lo, const RangeCameraEntity *self)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(lo, 0));
    int inverted;
    /* matching device: the opaque complement and the pinned flag, kept alive on the taken path,
       hold the reduction and its branch apart. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    register int first asm("$14") = (u32)inverted < 1;
    bool same = false;
    if (first) {
        asm("" : : "r"(first));
        same = Equal(self->settings.targetPlace.hi, 0);
    }
    return same;
}

extern "C" void RangeCameraEntity_construct(RangeCameraEntity *self, const RangeCameraEntitySettings *settings)
{
    /* matching device: an unused quadword at the bottom of the frame. */
    u128 spare[1];
    Name name;
    Entry result;
    Name key;
    Entity_construct_base(self, D_0071AE70, 0x1100, &settings->name, 5);
    *(const char **)self = RangeCameraEntity_vtable;
    self->settings = *settings;
    self->wanted = false;
    self->trigger.vtable = D_006B5ED8;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    f32 zero = 0.0f;
    self->trigger.time = zero;
    self->trigger.next = false;
    func_00379864((Entry *)&self->cameraTransform);
    func_00379864((Entry *)&self->targetTransform);
    Timer_set(&self->time, zero);
    self->partStates = 0;
    self->touchesBegin = 0;
    self->touchesEnd = 0;
    self->touchesLimit = 0;
    self->leavesBegin = 0;
    self->leavesEnd = 0;
    self->leavesLimit = 0;
    self->othersBegin = 0;
    self->othersEnd = 0;
    self->othersLimit = 0;
    self->playerKnown = false;
    func_0037D5C0(self->messages);
    self->enabled = true;
    self->byMessage = self->forced = false;
    self->f10E0 = D_006B5E58;
    self->owner = self;
    func_00381CCC(&self->f10E8, self);
    self->f10F0 = basis;
    const Name *key3 = (const Name *)&self->settings.range;
    u128 scale;
    if (Present(self, 3)) {
        Record *r = func_0027240C(D_00649D60, key3);
        u128 pos = r->pos, dir = r->dir;
        *(u128 *)&self->rangePosition = pos;
        *(u128 *)&self->rangeRotation = dir;
        scale = r->scale;
    } else {
        /* The original reads the direction before it is set when key 3 is blank. */
        /* matching device: skipping the declaration keeps it live from the function entry, so it
           takes a saved register. */
        goto fill;
        u128 unset;
    fill:
        *(u128 *)&self->rangeRotation = unset;
        *(u128 *)&self->rangePosition = (u128)basis;
        scale = (u128)basis;
    }
    *(u128 *)&self->rangeSize = scale;
    func_005F7DB8(&self->settings);
    void *manager = ::operator new(4);
    func_00378AEC(manager, self);
    self->states = manager;
    CameraState *listener = (CameraState *)::operator new(sizeof(CameraState));
    Octaword_fromText(&name, D_0071AE80);
    EntityState_construct_base(listener, name);
    listener->vt = VIdleState_006B5E68_vtable;
    listener->timer = 0;
    EntityStateMachine_change(self->states, listener);
    name = (Name &)self->settings.cameraPlace;
    func_00379B9C(&result, name, 1);
    u128 lo = self->settings.targetPlace.lo;
    /* matching device: cleared through a pointer so both stores follow the key load. */
    u128 *cleared = &name.lo;
    cleared[0] = 0;
    cleared[1] = 0;
    *(Entry *)&self->cameraTransform = result;
    if (BlankFrom(lo, self)) {
        ((Entry *)&self->targetTransform)->pos = *(u128 *)&self->rangePosition;
    } else {
        key = (Name &)self->settings.targetPlace;
        func_00379B9C(&result, key, 1);
        *(Entry *)&self->targetTransform = result;
    }
    Child *child = (Child *)::operator new(sizeof(Child));
    key = (Name &)self->settings.name;
    func_0020B498(child, key);
    child->vt = D_006B5EF0;
    func_00379864(&child->entry);
    self->camera = child;
    child->pos = ((Entry *)&self->cameraTransform)->pos;
    child->dir = ((Entry *)&self->targetTransform)->pos;
    child->origin = *(u128 *)&self->rangePosition;
    func_0020B8F0(child);
    Link *link = (Link *)::operator new(sizeof(Link));
    link->vt = D_006B5F18;
    func_00379864(&link->entry);
    self->target = link;
    link->entry = *(Entry *)&self->targetTransform;
    func_00379864(&result);
    ((Link *)self->target)->entry = result;
    ((Child *)self->camera)->link = (Link *)self->target;
    self->hasParts = func_005F9040(self);
    void *extra = ::operator new(4);
    func_00378AEC(extra, self);
    self->partStates = extra;
    if (self->hasParts) {
        func_005F8DC8(self);
        CameraState *second = (CameraState *)::operator new(sizeof(CameraState));
        Octaword_fromText(&key, D_0071AE90);
        EntityState_construct_base(second, key);
        second->vt = WaitingForComeInState_vtable;
        second->timer = 0;
        EntityStateMachine_change(self->partStates, second);
    }
}
