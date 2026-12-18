#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 row[4]; } Matrix;
typedef struct { s128 part[2]; } Name;
typedef struct { void **begin, **end; } Entries;

void func_00379B9C(s128 *, Name *, s32);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_0028572C(s32, s128, s32, s128, s32, s32);

void func_0037640C(Entries **list) {
    s128 state[7];
    Name name;
    Matrix copy, matrix;
    void **it = (*list)->begin;
    /* matching device: separate the current pointer in t5 from the saved iterator. */
    register void **current asm("t5") = it;

    if (it != (*list)->end) {
        do {
            void *entry = *current;
            Name *first = M2C_FIELD(entry, Name **, 0x20);
            Name *last = M2C_FIELD(entry, Name **, 0x24);
            u32 i = M2C_FIELD(entry, u32 *, 0x2C);

            if (i < (u32)(last - first)) {
                s32 id;
                s128 rotation;
                Matrix *out;
                name = *(Name *)((u32)first + (i << 5));
                func_00379B9C(state, &name, 0);
                id = M2C_FIELD(entry, s32 *, 0x34);
                rotation = state[1];
                func_00441F40(&matrix);
                out = func_00359E74(&matrix, rotation);
                copy = *out;
                func_0028572C(1, state[0], (s32)&copy, state[2], id,
                              (M2C_FIELD(entry, u32 *, 0x30) << 8) + M2C_FIELD(entry, u32 *, 0x2C));
            }
            it++;
            current = it;
        } while (it != (*list)->end);
    }
}
