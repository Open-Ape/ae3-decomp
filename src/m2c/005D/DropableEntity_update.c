#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DropableEntity.h"
s32 Animator_advance(s32, s32, s32, f32);
void *Matrix_invert();
void EntityStateMachine_update();
s128 *EntityTransform_makeMatrix();
void Matrix_construct();
typedef float v4sf __attribute__((vector_size(16)));
v4sf *Matrix_multiply();
extern f32 game_pictureTime;

void DropableEntity_update(DropableEntity *self)
{
    s128 buffers[20];
    s128 *temp_s0;
    s128 *temp_s0_2;
    s128 *temp_s0_3;
    s128 *temp_s0_4;
    s128 *temp_s4;
    void *temp_s3;
    void *temp_s5;
    void *temp_v0;

    temp_s3 = &self->carried.position;
    temp_s4 = &self->base[0];
    temp_s5 = &self->local.position;
    self->time = (f32)(self->time + game_pictureTime);
    temp_s0 = EntityTransform_makeMatrix(temp_s3);
    Matrix_construct(&buffers[4]);
    Matrix_multiply(&buffers[4], temp_s4, temp_s0);
    temp_s0_2 = EntityTransform_makeMatrix(temp_s5);
    Matrix_construct(buffers);
    Matrix_multiply(buffers, &buffers[4], temp_s0_2);
    EntityStateMachine_update((void **)self->states);
    temp_s0_3 = EntityTransform_makeMatrix(temp_s3);
    Matrix_construct(&buffers[8]);
    Matrix_multiply(&buffers[8], temp_s4, temp_s0_3);
    temp_s0_4 = EntityTransform_makeMatrix(temp_s5);
    Matrix_construct(&buffers[4]);
    Matrix_multiply(&buffers[4], &buffers[8], temp_s0_4);
    Matrix_construct(&buffers[16]);
    temp_v0 = Matrix_invert(&buffers[16], buffers);
    buffers[12] = M2C_FIELD(temp_v0, s128 *, 0);
    buffers[13] = M2C_FIELD(temp_v0, s128 *, 0x10);
    buffers[14] = M2C_FIELD(temp_v0, s128 *, 0x20);
    buffers[15] = M2C_FIELD(temp_v0, s128 *, 0x30);
    Matrix_construct(&buffers[8]);
    Matrix_multiply(&buffers[8], &buffers[4], &buffers[12]);
    self->drag[0] = buffers[8];
    self->drag[1] = buffers[9];
    self->drag[2] = buffers[10];
    self->drag[3] = buffers[11];
    if (self->plays != 0) {
        Animator_advance(M2C_FIELD(self->model, s32 *, 0xFC), 0, 0, game_pictureTime);
    }
}
