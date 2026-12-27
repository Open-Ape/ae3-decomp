#include "common.h"

typedef struct Part {
    u8 pad[0x148];
    void *body;
} Part;

typedef struct Actor {
    u8 pad[8];
    Part *part;
} Actor;

extern Actor *PlayerBody_getMotion(void *);
extern s32 playerFile_hasPart(void *, s32, const char *);
extern const char D_00711430[];
extern const char D_00711438[];

s32 PlayerBody_playsIdleMotion(void *owner)
{
    s32 r = 0;
    void *body = PlayerBody_getMotion(owner)->part->body;

    if (playerFile_hasPart(body, 9, D_00711430) || playerFile_hasPart(body, 9, D_00711438))
        r = 1;
    return r;
}
