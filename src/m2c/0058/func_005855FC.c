#include "common.h"

typedef struct {
    s32 id;
    f32 value;
    s32 kind;
} Request;

s32 func_0033F41C(void *, Request *);

typedef struct Global Global;
typedef struct {
    u8 pad[0x30];
    void (*reset)(Global *, s32);
} GlobalVtbl;
struct Global {
    GlobalVtbl *vt;
    u8 pad[0x11C];
    _Bool busy;
};

extern Global *D_0069712C;

typedef struct {
    u8 pad[0x20];
    void *body;
    u8 pad24[0x34];
    s32 count;
} Object;

s32 func_005855FC(Object *self)
{
    void *body = self->body;
    Request r;
    if (--self->count == 0) {
        Global *g = D_0069712C;
        GlobalVtbl *vt = g->vt;
        g->busy = 0;
        vt->reset(g, 1);
    }
    r.id = 0x3D;
    r.value = 36.0f;
    r.kind = 8;
    return func_0033F41C(body, &r);
}


