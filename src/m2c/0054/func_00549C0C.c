#include "quadword_pair.h"

typedef struct {
    void *vtable;
    u8 pad04[0xBC];
    s32 handles[3];
    u8 memberCC[1];
} Object;

extern s32 D_006B06B0;
extern s32 D_006A2E98;
extern QuadwordPair D_006FB5B0;
s32 func_001651E4(void *);
void func_00165220(void *);
void *func_00281870(void);
s32 func_0028197C(void *, const QuadwordPair *);
void func_002801EC(s32, s32);
void _ZdlPv(void *);

static inline __attribute__((always_inline)) void release_handles(Object *object)
{
    QuadwordPair key;
    s32 group;
    void *context;

    object->vtable = &D_006B06B0;
    if (func_001651E4(object->memberCC))
        func_00165220(object->memberCC);

    context = func_00281870();
    key = D_006FB5B0;
    group = func_0028197C(context, &key);
    if (object->handles[0])
        func_002801EC(group, object->handles[0]);
    if (object->handles[1])
        func_002801EC(group, object->handles[1]);
    if (object->handles[2])
        func_002801EC(group, object->handles[2]);
    object->vtable = &D_006A2E98;
}

void func_00549C0C(Object *object)
{
    release_handles(object);
}

void func_00549CD8(Object *object)
{
    release_handles(object);
    _ZdlPv(object);
}
