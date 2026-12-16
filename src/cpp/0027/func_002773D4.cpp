#include "common.h"

struct Res_002773D4 {
    virtual void v0();
    virtual void Release() throw();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual f32 Value() throw();
};

struct Ref_002773D4 {
    Res_002773D4 *p;
    ~Ref_002773D4()
    {
        if (p) {
            p->Release();
        }
    }
};

struct Cell_002773D4 {
    s32 id;
    s32 x;
};
struct Row_002773D4 {
    Cell_002773D4 cells[9];
    s32 pad;
};
struct Obj_002773D4 {
    u8 pad0[0xFC];
    Row_002773D4 rows[1];
};

extern "C" {
void func_0025F5DC(Ref_002773D4 *out, s32 id) throw();
f32 func_002773D4(Obj_002773D4 *o, s32 col, s32 row);
}

f32 func_002773D4(Obj_002773D4 *o, s32 col, s32 row)
{
    s32 displacement = col * 8;
    /* matching device: keep the full cell offset in t7 */
    register u8 *e asm("t7") = (u8 *)o + row * 76 + displacement;
    __asm__("" : "+r"(e));
    s32 id = ((Obj_002773D4 *)e)->rows[0].cells[0].id;
    if (id < 0) {
        return 0.0f;
    }
    Ref_002773D4 r;
    func_0025F5DC(&r, id);
    return r.p->Value();
}
