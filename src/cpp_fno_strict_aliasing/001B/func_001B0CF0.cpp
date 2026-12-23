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
extern f32 D_00635488;
void func_0027641C(Matrix *, Model *, const Name *);
s128 func_00235940(void *, s128);
s128 func_001AE648(s128 *, f32);
s128 func_00187F04(s128 *, s128 *, f32);
void func_001B1810(void *, s128 *, s128 *);
Matrix func_00277E6C(Model *, const Name *);
void func_0018BFA4(void *, Matrix *);
}

extern "C" s32 func_001B0CF0(EffectObject *self)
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
    func_0027641C(&work.origin, self->model, key);
    f32 step = D_00635488 * 50.0f;
    work.target = func_00235940(self->target, self->model->position);
    work.direction = func_001AE648(&work.target, 50.0f);
    work.current = self->position;
    work.result = func_00187F04(&work.current, &work.direction, step);
    func_001B1810(motion, &work.origin.row[3], &work.result);
    *key = D_006D4D70;
    new (transform) Matrix(func_00277E6C(self->model, key));
    func_0018BFA4(self->effect, transform);
    return 0;
}
