/* matching device: -fno-strict-aliasing for instruction selection and scheduling */
#include "common.h"

extern "C" void *_Znwj(unsigned);
extern "C" void *EntityHandle_assign(void *, void *);
struct Name { u128 a, b; Name(u128 z) : a(z), b(z) {} };
struct Node { Name name; void *ref; };
struct TriggerWatch {
    Node *node;
    TriggerWatch();
};

TriggerWatch::TriggerWatch()
{
    Node *n = node = (Node *)_Znwj(sizeof(Node));
    /* matching device: form the quadword zero before clearing the reference */
    asm volatile("");
    u128 zero;
    asm("por %0,$0,$0" : "=r"(zero) : "m"(node));
    n->ref = 0;
    n->name = Name(zero);
    EntityHandle_assign(&n->ref, 0);
}
