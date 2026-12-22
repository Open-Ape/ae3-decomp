#include "common.h"

extern s32 func_0010091C(void *, char *);
extern s32 func_00100958(s32, s32, s32 *, s32 *);

typedef struct {
    s32 fd;
    s32 pad[2];
    s32 base;
} S_001D92FC;

s32 func_001D92FC(S_001D92FC *s, char *arg1)
{
    s32 buf[2];
    s32 r = func_0010091C(s->fd, arg1);

    if (r < 0)
        return 0;
    if (func_00100958(s->fd, r, &buf[0], &buf[1]) != 0)
        return 0;
    return s->base + buf[0];
}
