#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK DemoChunkHandlerLink_destruct();
M2C_UNK DemoChunkHandlerRing_remove();
extern M2C_UNK *DemoChunkHandler_vtable;
extern M2C_UNK DemoChunkHandlerRing_vtable;
extern s8 D_0072D3A0;
typedef struct { void *vt; s32 x; } S72D448;
extern S72D448 D_0072D448;

/* Takes a handler out of the ring of all handlers and frees it. */
void DemoChunkHandler_delete(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    *arg0 = &DemoChunkHandler_vtable;
    var_s0 = arg0;
    if (D_0072D3A0 != 0) {
        goto block_2;
    }
    D_0072D448.vt = &DemoChunkHandlerRing_vtable;
    D_0072D448.x = 0;
    D_0072D3A0 = 1;
block_2:
    DemoChunkHandlerRing_remove(&D_0072D448, arg0);
    DemoChunkHandlerLink_destruct((u8 *)var_s0 + 4);
    operator_delete(var_s0);
    return;
}
