/* matching device: disable sibling calls to keep the matrix initialization before the epilogue. */
#include "common.h"

extern "C" {
extern u8 enemy_FlyingAttack_vtable[];
void Matrix_construct(void *matrix);
}

struct enemy_FlyingAttack {
    void *vtbl;
    u8 pad04[4];
    s32 field08;
    u8 pad0C[0x14];
    s128 matrix[4];
    enemy_FlyingAttack();
};

enemy_FlyingAttack::enemy_FlyingAttack()
{
    field08 = 0;
    vtbl = enemy_FlyingAttack_vtable;
    Matrix_construct(matrix);
}
