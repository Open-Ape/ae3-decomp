#include "game/entity/MGSGeneratorEntity.h"

typedef simd::Octaword Name;
/* matching device: the name handed to 00165578 has its own type, so its two stores do not
   order against the position load, while the stores of the spare copy do. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));
struct Result { s16 first, second; };
extern "C" {
extern f32 game_pictureTime;
extern const Name D_006F95D0;
s32 EntityHandle_isValid(void *);
Entity *EntityHandle_get(void *);
void *EntityHandle_assign(void *, void *);
s32 mgsStage_getAlertState();
Result *effects_playAt(Result *, Text *, s128);
s128 simd_Vector_make(f32, f32, f32, f32);
void *MonkeyEntity_create(const void *, s128, s128, s32, s32, s32, s32);

static inline bool isValid(const Entity *entity) { return (u32)entity->state < ENTITY_DEAD; }

void MGSGeneratorEntity_update(MGSGeneratorEntity *self)
{
    s32 active = 0;
    for (s32 i = 0; i < self->count; ++i) {
        if (EntityHandle_isValid(&self->slots[i])) {
            if (isValid(EntityHandle_get(&self->slots[i])))
                ++active;
            else
                EntityHandle_assign(&self->slots[i], 0);
        }
    }
    if (mgsStage_getAlertState() == 2 && active < self->count) {
        if (self->delay <= 0.0f) {
            for (s32 i = 0; i < self->count; ++i) {
                if (!EntityHandle_isValid(&self->slots[i])) {
                    Result result;
                    Text effect;
                    Name key;
                    MGSGeneratorAreas *areas = &self->areas;
                    s128 pos = areas->places[areas->touched].quad;
                    simd::Octaword *name = &self->names[i];
                    key = D_006F95D0;
                    effect = *(const Text *)&D_006F95D0;
                    effects_playAt(&result, &effect, pos);
                    s128 dir = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
                    void *obj = MonkeyEntity_create(name, pos, dir, 0, 0, 0, 0);
                    EntityHandle_assign(&self->slots[i], obj);
                    break;
                }
            }
            self->delay = 1.0f;
        } else {
            self->delay -= game_pictureTime;
        }
    }
}
}
