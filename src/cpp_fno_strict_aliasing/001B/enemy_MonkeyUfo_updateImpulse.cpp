/* matching device: -fno-strict-aliasing keeps the name copy before the model load. */
#include "common.h"

/* Layouts inferred from the two matrix lookups and the position updates. */
struct Matrix { s128 row[4]; };
struct Name { s128 a, b; };
struct Model { u8 pad[0x40]; s128 position; };
struct EffectObject {
    u8 pad[0x24];
    Model *model;
    u8 pad28[0x694];
    void *target;
    u8 pad6C0[0x500];
    u8 motion[0x10];
    s128 position;
    u8 padBE0[0xD60];
    u8 effect[4];
};
/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern const Name D_006D4D50, D_006D4D70;
extern f32 game_pictureTime;
void Puppet_getNodeMatrixByName(Matrix *, Model *, const Name *);
s128 entity_getNearestTargetPoint(void *, s128);
s128 sufo_findLaserGroundWithin(s128 *, f32);
s128 approachPoint(s128 *, s128 *, f32);
void enemy_MonkeyUfoLaser_setEndpoints(void *, s128 *, s128 *);
Matrix Puppet_markMatrixByName(Model *, const Name *);
void enemyEffect_updateMatrix(void *, Matrix *);
}

/* Moves the beam endpoint toward the ground probe result at 50 units per second and updates the gun effect transform. */
extern "C" s32 enemy_MonkeyUfo_updateImpulse(EffectObject *self)
{
    struct {
        Matrix origin;
        Name name;
        Matrix effect;
        s128 target, direction, current, result;
    } work;
    void *motion = self->motion;
    Matrix *transform = &work.effect;
    Name *key = &work.name;
    *key = D_006D4D50;
    Puppet_getNodeMatrixByName(&work.origin, self->model, key);
    f32 step = game_pictureTime * 50.0f;
    work.target = entity_getNearestTargetPoint(self->target, self->model->position);
    work.direction = sufo_findLaserGroundWithin(&work.target, 50.0f);
    work.current = self->position;
    work.result = approachPoint(&work.current, &work.direction, step);
    enemy_MonkeyUfoLaser_setEndpoints(motion, &work.origin.row[3], &work.result);
    *key = D_006D4D70;
    new (transform) Matrix(Puppet_markMatrixByName(self->model, key));
    enemyEffect_updateMatrix(self->effect, transform);
    return 0;
}
