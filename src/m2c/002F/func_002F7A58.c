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

typedef struct {
    void *vt;
    u8 pad4[0x2D30 - 4];
    s8 f2D30;
    u8 pad2D31[7];
    s32 a2D38[4];
    s8 f2D48;
    s8 f2D49;
    u8 pad2D4A[2];
    s32 f2D4C;
    u8 pad2D50[0x2D5C - 0x2D50];
    s32 a2D5C[4];
    s32 f2D6C;
    s32 f2D70;
    s32 f2D74;
    s32 f2D78;
} Obj2F7A58;

void func_002F7A58(Obj2F7A58 *arg0) {
    s32 i;

    func_002EB4F0(arg0);
    arg0->vt = &D_006B09B0;
    arg0->f2D48 = 0;
    arg0->f2D49 = 0;
    for (i = 0; i < 4; i++) {
        arg0->a2D38[i] = 0;
        arg0->a2D5C[i] = 0;
    }
    arg0->f2D30 = 1;
    arg0->f2D6C = 0;
    arg0->f2D74 = 0;
    arg0->f2D70 = 0;
    arg0->f2D78 = 0;
    arg0->f2D4C = 0;
}
