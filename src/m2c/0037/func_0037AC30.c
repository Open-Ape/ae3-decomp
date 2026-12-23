#include "common.h"

typedef struct { s128 a, b; } Name;
typedef struct Entry Entry;
typedef struct { u8 pad[8]; void *(*lookup)(Entry *, s128); } Vtable;
struct Entry { Vtable *vt; };
Entry *entities_find_0020B130(const Name *);
void func_0037D970(void *, const Name *, const Name *);
extern s128 D_00719260;

s32 func_0037AC30(const Name *a, const Name *b, const Name *c)
{
    Name x, y, z;
    x = *a;
    y = *b;
    z = *c;
    Entry *obj = entities_find_0020B130(&x);
    /* matching device: keep the result flag in t7 until the epilogue. */
    register s32 ok asm("t7") = 0;
    if (obj) {
        void *item = obj->vt->lookup(obj, D_00719260);
        ok = 0;
        if (item) {
            func_0037D970(item, &y, &z);
            ok = 1;
        }
    }
    return ok;
}
