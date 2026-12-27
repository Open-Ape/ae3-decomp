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

u8 playerDebug_isShown(s32);
void vector_pushBack_PlayerDebugShape(void *, s32 *);

void playerDebug_add(void *self, Obj *o, u8 now)
{
    u32 on = now;
    s32 handle = (s32)o->res.p;
    /* matching device: constrain the lifetime of o. */
    __asm__("" : "+r"(o));
    if (playerDebug_isShown(handle)) {
        if (on) {
            o->vt->release(o);
        } else {
            s32 id = o->vt->id(o);
            vector_pushBack_PlayerDebugShape((u8 *)self + 0xC, &id);
        }
    }
}
