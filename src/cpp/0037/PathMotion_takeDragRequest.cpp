#include "common.h"

struct UnkHolder0037FF6C {
    u8 *unk0;
};

extern "C" u8 RequestFlag_take(void* arg);

/* True once after somebody asked for a drag; the waiting state of DragTrip looks at it. */
extern "C" s32 PathMotion_takeDragRequest(UnkHolder0037FF6C* h)
{
    return RequestFlag_take(h->unk0 + 0x124);
}
