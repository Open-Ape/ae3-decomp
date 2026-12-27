/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/RangeCameraEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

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
extern const char D_0071AE70[], RangeCameraEntity_vtable[], RangeCameraTrigger_vtable[], RangeCameraQueryComment_vtable[], D_0071AE80[],
                  RangeCamera_VIdleState_vtable[], RangeCamera_vtable[], RangeCameraTarget_vtable[], D_0071AE90[], WaitingForComeInState_vtable[];
extern void *stagePlaceholders;
/* matching device: a few matched definitions elsewhere use plainer types for these calls
   (PlaceholderTable_find, RangeCameraEntity_findPartPlaces and RangeCameraEntity_hasActivePart as word functions); the registers are the same. */
void Entity_construct_base(RangeCameraEntity *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
/* matching device: the 32-byte name is a value in the matched definition; it is passed here by
   reference to a copy the caller makes, which is the same call. */
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void EntityStateMachineHandle_construct(void *, RangeCameraEntity *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(CameraState *, const Name &);
void EntityStateMachine_change(void *, CameraState *);
void Camera_construct_base(Child *, const Name &);
void cameras_add(Child *);
void MessagePipe_construct(void *);
void EntitySwitches_construct(void *, RangeCameraEntity *);
Record *PlaceholderTable_find(void *, const Name *);
void RangeCameraEntitySettings_copyPartNames(RangeCameraEntitySettings *);
bool RangeCameraEntity_hasActivePart(RangeCameraEntity *);
void RangeCameraEntity_findPartPlaces(RangeCameraEntity *);
}

static inline bool Blank(const RangeCameraEntity *self, int i)
{
    return emptyName(((const Keys &)self->settings).keys[i].lo) && emptyName(((const Keys &)self->settings).keys[i].hi);
}

static inline bool Present(const RangeCameraEntity *self, int i)
{
    bool same = Blank(self, i);
    return !same;
}

/* The same test with the first half already loaded. */
static inline bool BlankFrom(u128 lo, const RangeCameraEntity *self)
{
    u64 packed = equalWords(lo, 0);
    u64 inverted;
    /* matching device: the opaque complement and the pinned flag, kept alive on the taken path,
       hold the reduction and its branch apart. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(packed));
    register s64 first asm("$14") = inverted < 1;
    bool same = false;
    if (first) {
        asm("" : : "r"(first));
        same = emptyName(self->settings.targetPlace.hi);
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
    self->trigger.vtable = (const TriggerPartMethods *)RangeCameraTrigger_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    f32 zero = 0.0f;
    self->trigger.value = zero;
    self->trigger.next = false;
    EntityTransform_construct((Entry *)&self->cameraTransform);
    EntityTransform_construct((Entry *)&self->targetTransform);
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
    MessagePipe_construct(self->messages);
    self->enabled = true;
    self->byMessage = self->forced = false;
    self->f10E0 = RangeCameraQueryComment_vtable;
    self->owner = self;
    EntitySwitches_construct(&self->f10E8, self);
    self->f10F0 = basis;
    const Name *key3 = (const Name *)&self->settings.range;
    u128 scale;
    if (Present(self, 3)) {
        Record *r = PlaceholderTable_find(stagePlaceholders, key3);
        u128 pos = r->pos, dir = r->dir;
        self->rangePosition = pos;
        self->rangeRotation = dir;
        scale = r->scale;
    } else {
        /* The original reads the direction before it is set when key 3 is blank. */
        /* matching device: skipping the declaration keeps it live from the function entry, so it
           takes a saved register. */
        goto fill;
        u128 unset;
    fill:
        self->rangeRotation = unset;
        self->rangePosition = basis;
        scale = (u128)basis;
    }
    self->rangeSize = scale;
    RangeCameraEntitySettings_copyPartNames(&self->settings);
    void *manager = ::operator new(4);
    EntityStateMachineHandle_construct(manager, self);
    self->states = manager;
    CameraState *listener = (CameraState *)::operator new(sizeof(CameraState));
    Octaword_fromText(&name, D_0071AE80);
    EntityState_construct_base(listener, name);
    listener->vt = RangeCamera_VIdleState_vtable;
    listener->timer = 0;
    EntityStateMachine_change(self->states, listener);
    name = (Name &)self->settings.cameraPlace;
    EntityTransform_constructFromName(&result, name, 1);
    u128 lo = self->settings.targetPlace.lo;
    /* matching device: cleared through a pointer so both stores follow the key load. */
    u128 *cleared = &name.lo;
    cleared[0] = 0;
    cleared[1] = 0;
    *(Entry *)&self->cameraTransform = result;
    if (BlankFrom(lo, self)) {
        ((Entry *)&self->targetTransform)->pos = self->rangePosition;
    } else {
        key = (Name &)self->settings.targetPlace;
        EntityTransform_constructFromName(&result, key, 1);
        *(Entry *)&self->targetTransform = result;
    }
    Child *child = (Child *)::operator new(sizeof(Child));
    key = (Name &)self->settings.name;
    Camera_construct_base(child, key);
    child->vt = RangeCamera_vtable;
    EntityTransform_construct(&child->entry);
    self->camera = child;
    child->pos = ((Entry *)&self->cameraTransform)->pos;
    child->dir = ((Entry *)&self->targetTransform)->pos;
    child->origin = self->rangePosition;
    cameras_add(child);
    Link *link = (Link *)::operator new(sizeof(Link));
    link->vt = RangeCameraTarget_vtable;
    EntityTransform_construct(&link->entry);
    self->target = link;
    link->entry = *(Entry *)&self->targetTransform;
    EntityTransform_construct(&result);
    ((Link *)self->target)->entry = result;
    ((Child *)self->camera)->link = (Link *)self->target;
    self->hasParts = RangeCameraEntity_hasActivePart(self);
    void *extra = ::operator new(4);
    EntityStateMachineHandle_construct(extra, self);
    self->partStates = extra;
    if (self->hasParts) {
        RangeCameraEntity_findPartPlaces(self);
        CameraState *second = (CameraState *)::operator new(sizeof(CameraState));
        Octaword_fromText(&key, D_0071AE90);
        EntityState_construct_base(second, key);
        second->vt = WaitingForComeInState_vtable;
        second->timer = 0;
        EntityStateMachine_change(self->partStates, second);
    }
}
