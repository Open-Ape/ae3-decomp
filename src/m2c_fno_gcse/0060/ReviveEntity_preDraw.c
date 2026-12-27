/* matching device: -fno-gcse keeps the outer and inner loop tests separate. */
#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ReviveEntity.h"

typedef struct { s128 r[4]; } Matrix;
typedef float Vec __attribute__((vector_size(16)));
void collision_addBox(s32, s128, s32, s128, s32, s32);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
void Matrix_construct(void *);

void ReviveEntity_preDraw(ReviveEntity *self)
{
    Matrix copy, temp;
    /* matching device: retain the iterator on the stack. */
    void **volatile cursor;
    s128 rotation;
    void **first;
    void **next;
    void **it;
    void **outer;
    void *item;
    void *current;
    Matrix *result;

    outer = self->begin;
loop:
    if (outer != self->end) {
        cursor = NULL;
        current = *outer;
        first = M2C_FIELD(current, void ***, 0xA0);
        cursor = first;
        it = first;
        if (it != M2C_FIELD(current, void ***, 0xA4)) {
            void *group = current;
            do {
                item = *it;
                rotation = M2C_FIELD(item, s128 *, 0x40);
                Matrix_construct(&temp);
                result = Matrix_fromQuaternion(&temp, (Vec)rotation);
                copy = *result;
                collision_addBox(1, M2C_FIELD(item, s128 *, 0x30), (s32)&copy,
                              M2C_FIELD(item, s128 *, 0x50), M2C_FIELD(item, s32 *, 0),
                              (M2C_FIELD(item, s32 *, 4) << 8) + M2C_FIELD(item, s32 *, 8));
                next = cursor + 1;
                cursor = next;
                it = next;
            } while (it != M2C_FIELD(group, void ***, 0xA4));
        }
        ++outer;
        goto loop;
    }
}
