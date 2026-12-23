/* matching device: limit the pending memory list to 3 for the name copies. */
#include "common.h"

/* The two 32-byte keys and method at offset 8 are inferred from the calls. */
typedef struct { s128 a, b; } Name;
typedef struct Entry Entry;
typedef struct { u8 pad[8]; void *(*lookup)(Entry *, s128); } Vtable;
struct Entry { Vtable *vt; };
Entry *entities_find_0020B130(const Name *);
void MessagePipe_send(void *, const Name *);
extern s128 D_00719800;

s32 func_0037E45C(const Name *a, const Name *b)
{
    Name x, y;
    /* matching device: form the second name address in s0 before the lookup. */
    register Name *second asm("s0") = &y;
    asm("" : : "r"(second));

    x = *a;
    y = *b;
    Entry *obj = entities_find_0020B130(&x);
    /* matching device: keep the result flag in t7 until the epilogue. */
    register s32 ok asm("t7") = 0;
    if (obj) {
        void *item = obj->vt->lookup(obj, D_00719800);
        if (item) {
            MessagePipe_send(item, second);
            ok = 1;
        } else {
            ok = 0;
        }
    }
    return ok;
}
