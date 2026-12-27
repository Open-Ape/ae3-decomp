/* Debug-draw: stamp the draw options into a freshly built primitive and advance the list cursor. */
#include "common.h"

struct Opt {
    bool a;
    bool b;
};

struct Flags {
    bool b0;
    bool b1;
    bool b2;
    Flags(bool x, bool y) : b0(x), b1(y), b2(0) {}
};

struct Prim {
    virtual u8 *draw(u8 *pkt);
    virtual void v1();
    virtual s32 alive();
    virtual s32 size();
    Flags flags;
};

extern "C" {
extern Prim *D_00649390;
extern Prim *D_00649394;
extern u8 D_0073BD04;
void DbgDrawState_add(const Opt *o, Prim *p);
}

void DbgDrawState_add(const Opt *o, Prim *p)
{
    Prim **cur = &D_00649394;
    p->flags = Flags(o->a, o->b);
    p->v1();
    Prim *n = (Prim *)((u8 *)p + p->size());
    *cur = n;
    if ((u8 *)D_00649390 + 0x3E00 < (u8 *)n) {
        *cur = p;
        if (!D_0073BD04) {
            D_0073BD04 = 1;
        }
    }
}
