#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
static inline s64 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s64 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

typedef struct {
    v4si name;
    f32 frame;
} Key;

typedef struct {
    f32 times[8];
    s32 count;
} KeyTimes;

extern v4si D_00707840;
#ifdef VERSION_SCPS_15096
extern f32 D_00635488;
#endif
void *func_0025F0CC(void);
s32 func_0025F14C(void *anims, s32 id);
s32 func_0025F4C8(void *anims, s32 index);
s32 func_0025F4F8(void *anims, s32 index, s32 key, Key **out, s32 *extra);

void func_00313C6C(KeyTimes *self, s32 id) {
    Key *key;
    s32 extra;
    void *anims = func_0025F0CC();
    s32 index = func_0025F14C(anims, id);
    s32 total = func_0025F4C8(anims, index);
    s32 i;

    self->count = 0;
    for (i = 0; i < total; i++) {
        func_0025F4F8(anims, index, i, &key, &extra);
        if (Eq128(key->name, D_00707840)) {
#ifdef VERSION_SCPS_15096
            self->times[self->count] = key->frame * D_00635488;
#else
            self->times[self->count] = key->frame * (1.0f / 59.94f);
#endif
            self->count++;
            if (self->count == 8) {
                return;
            }
        }
    }
}
