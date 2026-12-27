// Empty element-destroy loop over [start, finish) of a vector, then its storage release (std::vector dtor shape).
#include "common.h"

typedef struct {
    s32 *start;
    s32 *finish;
    s32 *eos;
} Vec;

void vector_destruct_base_ConsoleHandle(Vec *v);

void vector_destruct_ConsoleHandle(Vec *v)
{
    s32 *end = v->finish;
    s32 *p;
    for (p = v->start; p != end; p++) {
    }
    vector_destruct_base_ConsoleHandle(v);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
