#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSHostageEntity.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

s32 *getGameValues(void);
void Puppet_applyMotions(void *);
s32 Puppet_setMotion(void *, void *, s32, s32, f32);
f32 Puppet_getMotionLength(void *, s32, s32);
void mgsStatus_showItemName(s128, s32);
v4si mgsPlayer_getPosition(void);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
s32 sound_playAt(void *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
s32 Variables_getNumber(void *, const Name *);
void Variables_setNumber(s32 *, s32, s32);
f32 Vector_dot(v4sf, v4sf);
void mgsHostage_setLampColor(void *, void *, s32);
extern M2C_UNK D_006FA2F0;
extern M2C_UNK D_006FA650;
extern M2C_UNK D_006FA660;

void MGSHostageEntity_interact(MGSHostageEntity *self) {
    Name key;
    f32 volume;
    v4sf delta;
    void *actor;
    void *table;
    s32 mask;
    s32 *dest;

    _Bool flag = self->flags & 1;

    if (!(flag & 0xFF)) {
        v4sf origin = (v4sf)mgsPlayer_getPosition();
        /* matching device: transfer the origin before loading the local vector. */
        __asm__("" : "+j"(origin) : : "memory");
        v4sf position = *(v4sf *)&self->position;
        delta = __builtin_mips5900_vsub(15, position, origin, position);
        if (Vector_dot(delta, delta) < 225.0f) {
            actor = self->model;
            self->flags |= 1;
            if (Puppet_setMotion(actor, &self->freedMotion, 0, 0, 0.0f) != 0) {
                Puppet_applyMotions(actor);
            }

            volume = 1.0f;
            Puppet_getMotionLength(actor, 0, 0);
            mgsHostage_setLampColor(&self->effect.matrix[0], self->model, 0);
            table = getGameValues();
            key = Octaword_fromText((const char *)&D_006FA2F0);
            mask = Variables_getNumber(table, &key) | (1U << self->index);
            mgsStatus_showItemName(self->start, 8);
            dest = getGameValues();
            key = Octaword_fromText((const char *)&D_006FA2F0);
            Variables_setNumber(dest, (s32)&key, mask);
            key = Octaword_fromText((const char *)&D_006FA650);
            sound_playAt(&key, self->start, 0x40, 0x40, 0, 0, 0, volume);
            key = Octaword_fromText((const char *)&D_006FA660);
            sound_playAt(&key, self->start, 0x40, 0x40, 0, 0, 0, volume);
        }
    }
}
