#include "game/entity/MGSGrenadeEntity.h"

/* Constructor of the thrown grenade (class name string "MGSGrenadeEntity"): looks up its model by name, creates the
   scene item at a transform and plays the throw sound there. Names are guesses from the strings and callees. */
typedef simd::Octaword Name;

struct Transform {
    s128 rows[3];
    s128 position;
};

extern "C" {
extern s64 D_006A2F28;
extern u8 MGSGrenadeEntity_vtable[]; /* the class's function table */
extern const char D_006FA250[]; /* "MGSGrenadeEntity" */
extern const char D_006FA268[]; /* "w_grenade.exdb" */
extern const char D_006FA278[]; /* "MGS_granada_throw" */
extern const Name D_006FA230; /* "default" */

void Entity_construct_base(void *self, const char *className, s32 size, void *name, s32 kind);
s32 func_001D5518();
s32 func_00246F88(const char *, s32);
Name Octaword_fromText(const char *text);
MGSBombRecord *func_001D54D4(s32 bank, Name name);
void *func_00281870();
s32 func_0028197C(void *, const Name &);
void *func_0027F8CC(s32 group, const Name &, const Transform &, s32);
/* matching device: the definition returns the quaternion through this first pointer. */
void func_0035A330(s128 *rotation, const Transform *);
s32 func_0036252C(const Name &, s128 position, s32, s32, s32, s32, s32, f32 volume);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void MGSGrenadeEntity_construct(MGSGrenadeEntity *self, void *name, const char *recordName, Entity *owner,
                              const Transform *transform, s128 velocity, f32 duration) {
    Entity_construct_base(self, D_006FA250, sizeof(MGSGrenadeEntity), name, 5);
    *(u8 **)self = MGSGrenadeEntity_vtable;
    self->serial = nextSerial();

    s32 bank = func_00246F88(D_006FA268, func_001D5518());
    self->record = func_001D54D4(bank, Octaword_fromText(recordName));

    s32 group;
    {
        Name name = D_006FA230;
        /* matching device: keeps the pointer clear behind the name copy. */
        __asm__("" : "+m"(name) : : "memory");
        self->model = NULL;
        group = func_0028197C(func_00281870(), name);
    }
    self->model = func_0027F8CC(group, Octaword_fromText(self->record->modelName), *transform, 0);
    func_0035A330((s128 *)&self->rotation, transform);

    if (duration < 0.0f) {
        duration = self->record->duration;
    }
    self->timer = duration;
    self->current = (simd::Vector)transform->position;
    self->owner = owner;
    self->flags = 0;
    *(s128 *)&self->next = transform->position;
    self->velocity = (simd::Vector)velocity;
    func_0036252C(Octaword_fromText(D_006FA278), (s128)self->current, 0x40, 0x40, 0, 0, 0, 1.0f);
}
