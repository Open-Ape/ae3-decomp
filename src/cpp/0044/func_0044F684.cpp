#include "common.h"

struct Name { u128 a, b; };

struct Obj_0044F684 {
    u8 pad0[0x10];
    Name name;
    s32 i30;
    s32 i34;
};

extern "C" char D_006BA018[];
extern "C" char D_006BA280[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void *entities_find_0020B130(Name *);
extern "C" f32 func_001044B8(void *, s32);

extern "C" char *func_0044F684(Obj_0044F684 *self, char *buf)
{
    if (entities_find_0020B130(&self->name) == 0) {
        return D_006BA018;
    }
    sprintf(buf, D_006BA280, func_001044B8(entities_find_0020B130(&self->name), self->i34));
    return buf;
}
