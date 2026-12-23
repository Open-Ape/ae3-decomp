/* matching device: -Os -G0 -fno-strict-aliasing for the key loads. */
#include "game/entity/BreathEntity.h"

struct Name { s128 lo, hi; };
extern char BreathEntity_vtable[], Entity_vtable[];
struct Item { void (**vt)(Item *); };

extern "C" {
void _ZdlPv(void *);
void ***func_00281870();
s32 func_0028197C(void ***, const s128 *);
void func_002801EC(void *, s32);
void func_0037A7D0(const Name &);
void func_0037D6B8(void *);
void func_00381320(void *);
void func_00378D08(void *);
void func_005C4A74(void *);
extern const Name D_00716820, D_00716840;
}

/* matching device: inline the shared cleanup in both destructor forms. */
static inline __attribute__((always_inline)) void cleanup(BreathEntity *obj)
{
    Name name;
    /* matching device: read the upper quadword first through the key address. */
    const Name *origin = &D_00716820;
    s128 hi = *(volatile const s128 *)&origin->hi;
    s128 lo = origin->lo;
    name.lo = lo;
    *(void **)obj = BreathEntity_vtable;
    name.hi = hi;
    func_0037A7D0(name);

    void ***context = func_00281870();
    name = D_00716840;
    func_002801EC((void *)func_0028197C(context, &name.lo), (s32)obj->model);

    if (obj->callback)
        ((Item *)obj->callback)->vt[3]((Item *)obj->callback);
    func_0037D6B8(obj->messages);
    func_00381320(obj->motion);
    func_00378D08(obj->states);
    func_005C4A74(&obj->trigger);
    *(void **)obj = Entity_vtable;
}

extern "C" void BreathEntity_destruct(BreathEntity *obj)
{
    cleanup(obj);
}

extern "C" void BreathEntity_delete(BreathEntity *obj)
{
    cleanup(obj);
    _ZdlPv(obj);
}
