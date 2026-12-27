#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s32 D_00693A4C;
typedef struct { u8 pad[0x20]; u16 unk20; u8 pad2[0xE]; } S41740;
extern S41740 D_00741740[];

/* Gives a weapon slot of a new player its full ammunition; without limit if the reward for endless ammunition is
 * switched on. */
void MGSPlayerSlot_init(void *arg0, s32 arg1) {
    u16 temp_t6;

    M2C_FIELD(arg0, u16 *, 2) = D_00741740[arg1].unk20;
    if (D_00693A4C & 2) {
        M2C_FIELD(arg0, u16 *, 2) = -1;
    }
    temp_t6 = M2C_FIELD(arg0, u16 *, 2);
    if ((s16) temp_t6 > 0) {
        M2C_FIELD(arg0, u16 *, 0) = temp_t6;
    } else {
        M2C_FIELD(arg0, u16 *, 0) = 0;
    }
    M2C_FIELD(arg0, s8 *, 4) = 0;
    return;
}
