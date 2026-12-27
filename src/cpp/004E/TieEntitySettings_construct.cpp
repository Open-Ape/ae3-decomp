#include "common.h"

struct Name {
    s128 a, b;
    Name() {}
    Name(const char *s) throw();
    /* matching device: reuse the name temporary for in-place construction. */
    static void *operator new(unsigned int, void *p) throw() { return p; }
};

/* Layout inferred from the five name slots and the caller's 0xC0-byte block. */
struct Obj {
    Name n0, n20, n40, n60;
    s32 index;
    u8 pad84[0xC];
    Name n90;
    f32 x, y;
};

extern "C" char D_006E3310[];
/* Start values for the settings of a chain of joints: 7 joints named prg_suzu_, each 6.5 long, gravity -0.1. */
extern "C" void TieEntitySettings_construct(Obj *self)
{
    Name tmp;

    self->index = 7;
    /* matching device: clear both halves of the first name before the temporary. */
    *(volatile s128 *)&self->n0.a = 0;
    *(volatile s128 *)&self->n0.b = 0;
    tmp.a = 0;
    tmp.b = 0;
    self->n60 = tmp;
    self->n20 = tmp;
    self->n40 = tmp;

    new (&tmp) Name(D_006E3310);
    self->n90 = tmp;
    self->x = 6.5f;
    self->y = -0.1f;
}
