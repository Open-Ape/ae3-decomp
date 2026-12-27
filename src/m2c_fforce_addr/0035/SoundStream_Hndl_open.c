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
extern u8 language_isEuropean;
extern const char D_00713E08[], D_00713E18[];
s32 vfi_openFile(void *, const char *);
s32 vfi_getFilePosition(void *, s32, s32 *, s32 *);
s32 *language_getCode(void);
s32 snprintf(char *, u32, const char *, ...);

/* Sets a free stream to a file of music or speech; without a name it takes the same file again, for a loop. */
s32 SoundStream_Hndl_open(Slot *s, const char *name)
{
    if (s->state)
        return 0;
    if (name) {
#ifdef VERSION_SCPS_15096
        snprintf(s->path, 128, D_00713E08, (char *)language_getCode(), name);
#else
        if (language_isEuropean && (name[0] != 'm' || name[1] != 'g')) {
            s32 sector, size;
            snprintf(s->path, 128, D_00713E08, name);
            s32 id = vfi_openFile(D_00742C48.archive, s->path);
            if (id < 0)
                return 1;
            vfi_getFilePosition(D_00742C48.archive, id, &sector, &size);
            s->start = sector << 11;
            s->end = s->start + size;
            s->file = 1;
        } else {
            snprintf(s->path, 128, D_00713E18, (char *)language_getCode(), name);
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
