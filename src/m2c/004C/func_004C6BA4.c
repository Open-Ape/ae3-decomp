// Empty element-destroy loop over [start, finish) of a vector, then its storage release (std::vector dtor shape).
#include "common.h"

typedef struct {
    s32 *start;
    s32 *finish;
    s32 *eos;
} Vec;

void func_004C6B74(Vec *v);

void func_004C6BA4(Vec *v)
{
    s32 *end = v->finish;
    s32 *p;
    for (p = v->start; p != end; p++) {
    }
    func_004C6B74(v);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
