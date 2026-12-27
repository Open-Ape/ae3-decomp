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

/* Prepares an ape steered by a controller for Ape Fist: controller rumble allowed, no stick pushed, command timers at
 * zero. */
void ApeFistPlayer_construct(void *arg0) {
    s32 i;
    u8 *p;

    ApeFistChar_construct_base(arg0);
    M2C_FIELD(arg0, s8 *, 0x2D48) = 0;
    M2C_FIELD(arg0, s8 *, 0x2D49) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ApeFistPlayer_vtable;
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
