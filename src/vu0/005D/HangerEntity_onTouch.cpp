#include "game/entity/HangerEntity.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

extern "C" {
extern s128 D_007188E0; /* "iHanger" */
s32 entity_existsAndIsPlayer(Entity *);
Entity *getPlayer();
s32 PlayerGrip_isHolding(void *);
Vec simd_normalize(Vec);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline f32 dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    /* matching device: reads the low lane from the 128-bit register. */
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}
static inline Vec normal(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

extern "C" void HangerEntity_onTouch(HangerEntity *self, Entity *other, s32, s32, s128 touch)
{
    if (entity_existsAndIsPlayer(other))
        self->touchTime = 0;
    Entity *player = getPlayer();
    if (PlayerGrip_isHolding(player->query((u128)D_007188E0)) == 0 && entity_existsAndIsPlayer(other)) {
        self->touched = true;
        Vec dir = normal(sub(self->right, self->left));
        /* matching device: stored as the raw register, not as a float vector */
        self->touch = touch;
        Vec p = add(self->left, scale(dir, dot(dir, sub((Vec)touch, self->left))));
        self->touchOnBar = p;
        Vec d = sub(p, self->left);
        f32 distance = __builtin_sqrtf(dot(d, d));
        self->distance = distance;
        Vec offset = scale(simd_normalize(sub(self->right, self->left)), distance);
        self->playerPosition = add(self->left, offset);
    }
}
