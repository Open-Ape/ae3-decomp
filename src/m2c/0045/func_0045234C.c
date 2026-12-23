#include "common.h"

typedef struct {
    void *vtable;
    s32 id;
    void *handle[2];
    s32 word10;
    s32 word14;
    f32 x, y, z;
} Record;

Record *_Znwj(u32);
void EntityHandle_copy_construct(void *, void **);
void EntityHandle_destruct(void **);
extern s32 D_006A3A88;

Record *func_0045234C(Record *src)
{
    void *handle[2] __attribute__((aligned(16)));
    Record *dst;
    s32 word10;
    s32 word14;
    f32 x, y, z;

    dst = _Znwj(sizeof(*dst));
    EntityHandle_copy_construct(handle, src->handle);
    y = src->y;
    dst->id = src->id;
    word10 = src->word10;
    z = src->z;
    dst->vtable = &D_006A3A88;
    x = src->x;
    /* matching device: load the second word separately to preserve the order of the float loads. */
    word14 = *((s32 *)&src->word14);
    EntityHandle_copy_construct(dst->handle, handle);
    dst->word10 = word10;
    dst->word14 = word14;
    dst->x = x;
    dst->y = y;
    dst->z = z;
    EntityHandle_destruct(handle);
    return dst;
}
