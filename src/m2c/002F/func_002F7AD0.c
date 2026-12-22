#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_006B0970)(M2C_UNK **);
extern M2C_UNK (*D_006B09A0)(M2C_UNK **);
extern M2C_UNK D_006B09B0;
extern M2C_UNK (*D_006B09C8)(M2C_UNK **);
extern M2C_UNK (*D_006B09D8)(M2C_UNK **);
extern M2C_UNK (*D_006B09E8)(M2C_UNK **);
extern M2C_UNK (*D_006B0AA0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AB0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AC0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AD0)(M2C_UNK **);
extern M2C_UNK (*D_006B0B00)(M2C_UNK **);
extern M2C_UNK (*D_006B0B10)(M2C_UNK **);

void func_002F7AD0(void *arg0) {
    s32 i;
    u8 *p;

    func_002EB4F0(arg0);
    M2C_FIELD(arg0, s8 *, 0x2D48) = 0;
    M2C_FIELD(arg0, s8 *, 0x2D49) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B09B0;
    p = arg0;
    for (i = 3; i >= 0; i--) {
        M2C_FIELD(p, s32 *, 0x2D38) = 0;
        M2C_FIELD(p, s32 *, 0x2D5C) = 0;
        p += 4;
    }
    M2C_FIELD(arg0, s8 *, 0x2D30) = 1;
    M2C_FIELD(arg0, s32 *, 0x2D6C) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D74) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D70) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D78) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D4C) = 0;
}
