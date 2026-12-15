#include "common.h"

typedef struct N { u8 pad[8]; struct N *next; } N;
typedef struct { u8 pad[0x59]; u8 b59; u8 pad2[0x66]; u8 setC0[0x80]; N *h140; } S;
void func_0023B680(S *);
void _ZN8Animator7NodeSet25createBasicLocalTransformEv(void *);

void func_0023D104(S *p, N *x) {
    N *t;
    if (p->b59 == 0) {
        func_0023B680(p);
    }
    if (p->h140 != NULL) {
        t = p->h140;
        while (t->next != NULL) {
            t = t->next;
        }
        t->next = x;
    } else {
        p->h140 = x;
        _ZN8Animator7NodeSet25createBasicLocalTransformEv(p->setC0);
    }
}
