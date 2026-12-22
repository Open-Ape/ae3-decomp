#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_0028A31C())(M2C_UNK **);           /* extern */
M2C_UNK (***func_0049D1F0(M2C_UNK (***arg0)(M2C_UNK), M2C_UNK (***arg1)(M2C_UNK **)))(M2C_UNK); /* static */
extern M2C_UNK (**D_0063D5B0)(M2C_UNK *);
extern M2C_UNK (*D_0063D690)(M2C_UNK **);
extern M2C_UNK (*D_006A5CA0)(M2C_UNK **);
extern M2C_UNK (*D_006A5CD8)(M2C_UNK **);
extern M2C_UNK (*D_006A5D10)(M2C_UNK **);
extern M2C_UNK (*D_006A5D38)(M2C_UNK **);
extern M2C_UNK (*D_006A5D98)(M2C_UNK **);
extern M2C_UNK (*D_006A5E90)(M2C_UNK **);
extern M2C_UNK (*D_006A5EC8)(M2C_UNK **);
extern M2C_UNK (*D_006A6018)(M2C_UNK **);
extern M2C_UNK (*D_006A6030)(M2C_UNK **);

s32 func_0049F894(void *arg0, s32 arg1) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x50; i++) {
        if (((s32 *)((u8 *)arg0 + 0x124))[i] == arg1) {
            return i;
        }
    }
    for (j = 0; j < 0x50; j++) {
        if (M2C_FIELD(arg0, s32 *, 0x124) == 0) {
            M2C_FIELD(arg0, s32 *, 0x124) = arg1;
            return j;
        }
        arg0 = (u8 *)arg0 + 4;
    }
    return 0;
}
