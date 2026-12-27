#include "common.h"

typedef struct Item {
    u8 pad0[0xC];
    void *xC;
    u8 pad10[0x20 - 0x10];
    f32 x20;
    u8 pad24[0x2C - 0x24];
    s32 x2C;
} Item;

typedef struct Node {
    s32 x0;
    struct Node *next; /* 0x4 */
    Item *item;        /* 0x8 */
} Node;

typedef struct Sub {
    s32 x0;
    s32 x4;
} Sub;

typedef struct Ctx {
    s32 x0;
    s32 x4;
    s32 x8;
    Sub *xC;
    u32 x10;
    u8 pad14[0x814 - 0x14];
    s32 work;
} Ctx;

Node *DrawQueue_sortByKey(s32 a, s32 b, s32 c, u32 d);
s32 I3dRender_hasRoomForTextures(u8 *work, Item *item);
s32 I3dRender_placeStateTextures(u8 *work, Item *item);
s32 I3dRender_linkState(u8 *work, Item *item);
s32 GsStateEntry_clearTexturePackets(Item *item);
s32 DrawQueue_splice(void *a, void *b);

s32 RenderContext_linkStates(Ctx *ctx)
{
    u8 *work = (u8 *)ctx->work;
    Node *list;
    Item *first;
    Item *cur;
    f32 key;
    s32 key2;

    ctx->xC->x4 = 0;
    if (ctx->x10 != 0) {
        list = DrawQueue_sortByKey(ctx->x4, 1, 0, ctx->x10);
        do {
            first = list->item;
            key = first->x20;
            key2 = first->x2C;
            cur = first;
            do {
                if (!I3dRender_hasRoomForTextures(work, cur)) {
                    if (first == cur) {
                        *(s32 *)(work + 0x70B4) = 1;
                        GsStateEntry_clearTexturePackets(first);
                    } else {
                        I3dRender_linkState(work, first);
                        first = cur;
                        continue;
                    }
                } else {
                    I3dRender_placeStateTextures(work, cur);
                }
                if (first != cur) {
                    DrawQueue_splice(first->xC, cur->xC);
                }
                list = list->next;
                if (list == NULL) {
                    break;
                }
                cur = list->item;
            } while (key == cur->x20 && key2 == cur->x2C);
            I3dRender_linkState(work, first);
        } while (list != NULL);
    }
    return 0;
}
