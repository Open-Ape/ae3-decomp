#include "common.h"

struct Reader {
    s32 prefix[3];
    char *start, *cursor;
};
s32 func_0017831C(s32, u8 *);
s32 strncmp(const char *, const char *, u32);
extern const char *D_006A6658[];

s32 func_00178354(struct Reader *self)
{
    char *p = self->cursor;
    s32 i, n;
    if (!*p)
        p = self->cursor = self->start;
    n = func_0017831C((s32)self, (u8 *)self->cursor);
    self->cursor += n;
    for (i = 0; i < 5; ++i) {
        if (strncmp(p, D_006A6658[i], n) == 0) {
            switch (i) {
            case 0: return 0;
            case 1: return 1;
            case 2: return 2;
            case 3: return 3;
            case 4: return 4;
            }
        }
    }
    return -1;
}
