#include "common.h"

typedef struct {
    s128 a, b;
} Name;

extern const char D_006E3458[];
Name Octaword_fromText(const char *);

/* The two names are 32 bytes each, with the second starting at offset 0x100. */
typedef struct {
    Name n0;
    u8 pad20[0xE0];
    Name n100;
    s32 f120;
    u8 b124;
    u8 pad125[3];
    f32 f128;
    f32 f12C;
} Obj;

/* Start values for the settings of a breath of fire along a path: the dragon effect at normal size and speed. */
void BreathEntitySettings_construct(Obj *self)
{
    Name tmp;

    tmp.a = 0;
    tmp.b = 0;
    /* matching device: -fno-strict-aliasing and max-pending-list-length=6
     * place the return address save before this unsigned quadword clear. */
    *(u128 *)&self->n0.a = 0;
    self->n0.b = 0;
    self->f120 = 0;
    self->b124 = 0;
    tmp = Octaword_fromText(D_006E3458);
    self->f128 = 1.0f;
    self->n100 = tmp;
    self->f12C = 1.0f;
}
