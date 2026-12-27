#include "common.h"

typedef struct Obj Obj;
typedef struct Node {
    s32 prev;
    s32 next;
} Node;
typedef struct VT {
    Node *(*get)(Obj *, s32);
} VT;
struct Obj {
    VT *vt;
    s32 head;
};




/* Puts a handler at the end of the ring of all handlers, unless it is in it already. */
void DemoChunkHandlerRing_add(Obj *obj, s32 x) {
    Node *p = obj->vt->get(obj, x);
    Node *q;
    Node *r;
    if (p->prev != 0 || p->next != 0) {
        return;
    }
    if (obj->head == 0) {
        p->next = x;
        p->prev = x;
        obj->head = x;
        return;
    }
    q = obj->vt->get(obj, obj->head);
    r = obj->vt->get(obj, q->prev);
    p->prev = q->prev;
    p->next = obj->head;
    q->prev = x;
    r->next = x;
}
