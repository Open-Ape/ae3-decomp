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
extern u8 D_006DB068[];
void ExdbWallAttr_readRows(Node *, void *);
void ExdbWallAttr_addRowNames(Node *);



/* Makes the table of materials of walls and ground from the data of its file, with memory from the general allocator
 * for tables; copy for derived classes, not called. */
void ExdbWallAttr_construct_base(Node **a0, void *a1, void *a2)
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
            struct Node * r = p->unk14->vt->fn0(p->unk14, p->unk8 << 8, D_006DB068);
            Node *q = *a0;
            p->unk4 = r;
            ExdbWallAttr_readRows(q, a1);
        }
        ExdbWallAttr_addRowNames(*a0);
        exdb_close(a1);
    }
}
