#include "common.h"

struct Key { s128 h; s128 v; };

extern "C" char D_006B3EF8[];
extern "C" char D_00713FC0[];
extern "C" char D_00713FC8[];
extern "C" s32 func_001EE308(void *self);
extern "C" s32 func_001EDFFC(void *self, char *name);
extern "C" Key Octaword_fromText(char *s);

struct Obj {
    void *vt;
    u8 pad4[0xC];
    Key key;
    s32 a30;
    bool b34;
    s32 a38;
};



extern "C" void func_0035F2D4(Obj *self)
{
    func_001EE308(self);
    self->vt = D_006B3EF8;
    func_001EDFFC(self, D_00713FC0);
    self->key = Octaword_fromText(D_00713FC8);
    self->b34 = false;
    self->a30 = 0;
    self->a38 = 100;
}
