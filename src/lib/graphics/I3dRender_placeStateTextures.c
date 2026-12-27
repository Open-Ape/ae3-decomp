#include "common.h"

typedef struct Res Res;

typedef struct Entry {
    s32 x0;
    Res *a; /* 0x4 */
    Res *b; /* 0x8 */
    s32 xC;
} Entry;

typedef struct Obj Obj;

typedef struct Ctx {
    u8 pad0[0x1C];
    Entry *entries; /* 0x1C */
    u32 count;      /* 0x20 */
    u8 pad24[0x70A4 - 0x24];
    Obj *head;      /* 0x70A4 */
} Ctx;

struct Obj {
    u8 pad0[0x14];
    s32 *used;  /* 0x14 */
    u8 pad18[0x1C - 0x18];
    Obj *next;  /* 0x1C */
    u8 pad20[0x24 - 0x20];
    u32 *ids;   /* 0x24 */
    u32 n;      /* 0x28 */
};

s32 I3dRender_placeTexture(Ctx *ctx, Res *res);

s32 I3dRender_placeStateTextures(Ctx *ctx, Obj *obj)
{
    u32 *ids = obj->ids;
    u32 n = obj->n;
    u32 i;

    for (i = 0; i < n; i++) {
        if (obj->used[i] != 0) {
            u32 id = ids[i];
            if (id < ctx->count) {
                Entry *e = &ctx->entries[id];
                Res *a = e->a;
                Res *b = e->b;
                if (a != NULL) {
                    I3dRender_placeTexture(ctx, a);
                }
                if (b != NULL) {
                    I3dRender_placeTexture(ctx, b);
                }
            }
        }
    }
    obj->next = ctx->head;
    ctx->head = obj;
    return 0;
}
