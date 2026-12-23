#include "common.h"

s32 isceSifSendCmd(u32 cid, void *packet, s32 size, void *src, void *dest, s32 size2);

u64 _alarm_bind(s32 id, u64 t0, u64 t1, void *arg) {
    if (isceSifSendCmd(0x80000008, arg, 0x40, 0, 0, 0) != 0) return 0;
    return 0x800;
}
