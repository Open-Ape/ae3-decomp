#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 row[4]; } Matrix;
typedef struct { s128 part[2]; } Name;
typedef struct { void **begin, **end; } Entries;

void EntityTransform_constructFromName(s128 *, Name *, s32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void collision_addBox(s32, s128, s32, s128, s32, s32);

/* Enters the next box of each point of return into the collision of this frame, so that the player can touch it. */
void IfcReviveEx_addTouchBoxes(Entries **list) {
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
                EntityTransform_constructFromName(state, &name, 0);
                id = M2C_FIELD(entry, s32 *, 0x34);
                rotation = state[1];
                Matrix_construct(&matrix);
                out = Matrix_fromQuaternion(&matrix, rotation);
                copy = *out;
                collision_addBox(1, state[0], (s32)&copy, state[2], id,
                              (M2C_FIELD(entry, u32 *, 0x30) << 8) + M2C_FIELD(entry, u32 *, 0x2C));
            }
            it++;
            current = it;
        } while (it != (*list)->end);
    }
}
