#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef void (*Handler)(void);

void func_002EB344(Name *);
void _ZdlPv(void *);

extern u8 MGSBossProcEntity_vtable[];
extern u8 Entity_vtable[];
extern Handler D_00693A08[];

typedef struct {
    void *vtable;
    u8 pad[0xAC];
    s32 kind;
} MGSBossProcEntity;

/* deleting destructor */
void MGSBossProcEntity_delete(MGSBossProcEntity *self)
{
    Name zero;
    zero.a = 0;
    self->vtable = MGSBossProcEntity_vtable;
    zero.b = 0;
    func_002EB344(&zero);
    D_00693A08[self->kind]();
    self->vtable = Entity_vtable;
    _ZdlPv(self);
}
