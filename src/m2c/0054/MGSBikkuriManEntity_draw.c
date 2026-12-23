#include "common.h"

/* The slot layout follows the 0xC0 stride and the two halfword tests. */
typedef struct {
    u8 pad[0x60];
    s16 id;
    s16 type;
    u8 pad64[0x5C];
} Slot;

typedef struct {
    u8 pad[0x60];
    Slot slots[16];
    u8 padC60[4];
    void *context;
    void *counts;
    u64 *packet;
} MGSBikkuriManEntity;

s32 func_002CF258(void);
u64 *func_00543E78(void *);
s32 func_003AFB68(void *, s32);
void *func_003AFE00(s32, s32);
void *func_002BDD28(void *, void *, Slot *);
s32 func_003B2F90(s32);
void func_003B7798(void *, void *);

static inline void submit(MGSBikkuriManEntity *self, Slot *s, s32 type)
{
    s32 value;
    self->packet = func_00543E78(self);
    value = func_003AFB68(self->counts, type);
    self->packet = func_003AFE00((s32)func_00543E78(self), value);
    self->packet = func_002BDD28(func_00543E78(self), self->context, s);
}

void MGSBikkuriManEntity_draw(MGSBikkuriManEntity *self)
{
    Slot *s;
    s32 remaining;

    if (!func_002CF258())
        return;

    /* matching device: form the first slot in a2 separately from the saved receiver. */
    register Slot *first asm("a2") = self->slots;
    asm("" : "+r"(self) : "r"(first));
    /* matching device: separate the saved receiver from the first loop iteration. */
    asm("" : "+r"(first), "+r"(self));
    /* matching device: initialize the saved slot and countdown together, in that order. */
    asm("move %0,%2\n\tli %1,15" : "=r"(s), "=r"(remaining) : "r"(first));
    do {
        switch (s->type) {
        case 0:
            if (s->id >= 0) {
                submit(self, s, 0);
            }
            break;
        case 1:
            if (s->id >= 0) {
                submit(self, s, 1);
            }
            break;
        }
        ++s;
    } while (--remaining >= 0);
    if (self->packet) {
        self->packet = (u64 *)func_003B2F90((s32)self->packet);
        func_003B7798(self->context, self->packet);
        self->packet = 0;
    }
}
