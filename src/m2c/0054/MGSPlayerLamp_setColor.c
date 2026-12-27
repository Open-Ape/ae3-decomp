#include "common.h"

typedef struct { u128 a, b; } Name;
typedef struct { u128 rows[4]; } Matrix;
/* The state follows a four-row transform and a pair of 16-bit handle fields. */
typedef struct { u16 index, generation; } Handle;
typedef struct { Matrix matrix; Handle handle; s32 state; } Effect;

void EffectPlacement_setMatrix(void *, Effect *);
s32 EffectHandle_isAlive(Handle *);
void EffectHandle_remove(Handle *);
void *EffectHandle_placement(Handle *);
u8 *EffectHandle_playback(Handle *);
Handle *effects_playWithMatrix(Handle *, const Name *, Effect *);
s32 Puppet_replaceTexture(void *, Name *, Name *);
Matrix Puppet_markMatrixByName(void *, const Name *);
extern Name D_00700420;
extern Name D_00700440;
extern Name D_00700460;
extern Name D_00700480;
extern Name D_007004A0;
extern Name D_007004C0;
extern Name D_007004E0;
extern Name D_00700500;

/* Colours the helmet lamp of the player to match the alarm: 0 blue, 1 yellow, 2 red; does nothing if it has that colour. */
void MGSPlayerLamp_setColor(Effect *self, void *obj, s32 state)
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
            const Name *p = &D_00700420;
            first = *p;
            *namePtr = D_00700440;
            *outName = *namePtr;
        } else if (state == 1) {
            const Name *p = &D_00700460;
            first = *p;
            *namePtr = D_00700480;
            *outName = *namePtr;
        } else {
            const Name *p = &D_007004A0;
            first = *p;
            *namePtr = D_007004C0;
            *outName = *namePtr;
        }
        slot = &self->handle;
        key = D_007004E0;
        Puppet_replaceTexture(obj, &key, outName);
        if (EffectHandle_isAlive(slot))
            EffectHandle_remove(slot);
        key = D_00700500;
        m = Puppet_markMatrixByName(obj, &key);
        self->matrix = m;
        copy = first;
        effects_playWithMatrix(&h, &copy, self);
        *slot = h;
        EffectHandle_playback(slot)[1] = 1;
        EffectPlacement_setMatrix(EffectHandle_placement(slot), self);
    }
}
