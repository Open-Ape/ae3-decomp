#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
/* The state follows a four-row transform and an unaligned four-byte handle. */
typedef struct { u8 bytes[4]; } Handle;
typedef struct { Matrix matrix; Handle handle; s32 state; } Effect;

void EffectPlacement_setMatrix(void *, Effect *);
void EffectHandle_remove(Handle *);
void *EffectHandle_placement(Handle *);
u8 *EffectHandle_playback(Handle *);
Handle *effects_playWithMatrix(Handle *, const Name *, Effect *);
u8 Model_replaceTexture(void *, Name *, Name *);
void *Model_getMarks(void *);
void Matrix_construct(Matrix *);
s32 LocatorSet_getMatrixByName(void *, Name *, Matrix *);
extern Name D_006FB850;
extern Name D_006FB870;
extern Name D_006FB890;
extern Name D_006FB8B0;
extern Name D_006FB8D0;
extern Name D_006FB8F0;
extern Name D_006FB910;
extern Name D_006FB930;

/* Changes the glow at the lamp and the texture of a security camera: 0 blue for calm, 1 yellow, 2 red for an alert. */
void MGSMonicaCamera_setLampColor(Effect *self, void *obj, s32 state)
{
    Name first, second, key;
    /* matching device: take both name addresses before the state-specific copies. */
    Name *outName = &second;
    Name *namePtr = &key;
    Matrix m;
    Handle h;
    Name copy;
    Handle *slot;

    if (self->state != state) {
        self->state = state;
        if (state == 0) {
            const Name *p = &D_006FB850;
            first = *p;
            *namePtr = D_006FB870;
            *outName = *namePtr;
        } else if (state == 1) {
            const Name *p = &D_006FB890;
            first = *p;
            *namePtr = D_006FB8B0;
            *outName = *namePtr;
        } else {
            const Name *p = &D_006FB8D0;
            first = *p;
            *namePtr = D_006FB8F0;
            *outName = *namePtr;
        }
        slot = &self->handle;
        key = D_006FB910;
        Model_replaceTexture(obj, &key, outName);
        EffectHandle_remove(slot);
        key = D_006FB930;
        void *model = Model_getMarks(obj);
        Matrix_construct(&m);
        LocatorSet_getMatrixByName(model, &key, &m);
        self->matrix = m;
        copy = first;
        effects_playWithMatrix(&h, &copy, self);
        *slot = h;
        EffectHandle_playback(slot)[1] = 1;
        EffectPlacement_setMatrix(EffectHandle_placement(slot), self);
    }
}
