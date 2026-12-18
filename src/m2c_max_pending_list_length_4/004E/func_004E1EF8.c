/* matching device: --param max-pending-list-length=4 schedules the name and flag stores. */
#include "common.h"

/* Inferred from the 0x140-byte allocation and the two embedded constructor calls. */
typedef struct { s128 first, second; } Name;
typedef struct {
    void *vt;
    u8 valid;
    u8 pad[11];
    Name name;
    u8 flagA, flagB;
    u8 gap[6];
    u8 first[0x68], second[0x60];
    s64 lo, hi;
    s32 state;
    u8 gap114[8];
    s32 x, y;
} Obj;

extern u8 D_006ADFA8[];
void func_004D9A50(void *);
void func_002B5640(void *);

void func_004E1EF8(Obj *p, const Name *name, s32 a, s32 b)
{
    /* matching device: clear valid through the saved receiver after the first name store. */
    register Obj *self asm("s0") = p;
    p->name.first = name->first;
    asm("sb $0,4(%1)" : "=m"(self->valid) : "r"(self), "m"(p->name.first));
    /* matching device: keep the original pointer for the table and the first constructor. */
    asm("" : "+r"(self) : : "memory");
    self->flagA = a;
    p->vt = D_006ADFA8;
    /* matching device: separate the two flag stores. */
    while (0) {}
    self->flagB = b;
    self->name.second = name->second;
    func_004D9A50(p->first);
    func_002B5640(self->second);
    self->lo = 0;
    self->hi = 0;
    self->state = 0;
    self->x = 0;
    self->y = 0;
}
