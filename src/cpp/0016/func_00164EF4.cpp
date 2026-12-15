#include "common.h"

struct Obj_00164EF4 {
    u8 pad0[0x128];
    s32 unk128;
};
struct Entry_00164EF4 {
    Obj_00164EF4 *obj;
    s32 unk4;
};
struct Table_00164EF4 {
    Entry_00164EF4 *entries;
};
struct Mgr_00164EF4 {
    Table_00164EF4 *table;
};
struct Lock_00164EF4 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void unlock();
};

extern "C" bool D_0063D575;
extern "C" bool D_0063D574;
extern "C" Lock_00164EF4 *D_0063D568;
extern "C" void func_0016D768(Lock_00164EF4 *);
extern "C" void func_00163FBC(Obj_00164EF4 *);

extern "C" void func_00164EF4(Mgr_00164EF4 *self, s32 id)
{
    if (!D_0063D575 && D_0063D574) {
        s32 i;
        func_0016D768(D_0063D568);
        for (i = 0; i < 0x80; i++) {
            Obj_00164EF4 *o = self->table->entries[i].obj;
            if (o != 0 && o->unk128 == id) {
                func_00163FBC(o);
            }
        }
        D_0063D568->unlock();
    }
}
