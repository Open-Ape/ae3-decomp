/*
 * Stick_updateDirection: a part of src/game/game/stick_input.cpp that stays a file of its own.
 * matching device: it needs -fno-sched-interblock, which leaves the end of the function where it is written.
 */
#include "game/game/stick_input.h"
#include "game/game/vector_math.h"
#include "game/screen/pad_input.h"

struct Matrix {
    s128 x, y, z, position;
};

extern "C" {
extern PadInput pads_states[2];                          /* what the controllers do in this frame */
extern void *D_0064943C;                                /* the camera */
const Matrix *SceneCamera_getMatrix(void *camera);              /* its matrix, from the camera to the world */
void Matrix_construct(Matrix *);                           /* constructor: no turn, no shift */
Matrix *Matrix_invert(Matrix *out, const Matrix *);     /* the inverse */
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix result;
    Matrix_construct(&result);
    return *Matrix_invert(&result, &m);
}

/* The direction and the length of the stick in this frame, and the direction in the world: the two axes of the picture, laid
 * flat on the ground, times x and z of the stick. */
extern "C" void Stick_updateDirection(Stick *self)
{
    self->directionBefore = self->direction;
    const PadInput *pad = &pads_states[stickInputs[self->controller].controller];
    s128 pushed;
    if (self->side == 0)
        pushed = makeVector(pad->left.x, 0.0f, pad->left.y, 0.0f);
    else
        pushed = makeVector(pad->right.x, 0.0f, pad->right.y, 0.0f);
    Vec v = (Vec)pushed;
    self->direction.quad = raw(normalize(v));
    f32 length = __builtin_sqrtf(dot(v, v));
    self->length = length;
    if (length == 0.0f) {
        self->unknown_0A = false;
        self->worldDirection.quad = 0;
    } else {
        const Matrix *camera = SceneCamera_getMatrix(D_0064943C);
        Matrix local = inverse(*camera);
        Vec right = scale(normalize((Vec)setY(local.x, 0.0f)), getX((Vec)self->direction.quad));
        Vec back = scale(normalize((Vec)setY(local.z, 0.0f)), getZ((Vec)self->direction.quad));
        self->worldDirection.quad = raw(subtract(right, back));
    }
    self->pushedBefore = self->pushed;
    self->pushed = self->length >= 0.5f;
}
