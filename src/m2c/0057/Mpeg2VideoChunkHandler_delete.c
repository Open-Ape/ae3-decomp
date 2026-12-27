#include "common.h"
#include "m2c_macros.h"

M2C_UNK DemoChunkHandler_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Mpeg2VideoChunkHandler_vtable;

/* Takes the receiver for video data out of the ring of handlers and frees it. */
void Mpeg2VideoChunkHandler_delete(M2C_UNK **arg0) {
    *arg0 = &Mpeg2VideoChunkHandler_vtable;
    DemoChunkHandler_destruct_base(arg0);
    operator_delete(arg0);
}
