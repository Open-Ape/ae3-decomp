#include "common.h"

/* The timer, identifier and name lookup are inferred from the state and format calls. */
typedef struct Target Target;
typedef struct { u8 pad[0x3C]; const char *(*name)(Target *, s32); } Methods;
struct Target {
    Methods *vt;
    u8 gap[0x54];
    s32 id, unknown, state;
    u8 pad[8];
    f32 timer;
    u8 rest[8], busy;
};
typedef struct { u8 pad[0x10], key[0x24]; s32 mode; } Object;

extern const char D_006BA018[], D_006BA260[], D_006BA268[], D_006BA278[];
Target *entities_find_0020B130(void *);
s32 sprintf(char *, const char *, ...);

const char *func_0044F4D8(Object *p, char *buffer)
{
    if (!entities_find_0020B130(p->key))
        return D_006BA018;
    Target *target = entities_find_0020B130(p->key);
    switch (p->mode) {
    case 0: {
        s32 id = target->id;
        const char *name = target->vt->name(target, id);
        if (name)
            sprintf(buffer, D_006BA278, name, id);
        else
            sprintf(buffer, D_006BA260, id);
        break;
    }
    case 1: {
        s32 state = -1;
        if (!target->busy && !(target->timer > 0.0f))
            state = target->state;
        if (state == -1) {
            /* matching device: stage the fallback state in s0 before the format call. */
            register s32 id asm("s0") = target->state;
            sprintf(buffer, D_006BA268, id);
        } else {
            sprintf(buffer, D_006BA260, state);
        }
        break;
    }
    }
    return buffer;
}
