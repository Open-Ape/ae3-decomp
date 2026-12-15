#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *_Znwj(size_t n) throw();
void *func_003705AC(void) throw();
void func_001EF084(void *self, void *name) throw();
void func_00626F40(void *self) throw();
void *func_001EF4CC(void *owner, void *obj) throw();
void *func_003704E8(void *) throw();
void func_001EF664(void *, void *) throw();
extern u8 D_006AD780[];
extern u8 D_006AD748[];
extern u8 D_006DC4E0[];
}

struct Member_001F107C {
    s32 v;
};
struct Root_001F107C {
    void *vtbl;
    u8 pad4[0x14 - 0x4];
    Root_001F107C() { func_001EF084(this, func_003705AC()); }
};
struct Base_001F107C : Root_001F107C {
    Member_001F107C m14;
    Base_001F107C() { vtbl = D_006AD780; func_00626F40(&m14); }
};
struct Obj_001F107C : Base_001F107C {
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    Member_001F107C m28;
    static void *operator new(size_t n) { return _Znwj(n); }
    Obj_001F107C() { vtbl = D_006AD748; unk18 = 0; unk1C = 0; unk20 = 100; unk24 = 100; func_00626F40(&m28); }
};
struct Owner_001F107C {
    u8 pad0[0x2C];
    void *unk2C;
};

extern "C" void func_001F107C(Owner_001F107C *self)
{
    void *r = func_001EF4CC(self, new Obj_001F107C);
    self->unk2C = r;
    func_001EF664(func_003704E8(r), D_006DC4E0);
    __asm__ volatile(""); /* matching device: no tail call */
}
