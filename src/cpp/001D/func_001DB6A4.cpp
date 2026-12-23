#include "common.h"

struct Dev {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual s32 v14(s32 id);
    virtual s32 getResult(s32 id, s32 *out);
    s32 type;
};

struct Mgr {
    s32 pad0;
    Dev *a;
    Dev *b;
};

extern "C" Dev *func_001DA1D4(Mgr *);

extern "C" u8 func_001DB6A4(Mgr *self, s32 id, s32 *out)
{
    u8 r;
    if (id & 0x60000000) {
        u8 isB = (id >> 29) & 1;
        if (isB) {
            r = self->b->getResult(id & 0x9FFFFFFF, out);
            if (self->b->type == 6) {
                *out |= 0x20000000;
            }
            return r;
        }
        u8 isA = (id >> 30) & 1;
        if (isA) {
            return self->a->getResult(id & 0x9FFFFFFF, out);
        }
    }
    return func_001DA1D4(self)->getResult(id, out);
}
