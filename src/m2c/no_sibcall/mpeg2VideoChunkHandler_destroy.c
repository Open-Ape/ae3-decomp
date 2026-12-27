#include "common.h"

typedef struct {
    void *vtbl;
} Object;

extern Object D_00741918;
extern u8 Mpeg2VideoChunkHandler_vtable[];
void DemoChunkHandler_destruct_base(Object *);

/* Takes the receiver for video data out of the ring of handlers when the program ends. */
void mpeg2VideoChunkHandler_destroy(void) {
    D_00741918.vtbl = Mpeg2VideoChunkHandler_vtable;
    DemoChunkHandler_destruct_base(&D_00741918);
}
