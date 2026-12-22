/* matching device: -fforce-addr preserves the path and archive argument setup */
#include "common.h"

typedef struct {
    s32 state;
    s32 pad4;
    s32 id;
    u8 padC[4];
    char path[128];
    u8 data[0x2E0];
    _Bool active, flag;
    s32 volume;
    _Bool pending;
    s32 x, y;
    s32 start, end;
    _Bool file;
} Slot;
typedef struct { u8 pad[0x70]; void *archive; } Manager;

extern Manager D_00742C48;
extern u8 D_006354D0;
extern const char D_00713E08[], D_00713E18[];
s32 func_0010091C(void *, const char *);
s32 func_00100958(void *, s32, s32 *, s32 *);
s32 *func_00159C20(void);
s32 snprintf(char *, u32, const char *, ...);

s32 func_0035DABC(Slot *s, const char *name)
{
    if (s->state)
        return 0;
    if (name) {
#ifdef VERSION_SCPS_15096
        snprintf(s->path, 128, D_00713E08, (char *)func_00159C20(), name);
#else
        if (D_006354D0 && (name[0] != 'm' || name[1] != 'g')) {
            s32 sector, size;
            snprintf(s->path, 128, D_00713E08, name);
            s32 id = func_0010091C(D_00742C48.archive, s->path);
            if (id < 0)
                return 1;
            func_00100958(D_00742C48.archive, id, &sector, &size);
            s->start = sector << 11;
            s->end = s->start + size;
            s->file = 1;
        } else {
            snprintf(s->path, 128, D_00713E18, (char *)func_00159C20(), name);
            s->start = 0;
            s->end = 0;
            s->file = 0;
        }
#endif
        s->active = 0;
        s->volume = 100;
    }
    s->pending = 0;
    s->state = 4;
    s->x = 0;
    s->y = 0;
    s->id = -1;
    s->flag = 0;
    return 1;
}
