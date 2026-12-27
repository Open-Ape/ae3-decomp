#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK list_deleteOfAttacker_HitTest(void *, int);

/* Ends all attacks that one object has started; used when the player changes the gadget and when the RC car goes away. */
void HitList_deleteOfAttacker(s32 *arg0, int arg1) {
    list_deleteOfAttacker_HitTest(*arg0, arg1);
}
