#include "common.h"
#include "m2c_macros.h"

M2C_UNK DemoChunkHandler_construct_base(M2C_UNK **);
struct Name;
M2C_UNK atexit(void (*)());
void mpeg2VideoChunkHandler_destroy();
extern M2C_UNK Mpeg2VideoChunkHandler_vtable;
extern s8 D_00741910;
extern M2C_UNK *D_00741918;

/* The single receiver for the video data of films; it is made at the first request. */
M2C_UNK **mpeg2VideoChunkHandler_get(void) {
    if (D_00741910 == 0) {
        DemoChunkHandler_construct_base(&D_00741918);
        D_00741918 = &Mpeg2VideoChunkHandler_vtable;
        D_00741910 = 1;
        atexit(mpeg2VideoChunkHandler_destroy);
    }
    return &D_00741918;
}
