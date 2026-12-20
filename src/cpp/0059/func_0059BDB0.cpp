#include "common.h"

/* Field names inferred from the two pair initializers and the owner lookup. */
struct Name { s128 lo, hi; };
struct Pair { s16 x, y; };
struct Self {
    const char *vt;
    s32 *owner;
    u8 pad[0x64];
    s32 id, count;
    bool a, b, c;
    f32 zero;
    s32 last;
    Name name;
    s32 key;
    f32 x, y, z, w, rate, time;
    u8 sub[0x30] __attribute__((aligned(16)));
    Pair pairs[2];
    u8 gap[0x28];
    u128 matrix[4];
};
extern "C" {
extern Self *D_00697208;
extern const char D_006B2F50[], D_0070EBA0[];
extern const Name D_0070EB80;
void func_003327B0(Name *, const char *);
void func_0033BE88(Self *, Name *, Name *, s32);
void func_0031C628(void *, s32);
void func_00441F40(void *);
}

extern "C" void func_0059BDB0(Self *self, s32 id)
{
    /* matching device: preserve the spare name slot in the constructor frame. */
    Name name, scratch;
    func_003327B0(&name, D_0070EBA0);
    func_0033BE88(self, &name, &name, 0);
    self->id = id;
    self->count = 2;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->vt = D_006B2F50;
    self->zero = 0.0f;
    self->last = 0;
    self->key = 0;
    f32 zero = self->zero;
    self->y = zero;
    self->x = zero;
    self->w = zero;
    self->z = zero;
    self->time = zero;
    self->rate = zero;
    func_0031C628(self->sub, 2);
    /* matching device: retain the empty construction loop before the two pairs. */
    s32 count = 1;
    while (count--) {}
    Pair *p = self->pairs;
    count = 1;
    do {
        p->x = -1;
        p->y = -1;
        ++p;
    } while (--count != -1);

    func_00441F40(self->matrix);
    s128 lo = D_0070EB80.lo;
    s128 hi = D_0070EB80.hi;
    D_00697208 = self;
    self->key = *self->owner;
    self->name.lo = lo;
    self->name.hi = hi;
    self->w = 0.035f;
    self->time = 0.0f;
}
