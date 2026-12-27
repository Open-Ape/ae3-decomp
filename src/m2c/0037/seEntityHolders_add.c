#include "common.h"
#include "m2c_macros.h"

/* push_back on the global deque of words at 0x007450B0: finish.cur is at 0x18, finish.last at 0x20. */
extern M2C_UNK D_007450B0;
void deque_pushBackAux_SeEntityHolder(void *deque, s32 *value);

/* Enters a sound holder in the list of all holders, which is updated in every picture. */
void seEntityHolders_add(s32 arg0) {
    void *list = &D_007450B0;
    if (M2C_FIELD(list, s32 **, 0x18) != M2C_FIELD(list, s32 **, 0x20) - 1) {
        if (M2C_FIELD(list, s32 **, 0x18) != NULL) {
            *M2C_FIELD(list, s32 **, 0x18) = arg0;
        }
        M2C_FIELD(list, s32 **, 0x18) = (s32 *) (M2C_FIELD(list, s32 **, 0x18) + 1);
    } else {
        deque_pushBackAux_SeEntityHolder(&D_007450B0, &arg0);
    }
}
