#include "common.h"

typedef struct VObj VObj;
typedef struct VTbl {
    struct Node * (*fn0)(VObj *, s32, void *);
} VTbl;
struct VObj {
    VTbl *vt;
};

typedef struct Node {
    void *unk0;
    struct Node * unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    VObj *unk14;
} Node;

extern u8 D_006D6528[];
void exdb_open(void *, void *);
void *operator_new(s32);
VObj *exdb_getDefaultAllocator(void);
void NameMap_construct(void *);
s32 exdb_getRowCount(void);
void ExdbSeDesc_readRows(Node *, void *);
void ExdbSeDesc_addRowNames(Node *);
void exdb_close(void *);
extern u8 D_006D6EA8[];
void ExdbApeThrowCharParam_readRows(Node *, void *);
void ExdbApeThrowCharParam_addRowNames(Node *);



/* Copy of the constructor for derived classes, with the default allocator; reads the table of characters of the
 * minigame Ape Throw from a file in memory; nobody calls it. */
void ExdbApeThrowCharParam_construct_base(Node **a0, void *a1, void *a2)
{
    Node *n;
    Node *p;

    *a0 = 0;
    if (a1 != 0) {
        exdb_open(a1, a2);
        n = operator_new(0x18);
        p = (Node *)exdb_getDefaultAllocator();
        NameMap_construct(&n->unk10);
        n->unk14 = (VObj *)p;
        n->unk0 = a0;
        *a0 = n;
        n->unk8 = exdb_getRowCount();
        p = *a0;
        {
            struct Node * r = p->unk14->vt->fn0(p->unk14, p->unk8 << 6, D_006D6EA8);
            Node *q = *a0;
            p->unk4 = r;
            ExdbApeThrowCharParam_readRows(q, a1);
        }
        ExdbApeThrowCharParam_addRowNames(*a0);
        exdb_close(a1);
    }
}
