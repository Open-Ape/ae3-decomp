#include "quadword_pair.h"

typedef struct {
    void *vtable;
    u8 pad04[0xBC];
    s32 handles[3];
    u8 memberCC[1];
} MGSMMissileEntity;

extern s32 MGSMMissileEntity_vtable;
extern s32 Entity_vtable;
extern QuadwordPair D_006FB5B0;
s32 func_001651E4(void *);
void func_00165220(void *);
void *func_00281870(void);
s32 func_0028197C(void *, const QuadwordPair *);
void func_002801EC(s32, s32);
void _ZdlPv(void *);

static inline __attribute__((always_inline)) void release_handles(MGSMMissileEntity *object)
{
    QuadwordPair key;
    s32 group;
    void *context;

    object->vtable = &MGSMMissileEntity_vtable;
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
    object->vtable = &Entity_vtable;
}

void MGSMMissileEntity_destruct(MGSMMissileEntity *object)
{
    release_handles(object);
}

void MGSMMissileEntity_delete(MGSMMissileEntity *object)
{
    release_handles(object);
    _ZdlPv(object);
}
