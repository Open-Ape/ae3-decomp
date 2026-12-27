#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*ApeFistChar_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistGameMain_vtable)(M2C_UNK **);
extern M2C_UNK ApeFistPlayer_vtable;
extern M2C_UNK (*ApeFistOption_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistInst_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistTitle_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowGame_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowRecord_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowRanking_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowSelect_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowVs_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeThrowTitle_vtable)(M2C_UNK **);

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

/* Prepares an ape steered by a controller for Ape Fist: controller rumble allowed, no stick pushed, command timers at
 * zero. Copy for derived classes. */
void ApeFistPlayer_construct_base(Obj2F7A58 *arg0) {
    s32 i;

    ApeFistChar_construct_base(arg0);
    arg0->vt = &ApeFistPlayer_vtable;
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
