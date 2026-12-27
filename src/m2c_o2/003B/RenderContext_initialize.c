#include "common.h"

typedef struct {
    s32 a[6];
} Tmp6;

typedef struct {
    u64 a;
    u64 b;
} Pair64;

typedef struct Node {
    u8 pad0[0xC];
    struct Node *unkC;
} Node;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 tblA[256];
    s32 tblB[256];
    s32 unk814;
    Node *unk818;
    s32 unk81C;
    s32 unk820;
    Node *unk824;
    Node *unk828;
    s32 unk82C;
    s32 unk830;
    s32 unk834;
    Pair64 unk838[0x62];
} Obj;

extern s32 I3dRender_createDrawQueue(s32, s32, s32, s32);
extern s32 DrawQueue_clearList(Obj *);
extern s32 DrawQueue_addCallback(s32, s32, void *, Obj *, s32);
extern s32 GsState_construct(Tmp6 *);
extern Node *RenderContext_getState(Obj *, Tmp6 *);
extern s32 RenderContext_linkStates();

/* Sets up a new drawing context: no camera, lights or fog, empty tables, and a first drawing state without textures
 * that is selected. */
s32 RenderContext_initialize(Obj *obj, s32 arg1) {
    s32 h;
    u32 i;
    Tmp6 tmp;
    Node *n;

    h = I3dRender_createDrawQueue(arg1, 1, 1, 0);
    DrawQueue_clearList(obj);
    obj->unk10 = 0;
    for (i = 0; i < 256; i++) {
        obj->tblA[i] = 0;
    }
    for (i = 0; i < 256; i++) {
        obj->tblB[i] = 0;
    }
    obj->unk814 = arg1;
    obj->unk81C = h;
    obj->unk820 = 0;
    obj->unk828 = 0;
    obj->unk82C = 0;
    obj->unk830 = 0;
    obj->unk834 = 0;
    for (i = 0; i < 0x62; i++) {
        obj->unk838[i].a = 0;
        obj->unk838[i].b = 0;
    }
    DrawQueue_addCallback(h, 1, RenderContext_linkStates, obj, 0);
    GsState_construct(&tmp);
    tmp.a[0] = 0;
    tmp.a[1] = 0;
    tmp.a[2] = 0;
    tmp.a[3] = 0;
    tmp.a[4] = 0;
    tmp.a[5] = 0;
    n = RenderContext_getState(obj, &tmp);
    obj->unk824 = n;
    obj->unk828 = n;
    obj->unk818 = n->unkC;
    return 0;
}
