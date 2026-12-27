#include "common.h"

struct Key { s128 h; s128 v; };

extern "C" char StreamTagHandler_vtable[];
extern "C" char D_00713FC0[];
extern "C" char D_00713FC8[];
extern "C" s32 TagHandler_construct_base(void *self);
extern "C" s32 TagHandler_setTag(void *self, char *name);
extern "C" Key Octaword_fromText(char *s);

struct Obj {
    void *vt;
    u8 pad4[0xC];
    Key key;
    s32 a30;
    bool b34;
    s32 a38;
};



/* Makes the handler for the tag stream; the copy of the constructor for derived classes, never called. */
extern "C" void StreamTagHandler_construct_base(Obj *self)
{
    TagHandler_construct_base(self);
    self->vt = StreamTagHandler_vtable;
    TagHandler_setTag(self, D_00713FC0);
    self->key = Octaword_fromText(D_00713FC8);
    self->b34 = false;
    self->a30 = 0;
    self->a38 = 100;
}
