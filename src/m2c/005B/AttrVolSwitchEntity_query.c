#include "common.h"
#include "name_compare.h"

/* Gives out the part "MessagePipe", which is at 0x478 of the object; 0 for every other name.
 * Retail's pceqw / ppach $zero / nor compare is the EE builtins plus a C ~ on the low 64 bits. */

extern u128 D_006CFDB0; /* "enemy_manager" */
extern u128 D_00715990; /* "MessagePipe" */

void *AttrVolSwitchEntity_query(u8 *self, u128 name) {
    if (nameDifference(name, D_00715990) != 0) {
        return 0;
    }
    return self + 0x478;
}
