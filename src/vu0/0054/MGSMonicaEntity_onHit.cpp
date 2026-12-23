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
f32 func_004748AC(s128, s128);
void Octaword_fromText(Name *, const char *);
Result *func_00165578(Result *, u128 *, Words);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_0054BC90(MGSMonicaEntity *, void *);
void ***func_00281870();
s32 func_0028197C(void ***, const u128 *);
void func_002801EC(void *, void *);
void func_00165220(s16 *);

s32 MGSMonicaEntity_onHit(MGSMonicaEntity *self, Entity *, s32, const Hit *hit)
{
    struct { Result effect; Name name; } work;
    MGSMonicaCamera *nearest = 0;
    MGSMonicaCamera *p = D_00693C84;
    if (p) {
        f32 best = D_006FB848;
        do {
            Vec d = __builtin_mips5900_vsub(15, p->position, hit->position, p->position);
            f32 distance = __builtin_sqrtf(func_004748AC((s128)d, (s128)d));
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
        func_00165578(&work.effect, &key->lo, (Words)nearest->position);
        Vec position = nearest->position;
        Octaword_fromText(key, D_006FB830);
        func_0036252C(key, (s128)position, 64, 64, 0, 0, 0, 1.0f);
        func_0054BC90(self, nearest);
        if (nearest->model) {
            void ***group = func_00281870();
            Octaword_fromText(key, D_006FB810);
            func_002801EC((void *)func_0028197C(group, &key->lo), nearest->model);
        }
        func_00165220(&nearest->effect);
        delete nearest;
    }
    return 1;
}
}
