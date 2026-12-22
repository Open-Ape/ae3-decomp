#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025B550();                            /* extern */
extern M2C_UNK (*D_006B0970)(M2C_UNK **);
extern M2C_UNK (*D_006B09A0)(M2C_UNK **);
extern M2C_UNK (*D_006B09C8)(M2C_UNK **);
extern M2C_UNK (*D_006B09D8)(M2C_UNK **);
extern M2C_UNK (*D_006B09E8)(M2C_UNK **);
extern M2C_UNK (*D_006B0AA0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AB0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AC0)(M2C_UNK **);
extern M2C_UNK (*D_006B0AD0)(M2C_UNK **);
extern M2C_UNK (*D_006B0B00)(M2C_UNK **);
extern M2C_UNK (*D_006B0B10)(M2C_UNK **);

typedef struct {
    void *vt;
    u8 pad4[0x250 - 4];
    s32 f250;
    u8 pad254[0x298 - 0x254];
    s16 f298;
    s16 f29A;
    u8 pad29C[0x2BC - 0x29C];
    s32 f2BC;
    s32 f2C0;
} Obj2EB538;

void func_002EB538(Obj2EB538 *arg0) {
    func_0025B550(arg0);
    arg0->vt = &D_006B0970;
    arg0->f250 = 0;
    arg0->f298 = -1;
    arg0->f29A = -1;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
}
