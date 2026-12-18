/* matching device: -Os -G0 -fno-strict-aliasing for the key loads. */
#include "common.h"

struct Name { s128 lo, hi; };
extern char D_006B45A8[], D_006A2E98[];
struct Item { void (**vt)(Item *); };

/* Member boundaries inferred from the subobject cleanup calls. */
struct Obj {
    void *vt;
    u8 pad4[0x54], a[0x32C], b[0xC], c[0xB0];
    s32 handle;
    s32 pad444;
    Item *item;
    u8 pad44C[0x1C], d[4];
};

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
static inline __attribute__((always_inline)) void cleanup(Obj *obj)
{
    Name name;
    /* matching device: read the upper quadword first through the key address. */
    const Name *origin = &D_00716820;
    s128 hi = *(volatile const s128 *)&origin->hi;
    s128 lo = origin->lo;
    name.lo = lo;
    obj->vt = D_006B45A8;
    name.hi = hi;
    func_0037A7D0(name);

    void ***context = func_00281870();
    name = D_00716840;
    func_002801EC((void *)func_0028197C(context, &name.lo), obj->handle);

    if (obj->item)
        obj->item->vt[3](obj->item);
    func_0037D6B8(obj->d);
    func_00381320(obj->c);
    func_00378D08(obj->b);
    func_005C4A74(obj->a);
    obj->vt = D_006A2E98;
}

extern "C" void func_005C5110(Obj *obj)
{
    cleanup(obj);
}

extern "C" void func_005C51DC(Obj *obj)
{
    cleanup(obj);
    _ZdlPv(obj);
}
