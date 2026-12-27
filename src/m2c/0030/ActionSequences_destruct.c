#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
void MemoryPool_destruct();
M2C_UNK operator_delete();
M2C_UNK ActionSequenceReader_destruct();
void ActionSequenceMap_destruct();

/* Frees the path sequences of the stage with their names, links and map, when the player leaves the area. */
void ActionSequences_destruct(u8 **arg0) {
    u8 *s1;
    void *s0;

    s1 = *arg0;
    if (s1 != NULL) {
        s0 = *(void **)s1;
        if (s0 != NULL) {
            ActionSequenceReader_destruct(s0);
            operator_delete(s0);
        }
        operator_delete(*(void **)(s1 + 0x14));
        operator_delete(*(void **)(s1 + 0x18));
        ActionSequenceMap_destruct(s1 + 0x1C);
        MemoryPool_destruct(s1 + 4);
        operator_delete(s1);
    }
}
