#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
/* The state follows a four-row transform and a pair of 16-bit handle fields. */
typedef struct { u16 index, generation; } Handle;
typedef struct { Matrix matrix; Handle handle; s32 state; } Effect;

void EffectPlacement_setMatrix(void *, Effect *);
void EffectHandle_remove(Handle *);
void *EffectHandle_placement(Handle *);
u8 *EffectHandle_playback(Handle *);
Handle *effects_playWithMatrix(Handle *, const Name *, Effect *);
s32 Puppet_replaceTexture(void *, Name *, Name *);
Matrix Puppet_markMatrixByName(void *, const Name *);
extern Name D_006FA530;
extern Name D_006FA550;
extern Name D_006FA570;
extern Name D_006FA590;
extern Name D_006FA5B0;
extern Name D_006FA5D0;
extern Name D_006FA5F0;
extern Name D_006FA610;

/* Changes the lamp on the head of a hostage to blue, yellow or red: replaces the texture and starts the light effect
 * at the lamp. */
void mgsHostage_setLampColor(Effect *self, void *obj, s32 state)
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
            const Name *p = &D_006FA530;
            first = *p;
            *namePtr = D_006FA550;
            *outName = *namePtr;
        } else if (state == 1) {
            const Name *p = &D_006FA570;
            first = *p;
            *namePtr = D_006FA590;
            *outName = *namePtr;
        } else {
            const Name *p = &D_006FA5B0;
            first = *p;
            *namePtr = D_006FA5D0;
            *outName = *namePtr;
        }
        slot = &self->handle;
        key = D_006FA5F0;
        Puppet_replaceTexture(obj, &key, outName);
        EffectHandle_remove(slot);
        key = D_006FA610;
        m = Puppet_markMatrixByName(obj, &key);
        self->matrix = m;
        copy = first;
        effects_playWithMatrix(&h, &copy, self);
        *slot = h;
        EffectHandle_playback(slot)[1] = 1;
        EffectPlacement_setMatrix(EffectHandle_placement(slot), self);
    }
}
