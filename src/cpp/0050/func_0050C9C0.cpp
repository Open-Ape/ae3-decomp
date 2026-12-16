#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct { u128 lo, hi; } Name;
typedef struct { u128 row[4]; } Matrix;

typedef struct {
    u8 pad[0x20];
    Name name;
    s32 index;
    u8 pad44[12];
    Matrix local;
} Item;

typedef struct { u8 pad[0x80]; Matrix transform; } Actor;
typedef struct { Actor *actor; Item **items; } Owner;

extern "C" {
s32 func_0023C168(void *, const Name *);
s32 func_0023CE90(void *);
void func_00441F40(void *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);

static inline Matrix product(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F40(&m);
    func_00441F70(&m, &a, &b);
    return m;
}

s32 func_0050C9C0(Owner *self, s32 index, Matrix *out)
{
    /* matching device: form the item address in a temporary before testing its cached index */
    register Item **slot asm("t7") = self->items + index;
    __asm__("" : "+r"(slot));
    Item *item = *slot;
    if (item->index == -1) {
        s32 found = func_0023C168(self->actor, &item->name);
        if (found >= 0)
            item->index = found;
        else
            item->index = -3;
    }
    if (item->index < 0) {
        *out = product(self->actor->transform, item->local);
        return item->index == -2;
    } else {
        Matrix *bones = (Matrix *)func_0023CE90(self->actor);
        *out = product(product(self->actor->transform, bones[item->index]), item->local);
        return 1;
    }
}
}
