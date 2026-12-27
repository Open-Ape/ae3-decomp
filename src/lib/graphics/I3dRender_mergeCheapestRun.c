#include "common.h"

typedef struct Node {
    s32 unk0;
    struct Node *next;
    u8 pad8[0x24];
    s32 unk2C;
} Node;

s32 I3dRender_isCandidateRunLargeEnough(s32 a0, s32 a1, s32 a2);
s32 I3dRender_findCheapestRun(s32 a0, s32 a1, s32 a2, Node **first, Node **last);
s32 I3dRender_returnVramBlock(s32 a0, Node *n);
s32 VramBlock_free(Node *n);

Node *I3dRender_mergeCheapestRun(s32 a0, s32 a1, s32 a2)
{
    Node *first = 0;
    Node *last = 0;
    Node *p;
    Node *n;

    if (I3dRender_isCandidateRunLargeEnough(a0, a1, a2) == 0) {
        return 0;
    }
    I3dRender_findCheapestRun(a0, a1, a2, &first, &last);
    p = first->next;
    while (p != last) {
        n = p;
        p = p->next;
        first->unk2C += n->unk2C;
        I3dRender_returnVramBlock(a0, n);
    }
    VramBlock_free(first);
    return first;
}
