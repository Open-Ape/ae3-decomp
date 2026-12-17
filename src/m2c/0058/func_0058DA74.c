#include "common.h"
#include "m2c_macros.h"
/* matching device: EQ128 checks all four words of the name with EE packed operations. */
#include "mmi.h"

s32 func_00325F08(void *);
s32 func_003287B4(void *);
s32 func_0032894C(void *);
s32 func_00328AD4(void *);
s32 func_00328BD8(void *);
s32 func_00328EFC(void *);
s32 func_00343800(void *);
s32 func_00344C58(void *);
s32 func_00344CAC(void *);
s32 func_00344CF4(void *);
extern s128 D_0070B710;
extern s128 D_0070B750;
extern s128 D_0070B990;

s32 func_0058DA74(void *arg0)
{
    s32 result;
    s32 canUpdate;
    void *state;
    void *owner;
    void *object;

    result = 0;
    owner = M2C_FIELD(arg0, void **, 0x20);
    object = M2C_FIELD(arg0, void **, 0x24);
    if (!(M2C_FIELD(owner, s32 *, 0x48C) & 0x1000)) {
        if (func_00325F08(M2C_FIELD(arg0, void **, 0x38))) {
            if (!func_00343800(owner) ||
                (func_00343800(owner) && !M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), u8 *, 0x81))) {
                result = func_00328EFC(M2C_FIELD(arg0, void **, 0x38));
            }
        } else {
            state = M2C_FIELD(arg0, void **, 0x38);
            canUpdate = 0;
            if (M2C_FIELD(state, s32 *, 0x54) >= 4) {
                canUpdate = M2C_FIELD(M2C_FIELD(state, void **, 4), s32 *, 0x84C) == 0;
            }
            if (canUpdate & 0xFF) {
                result = func_003287B4(state);
            } else if ((func_00344C58(owner) != 0) && !EQ128(M2C_FIELD(object, s128 *, 0x10), D_0070B990)) {
                result = func_0032894C(M2C_FIELD(arg0, void **, 0x38));
            } else if ((func_00344CF4(owner) != 0) && !EQ128(M2C_FIELD(object, s128 *, 0x10), D_0070B750)) {
                result = func_00328BD8(M2C_FIELD(arg0, void **, 0x38));
            } else if (func_00344CAC(owner) && !EQ128(M2C_FIELD(object, s128 *, 0x10), D_0070B710)) {
                result = func_00328AD4(M2C_FIELD(arg0, void **, 0x38));
            }
        }
    }
    return result;
}
