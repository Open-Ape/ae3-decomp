#include "common.h"

/* Constructor of the thrown grenade (class name string "MGSGrenadeEntity"): looks up its model by name, creates the
   scene item at a transform and plays the throw sound there. Names are guesses from the strings and callees. */
struct Name {
    s128 low;
    s128 high;
};

struct Transform {
    s128 rows[3];
    s128 position;
};

struct Model {
    u8 pad0[0x100];
    char itemName[0xAC];
    f32 duration;
};

struct GrenadeEntity {
    void *vtable;
    u8 pad4[0x5C];
    s128 position;
    s128 startPosition;
    s128 rotation;
    s128 offset;
    s64 serial;
    Model *model;
    void *item;
    f32 duration;
    s32 unkB4;
    s32 flags;
};

extern "C" {
extern s64 D_006A2F28;
extern u8 D_006B05A0[]; /* the class's function table */
extern const char D_006FA250[]; /* "MGSGrenadeEntity" */
extern const char D_006FA268[]; /* "w_grenade.exdb" */
extern const char D_006FA278[]; /* "MGS_granada_throw" */
extern const Name D_006FA230; /* "default" */

void func_0020AE70(void *self, const char *className, s32 size, void *owner, s32 kind);
s32 func_001D5518();
s32 func_00246F88(const char *, s32);
Name func_0035AB88(const char *text);
Model *func_001D54D4(s32 bank, Name name);
void *func_00281870();
s32 func_0028197C(void *, const Name &);
void *func_0027F8CC(s32 group, const Name &, const Transform &, s32);
/* matching device: the definition returns the quaternion through this first pointer. */
void func_0035A330(s128 *rotation, const Transform *);
s32 func_0036252C(const Name &, s128 position, s32, s32, s32, s32, s32, f32 volume);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void func_005462F8(GrenadeEntity *self, void *owner, const char *modelName, s32 flags,
                              const Transform *transform, s128 offset, f32 duration) {
    func_0020AE70(self, D_006FA250, sizeof(GrenadeEntity), owner, 5);
    self->vtable = D_006B05A0;
    self->serial = nextSerial();

    s32 bank = func_00246F88(D_006FA268, func_001D5518());
    self->model = func_001D54D4(bank, func_0035AB88(modelName));

    s32 group;
    {
        Name name = D_006FA230;
        /* matching device: keeps the pointer clear behind the name copy. */
        __asm__("" : "+m"(name) : : "memory");
        self->item = NULL;
        group = func_0028197C(func_00281870(), name);
    }
    self->item = func_0027F8CC(group, func_0035AB88(self->model->itemName), *transform, 0);
    func_0035A330(&self->rotation, transform);

    if (duration < 0.0f) {
        duration = self->model->duration;
    }
    self->duration = duration;
    self->startPosition = transform->position;
    self->flags = flags;
    self->unkB4 = 0;
    self->position = transform->position;
    self->offset = offset;
    func_0036252C(func_0035AB88(D_006FA278), self->startPosition, 0x40, 0x40, 0, 0, 0, 1.0f);
}
