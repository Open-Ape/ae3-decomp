#include "common.h"

typedef struct { u8 pad[0xA0]; u64 mask; } S;
s32 Sg2StreamVoice_getPosition(s32, s32);

/* Returns how far the playing of a channel has come within the stream's buffer, in bytes. */
s32 Sg2ExSt_getPlayPosition(S *p, s32 n) {
    u64 m = p->mask;
    u64 i;
    u64 one;
    for (i = 0, one = 1; i < 48; i++) {
        if (m & (one << (s32)i)) {
            if (--n < 0) {
                return Sg2StreamVoice_getPosition(i, n);
            }
        }
    }
    return 0;
}
