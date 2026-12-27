#include "common.h"

extern void *operator_new(u32 n);
extern void vector_construct_SoundHandle(void *p, void *a);
extern void vector_construct_SoundResource(void *p, void *a);
extern void allocator_destruct_SoundResource(void *a);

/* Makes the manager of all sound effects with empty lists; called when the sound system starts. */
void SoundEffectManager_construct(void **out) {
    char a[16];
    char b[16];
    u8 *p = operator_new(0x20);
    vector_construct_SoundHandle(p, a);
    vector_construct_SoundResource(p + 0xC, b);
    allocator_destruct_SoundResource(b);
    *out = p;
    *(s32 *)(p + 0x1C) = 0;
    *(s32 *)(p + 0x18) = 0;
}
