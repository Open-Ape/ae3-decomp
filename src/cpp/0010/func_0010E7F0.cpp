#include "common.h"

struct Ent_0010E7F0 {
    u8 pad0[0xFC];
    void *unkFC;
};
struct Obj_0010E7F0 {
    u8 pad0[0x1C];
    Ent_0010E7F0 *unk1C;
    u8 pad20[0x1C4 - 0x20];
    bool unk1C4;
    u8 pad1C5[0x1E0 - 0x1C5];
    s32 unk1E0;
};

extern "C" s32 func_0023CAA4(void *, s32);
extern "C" f32 func_0023CAE8(void *, s32);
extern "C" s32 func_0010ECFC(Obj_0010E7F0 *, const char *);

extern "C" bool func_0010E7F0(Obj_0010E7F0 *self, const char *name)
{
    if (self->unk1C4) {
        if (name == 0) {
            return true;
        }
        void *t = self->unk1C->unkFC;
        if ((f32)func_0023CAA4(t, 0) != 0.0f || func_0023CAE8(t, 0) == 0.0f) {
            s32 cur = self->unk1E0;
            if (func_0010ECFC(self, name) == cur) {
                return true;
            }
        }
    }
    return false;
}
