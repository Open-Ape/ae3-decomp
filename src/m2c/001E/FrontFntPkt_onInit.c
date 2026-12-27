#include "common.h"
#include "m2c_macros.h"

M2C_UNK FrontFntPkt_clear(s32 *);
s32 MemoryManager_allocate(M2C_UNK, M2C_UNK *, M2C_UNK *);
extern M2C_UNK D_006DB718;
extern M2C_UNK D_006DB738;

/* An entry of the text list is larger in the Japanese version. */
#ifdef VERSION_SCPS_15096
#define ENTRY_SIZE 0x40
#else
#define ENTRY_SIZE 0x34
#endif

/* Allocates room for the 1000 letters that a frame may show and empties the list; called when the text system is
 * created. */
void FrontFntPkt_onInit(s32 *arg0) {
    *arg0 = MemoryManager_allocate(1000 * ENTRY_SIZE, &D_006DB738, &D_006DB718);
    FrontFntPkt_clear(arg0);
}
