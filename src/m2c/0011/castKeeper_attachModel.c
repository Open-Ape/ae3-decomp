#include "common.h"

typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0xC]; void *obj; } Slot;
typedef struct {
    Slot slots[8];
    Name names[8];
} Self;

extern char D_006C40B8[];
s32 strcmp(const char *, const char *);
Name Octaword_fromText(const char *);
void castKeeper_detachModel(Self *, s32, Name *);
void Puppet_attachModel(void *, Name *);

/* Gives an actor an additional model such as something to wear, in place of the one before; nothing calls it. */
void castKeeper_attachModel(Self *self, s32 i, Name *name)
{
    Name saved = *name;
    if (strcmp(D_006C40B8, (char *)&self->names[i]) != 0) {
        Name tmp;
        s128 x = self->names[i].a;
        tmp.a = x;
        x = self->names[i].b;
        tmp.b = x;
        castKeeper_detachModel(self, i, &tmp);
        tmp = Octaword_fromText(D_006C40B8);
        self->names[i].a = tmp.a;
        self->names[i].b = tmp.b;
    }
    Puppet_attachModel(self->slots[i].obj, &saved);
    self->names[i].a = saved.a;
    self->names[i].b = saved.b;
}
