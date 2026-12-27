#include "common.h"
#include "m2c_macros.h"

M2C_UNK TaskList_construct_base();
extern M2C_UNK (*ApeFistChar_vtable)(M2C_UNK **);
extern M2C_UNK (*ApeFistGameMain_vtable)(M2C_UNK **);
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
    u8 pad4[0x250 - 4];
    s32 f250;
    u8 pad254[0x298 - 0x254];
    s16 f298;
    s16 f29A;
    u8 pad29C[0x2BC - 0x29C];
    s32 f2BC;
    s32 f2C0;
} Obj2EB538;

/* Prepares an Ape Fist fighter without model, lamp effect, character values and arena; nobody calls this copy, since
 * only players and computer fighters are made. */
void ApeFistChar_construct(Obj2EB538 *arg0) {
    TaskList_construct_base(arg0);
    arg0->vt = &ApeFistChar_vtable;
    arg0->f250 = 0;
    arg0->f298 = -1;
    arg0->f29A = -1;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
}
