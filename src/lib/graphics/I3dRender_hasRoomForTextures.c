#include "common.h"

typedef struct Res {
    s32 x0;
    s32 x4;
    u32 size; /* 0x8 */
    s32 xC;
} Res;

typedef struct Entry {
    s32 x0;
    Res *a; /* 0x4 */
    Res *b; /* 0x8 */
    s32 xC;
} Entry;

typedef struct Ctx {
    u8 pad0[0x1C];
    Entry *entries; /* 0x1C */
    u32 count;      /* 0x20 */
    u8 pad24[0x709C - 0x24];
    u32 limit;      /* 0x709C */
} Ctx;

typedef struct Obj {
    u8 pad0[0x14];
    s32 *used;  /* 0x14 */
    u8 pad18[0x24 - 0x18];
    u32 *ids;   /* 0x24 */
    u32 n;      /* 0x28 */
} Obj;

s32 I3dRender_hasRoomForTextures(Ctx *ctx, Obj *obj)
{
    u32 *ids = obj->ids;
    u32 n = obj->n;
    s32 ok = 1;
    u32 i;
    u32 total = 0;

    for (i = 0; i < n; i++) {
        if (obj->used[i] != 0) {
            u32 id = ids[i];
            if (id < ctx->count) {
                Entry *e = &ctx->entries[id];
                Res *a = e->a;
                Res *b = e->b;
                if (a != NULL) {
                    if (a->xC == 0 && a->x0 == 0) {
                        ok = 0;
                    }
                    total += a->size;
                }
                if (b != NULL) {
                    if (b->xC == 0 && b->x0 == 0) {
                        ok = 0;
                    }
                    total += b->size;
                }
            }
        }
    }
    if (ok) {
        total = 0;
    }
    return total <= ctx->limit;
}
