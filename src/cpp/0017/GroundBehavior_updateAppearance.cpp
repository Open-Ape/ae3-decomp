#include "common.h"

typedef s32 (*Slot)(void *, void *);
struct VObj { Slot *vt; };

struct Model { u8 pad[0x40]; u128 pos; };
struct Owner {
    u8 pad0[0x14];
    Model *model;
    u8 pad18[0x34];
    void *unk4C;
};

struct Self {
    u8 pad0[8];
    Owner *owner;
    u8 padC[0x4B0 - 0xC];
    VObj *a;
    u8 pad4B4[0x4D4 - 0x4B4];
    VObj *b;
    u8 pad4D8[8];
    VObj *c;
    u8 pad4E4[0x528 - 0x4E4];
    VObj *d;
    u8 pad52C[0x690 - 0x52C];
    s32 mode;
};

extern "C" {
void Puppet_update(Model *m) throw();
u128 NavWalker_move(void *p, u128 *pos) throw();
void Puppet_setPosition(Model *m, u128 *pos) throw();
}

/* Advances the entrance motion and movement, updates the puppet and applies navigation unless the appearance mode
 * bypasses it. */
extern "C" s32 GroundBehavior_updateAppearance(Self *self)
{
    self->a->vt[10](self->a, &self->a);
    self->b->vt[16](self->b, &self->b);
    self->c->vt[16](self->c, &self->c);
    if (self->d) {
        self->d->vt[16](self->d, &self->d);
    }
    Puppet_update(self->owner->model);
    if (self->mode != 2) {
        u128 p = self->owner->model->pos;
        u128 q = NavWalker_move(self->owner->unk4C, &p);
        Puppet_setPosition(self->owner->model, &q);
    }
    return 0;
}
