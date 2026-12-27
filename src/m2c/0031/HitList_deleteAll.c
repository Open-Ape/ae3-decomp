#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK list_deleteAll_HitTest(M2C_UNK **);

/* Ends all running attacks of the player at once, for example when a gadget is put away or an attack is over. */
void HitList_deleteAll(M2C_UNK ***arg0) {
    list_deleteAll_HitTest(*arg0);
}
