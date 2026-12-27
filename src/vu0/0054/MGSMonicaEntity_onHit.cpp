#include "game/entity/MGSMonicaEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables the position subtraction. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
struct Result { s16 first, second; };
typedef simd::Octaword Name;

extern "C" {
extern MGSMonicaCamera *D_00693C84;
extern f32 D_006FB848;
extern const char D_006FB810[], D_006FB818[], D_006FB830[];
f32 Vector_dot(s128, s128);
void Octaword_fromText(Name *, const char *);
Result *effects_playAt(Result *, u128 *, Words);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void MGSMonicaEntity_removeCamera(MGSMonicaEntity *, void *);
void ***getSceneManager();
s32 SceneManager_find(void ***, const u128 *);
void Scene_deleteModel(void *, void *);
void EffectHandle_remove(s16 *);

s32 MGSMonicaEntity_onHit(MGSMonicaEntity *self, Entity *, s32, const Hit *hit)
{
    struct { Result effect; Name name; } work;
    MGSMonicaCamera *nearest = 0;
    MGSMonicaCamera *p = D_00693C84;
    if (p) {
        f32 best = D_006FB848;
        do {
            Vec d = __builtin_mips5900_vsub(15, p->position, hit->position, p->position);
            f32 distance = __builtin_sqrtf(Vector_dot((s128)d, (s128)d));
            if (distance < best) {
                nearest = p;
                best = distance;
            }
            p = p->next;
        } while (p);
    }
    if (!nearest)
        return 0;
    nearest->health -= (s32)hit->power;
    if (nearest->health < 0) {
        nearest->flags |= 0x8000;
        Name *key = &work.name;
        Octaword_fromText(key, D_006FB818);
        effects_playAt(&work.effect, &key->lo, (Words)nearest->position.quad);
        Vec position = nearest->position;
        Octaword_fromText(key, D_006FB830);
        sound_playAt(key, (s128)position, 64, 64, 0, 0, 0, 1.0f);
        MGSMonicaEntity_removeCamera(self, nearest);
        if (nearest->model) {
            void ***group = getSceneManager();
            Octaword_fromText(key, D_006FB810);
            Scene_deleteModel((void *)SceneManager_find(group, &key->lo), nearest->model);
        }
        EffectHandle_remove(&nearest->effect);
        delete nearest;
    }
    return 1;
}
}
