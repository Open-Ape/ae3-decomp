#include "common.h"

typedef struct { void *p; } Handle;
typedef struct Obj Obj;
typedef struct {
    s32 (*id)(Obj *);
    void (*release)(Obj *);
} ObjVtbl;
struct Obj {
    ObjVtbl *vt;
    Handle res;
};

u8 func_00346D54(s32);
void func_005B0068(void *, s32 *);

void func_005AFFB4(void *self, Obj *o, u8 now)
{
    u32 on = now;
    s32 handle = (s32)o->res.p;
    /* matching device: constrain the lifetime of o. */
    __asm__("" : "+r"(o));
    if (func_00346D54(handle)) {
        if (on) {
            o->vt->release(o);
        } else {
            s32 id = o->vt->id(o);
            func_005B0068((u8 *)self + 0xC, &id);
        }
    }
}
