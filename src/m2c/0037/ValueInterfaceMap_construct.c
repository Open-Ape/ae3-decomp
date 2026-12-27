#include "common.h"

void *operator_new(s32);
void vector_construct_ValueInterface(void *, void *);
void tree_construct_ValueInterface(void *);

typedef struct {
    s32 a;
    s32 b[3];
    s32 c[3];
} Obj37B43C;

/* Makes the empty collection in which an object keeps its changeable values by name. */
void ValueInterfaceMap_construct(Obj37B43C **arg0) {
    s32 sp0[4];
    Obj37B43C *temp_v0;

    temp_v0 = operator_new(0x1C);
    vector_construct_ValueInterface(temp_v0->b, sp0);
    tree_construct_ValueInterface(temp_v0->c);
    *arg0 = temp_v0;
    temp_v0->a = 1;
}
