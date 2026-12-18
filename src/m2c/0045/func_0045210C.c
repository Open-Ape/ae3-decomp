#include "common.h"

typedef struct {
    void *vtable;
    s32 id;
    void *handle[2];
    s32 word10;
    f32 x, y, z;
} Record;

Record *_Znwj(u32);
void func_0020B350(void *, void **);
void func_0020B3B8(void **);
extern s32 D_006A3AB8;

Record *func_0045210C(Record *src)
{
    void *handle[2] __attribute__((aligned(16)));
    Record *dst;
    s32 word10;
    f32 x, y, z;

    dst = _Znwj(sizeof(*dst));
    func_0020B350(handle, src->handle);
    y = src->y;
    dst->id = src->id;
    word10 = src->word10;
    z = src->z;
    x = src->x;
    dst->vtable = &D_006A3AB8;
    func_0020B350(dst->handle, handle);
    dst->word10 = word10;
    /* matching device: keep x in its saved float register through the word store. */
    asm("" : "+f"(x));
    dst->x = x;
    dst->y = y;
    dst->z = z;
    func_0020B3B8(handle);
    return dst;
}
