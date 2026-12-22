#include "common.h"

typedef struct Part {
    u8 pad[0x148];
    void *body;
} Part;

typedef struct Actor {
    u8 pad[8];
    Part *part;
} Actor;

extern Actor *func_00344D90(void *);
extern s32 func_00351498(void *, s32, const char *);
extern const char D_00711430[];
extern const char D_00711438[];

s32 func_0034378C(void *owner)
{
    s32 r = 0;
    void *body = func_00344D90(owner)->part->body;

    if (func_00351498(body, 9, D_00711430) || func_00351498(body, 9, D_00711438))
        r = 1;
    return r;
}
