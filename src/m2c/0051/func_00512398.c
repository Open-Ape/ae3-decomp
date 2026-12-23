// Empty element-destroy loop over [start, finish) of a vector, then its storage release (std::vector dtor shape).
#include "common.h"
typedef struct { s32 data[16]; } Elem;

typedef struct {
    s32 pad;
    Elem *start;
    Elem *finish;
    Elem *eos;
} Vec;

void func_004C6B74(Vec *v);
void func_00512344(Vec *v);



void func_00512398(Vec *v)
{
    Elem *end = v->finish;
    Elem *p;
    for (p = v->start; p != end; p++) {
    }
    func_00512344(v);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
