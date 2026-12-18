#include "common.h"

/* Layout inferred from the allocation, the name copy and the object stores. */
typedef struct { s128 first, second; } Name;
typedef struct { s32 enabled, value; } Params;
typedef struct {
    Name name;
    u8 pad20[0xA0];
    s128 vector;
    u8 padD0[0x44];
    s32 value;
} Object;
typedef struct { Object **start, **end, **limit; } List;
typedef struct Manager Manager;

extern List *D_006490CC;
void *_Znwj(u32);
void func_00267888(Object *);
Manager *func_00253074(void);
s32 func_00253260(Manager *, const Name *);
u8 func_00267C24(Object *, const Params *);
s32 func_00253390(Manager *, s32, s32);
u8 func_00267D2C(Object *, s32, s32, s32);
void **func_002689E8(Object *, s32);
s128 func_002536B0(void **);
s32 func_00267F8C(Object *, void *);
void func_00240280(void);
void func_004854C4(List *, Object **, Object **);

Object *func_00240118(const Name *name, void *arg)
{
    Params params;
    s128 vec;
    Object *obj;
    Object *p = _Znwj(sizeof(Object));
    func_00267888(p);
    obj = p;

    Manager *manager = func_00253074();
    /* matching device: set up the manager in a0 before the name argument. */
    register Manager *owner asm("a0") = manager;
    const Name *lookup = name;
    asm("" : "+r"(lookup) : "r"(owner));
    s32 id = func_00253260(owner, lookup);
    params.enabled = 1;
    params.value = 0;
    func_00267C24(obj, &params);
    obj->value = 1000;
    func_00267D2C(obj, 0, func_00253390(manager, id, 0), 0);

    p = obj;
    s128 held = func_002536B0(func_002689E8(p, 0));
    /* matching device: keep the returned vector live while reloading the object. */
    asm("" : "+r"(held) : "m"(obj->value));
    vec = held;
    /* matching device: load the first name half after setting a1 and address both stores through t6. */
    register Name *dst asm("t6") = &obj->name;
    register void *param asm("a1") = arg;
    s128 first;
    asm("lq %0,%1" : "=r"(first) : "m"(name->first), "r"(param));
    dst->first = first;
    p->vector = vec;
    dst->second = name->second;
    func_00267F8C(obj, param);
    /* matching device: retain the stack copy of the vector through the call. */
    asm("" : : "m"(vec));
    func_00240280();

    List *list = D_006490CC;
    Object **end = list->end;
    if (end != list->limit) {
        if (end)
            *end = obj;
        list->end = end + 1;
    } else {
        func_004854C4(list, end, &obj);
    }
    return obj;
}
