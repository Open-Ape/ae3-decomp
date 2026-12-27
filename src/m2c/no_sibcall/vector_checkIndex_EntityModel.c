#include "common.h"

void _ZSt20__throw_out_of_rangePKc(const char *);

extern const char D_00719148[];

typedef struct {
    s32 *begin;
    s32 *end;
} Vector;

/* the range check of vector::at */
void vector_checkIndex_EntityModel(Vector *v, u32 i)
{
    if (!(i < (u32)(v->end - v->begin))) {
        _ZSt20__throw_out_of_rangePKc(D_00719148);
    }
}
