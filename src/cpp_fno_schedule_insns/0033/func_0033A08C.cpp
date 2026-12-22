/* matching device: -fno-schedule-insns for retail instruction order */
// func_0033A08C: constructor (complete-object copy; func_00339FE8 is the base-object copy). Placeholder names.
#include "common.h"

/* Field names are inferred from the stores here and from the functions that use the object. */
struct Link {
    void *vtable;
    s128 key;
    void *field20;
    s32 field24;
    f32 field28, field2C;
    s32 field30, field34;
    void *model;
    s32 field3C;
};

struct B_0033A08C {
    void *model;
    s32 *entries;
    Link *link;
    s32 fieldC;
    bool visible;
    s32 field14;
    s32 field18[2];
    bool requested;
    s32 field24, field28;
    f32 field2C;
    s32 listener;
    B_0033A08C();
};

extern "C" {
void *_Znwj(unsigned);
extern void *D_006A31C0[];
}

B_0033A08C::B_0033A08C()
{
    model = 0;
    B_0033A08C *self = this;
    /* matching device: use the saved object pointer from the second clear on. */
    asm("" : "+r"(self));
    self->entries = 0;

    Link *p = (Link *)_Znwj(sizeof(Link));
    p->field30 = 0;
    p->field34 = 0;
    p->field24 = 1;
    p->field2C = 1.0f;
    p->key = 0;
    p->field28 = 1.0f;
    p->vtable = D_006A31C0;
    self->link = p;
    self->requested = true;
    self->listener = 0;
    self->fieldC = 0;
    self->field24 = -1;
    self->visible = true;
    self->field14 = 0;
    self->field28 = 0;
    p->field20 = 0;
    self->field2C = 100.0f;
    p->model = 0;
}
