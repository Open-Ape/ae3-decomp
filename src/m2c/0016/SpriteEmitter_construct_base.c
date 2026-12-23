#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00161F08(s8 **, s32, void *);
extern s8 SpriteEmitter_vtable;
extern M2C_UNK D_006CE060;

void SpriteEmitter_construct_base(s8 **arg0, s32 arg1) {
    func_00161F08(arg0, arg1, &D_006CE060);
    *arg0 = &SpriteEmitter_vtable;
    func_0016C97C((u8 *)arg0 + 0x380);
}
