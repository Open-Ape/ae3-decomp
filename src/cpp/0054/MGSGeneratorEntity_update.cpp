#include "game/entity/MGSGeneratorEntity.h"

typedef simd::Octaword Name;
/* matching device: the name handed to 00165578 has its own type, so its two stores do not
   order against the position load, while the stores of the spare copy do. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));
struct Result { s16 first, second; };
extern "C" {
extern f32 D_00635488;
extern const Name D_006F95D0;
s32 EntityHandle_isValid(void *);
Entity *func_0020B468(void *);
void *EntityHandle_assign(void *, void *);
s32 func_002EB150();
Result *func_00165578(Result *, Text *, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00315A0C(const void *, s128, s128, s32, s32, s32, s32);

static inline bool isValid(const Entity *entity) { return (u32)entity->state < ENTITY_DEAD; }

void MGSGeneratorEntity_update(MGSGeneratorEntity *self)
{
    s32 active = 0;
    for (s32 i = 0; i < self->count; ++i) {
        if (EntityHandle_isValid(&self->slots[i])) {
            if (isValid(func_0020B468(&self->slots[i])))
                ++active;
            else
                EntityHandle_assign(&self->slots[i], 0);
        }
    }
    if (func_002EB150() == 2 && active < self->count) {
        if (self->delay <= 0.0f) {
            for (s32 i = 0; i < self->count; ++i) {
                if (!EntityHandle_isValid(&self->slots[i])) {
                    Result result;
                    Text effect;
                    Name key;
                    MGSGeneratorAreas *areas = &self->areas;
                    s128 pos = *(s128 *)&areas->places[areas->touched];
                    simd::Octaword *name = &self->names[i];
                    key = D_006F95D0;
                    effect = *(const Text *)&D_006F95D0;
                    func_00165578(&result, &effect, pos);
                    s128 dir = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
                    void *obj = func_00315A0C(name, pos, dir, 0, 0, 0, 0);
                    EntityHandle_assign(&self->slots[i], obj);
                    break;
                }
            }
            self->delay = 1.0f;
        } else {
            self->delay -= D_00635488;
        }
    }
}
}
