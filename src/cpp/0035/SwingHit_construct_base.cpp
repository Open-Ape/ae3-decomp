// Constructor of the class with vtable SwingHit_vtable: runs the base-class constructor GadgetHit_construct_base with its source
// object's id, time and size pair, then keeps the source. Retail keeps both constructor copies: the base-object one
// (C2) at 0x00353AB4 and the complete-object one (C1) at 0x00353B08. The width is read before the height.
#include "common.h"

struct Size_00353AB4 {
    s32 w, h;
};

struct Source_00353AB4 {
    u8 pad0[0xB0];
    s64 id;
    u8 padB8[0x54];
    f32 time;
    Size_00353AB4 *size;
};

extern "C" {
extern char SwingHit_vtable[];
void GadgetHit_construct_base(void *, s32, s64, f32, void *, s32, s32) throw();
}

struct SwingHit {
    void *vtbl;
    u8 pad4[0x5C];
    Source_00353AB4 *source;
    SwingHit(s32 a, Source_00353AB4 *src, void *c);
};

SwingHit::SwingHit(s32 a, Source_00353AB4 *src, void *c)
{
    s32 w = src->size->w;
    GadgetHit_construct_base(this, a, src->id, src->time, c, w, src->size->h);
    source = src;
    vtbl = SwingHit_vtable;
}
