#include "common.h"

typedef struct {
    s32 state;
    s32 reserved, flags;
    u8 pad[0x94];
    u64 mask;
} Stream;

s32 Sg2ExSt_stop(Stream *);
s32 Sg2StreamVoice_close(s32);
extern s32 D_00746EF0[];
s32 (*D_0072C610)(void *, s32, s32, s32);

s32 Sg2ExSt_close(Stream *p)
{
    s32 result = -1;
    u64 i;
    s32 *flag;
    if (p->state >= 16)
        Sg2ExSt_stop(p);
    p->state = 0;
    flag = D_00746EF0;
    for (i = 0; i < 48; i++, flag++) {
        if (p->mask & (1ULL << (s32)i)) {
            Sg2StreamVoice_close((s32)i);
            result = 0;
            *flag = 1;
        }
    }
    if (!(p->flags & 2))
        D_0072C610(p, 4, 0, 0);
    return result;
}
