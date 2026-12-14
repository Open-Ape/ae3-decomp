// Constructor of the class with vtable D_006B3BE0: runs the base-class constructor func_0035179C with its source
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
extern char D_006B3BE0[];
void func_0035179C(void *, s32, s64, void *, f32, s32, s32) throw();
}

struct C_006B3BD8 {
    void *vtbl;
    u8 pad4[0x5C];
    Source_00353AB4 *source;
    C_006B3BD8(s32 a, Source_00353AB4 *src, void *c);
};

C_006B3BD8::C_006B3BD8(s32 a, Source_00353AB4 *src, void *c)
{
    s32 w = src->size->w;
    func_0035179C(this, a, src->id, c, src->time, w, src->size->h);
    source = src;
    vtbl = D_006B3BE0;
}
