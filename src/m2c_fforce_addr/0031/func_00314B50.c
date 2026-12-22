/* matching device: -Os -G0 -fforce-addr for instruction scheduling and register allocation. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    /* matching device: reduce packed equality to a scalar. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

typedef struct {
    v4si name;
    f32 frame;
} Key;

typedef struct {
    u8 *owner;
    s32 index;
    f32 rate;
    f32 times[2];
    s32 count;
} KeyTimes;

extern v4si D_007078C0;
#ifdef VERSION_SCPS_15096
extern f32 D_00635488;
#endif
void *func_0025F0CC(void);
s32 func_0025F4C8(void *anims, s32 index);
s32 func_0025F4F8(void *anims, s32 index, s32 key, Key **out, s32 *extra);

void func_00314B50(KeyTimes *self)
{
    Key *key;
    s32 extra;
    void *anims = func_0025F0CC();
    self->index = *(s32 *)(self->owner + 0xFC);
    self->count = 0;
    self->rate = *(f32 *)(self->owner + 0x100);
    s32 total = func_0025F4C8(anims, self->index);
    s32 i;
    for (i = 0; i < total && self->count < 2; ++i) {
        func_0025F4F8(anims, self->index, i, &key, &extra);
        if (Eq128(key->name, D_007078C0)) {
#ifdef VERSION_SCPS_15096
            self->times[self->count++] = key->frame * D_00635488;
#else
            self->times[self->count++] = key->frame * (1.0f / 59.94f);
#endif
        }
    }
}
