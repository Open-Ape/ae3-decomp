/* matching device: -mvu0-use-vf1-vf31 for the vector offset. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/BreakableEntity.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };

extern "C" {
extern const Name D_00716510;
s32 MessagePipe_takeName(void *, const Name &, Name *);
void *chipKind_fromText(Name *);
s32 breakable_replaceEnergyInDemo(void *);
/* The wrapper forwards the float argument to ChipItemManager_drop in f12. */
void chipItems_drop(s32, s128, s128, s32, s32, s32, f32);
void playEffectFromMessage(BreakableEntity *, void *);

/* Drops an item 10 units above the object when the message spawn arrives, and starts an effect when the message effect
 * does; once per frame. */
void BreakableEntity_takeSpawnMessage(BreakableEntity *self)
{
    Name result;
    Name key = D_00716510;
    if (MessagePipe_takeName((u8 *)self->messages, key, &result)) {
#ifdef VERSION_SCPS_15096
        Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 1.0f);
        Vec pos = (Vec)*(s128 *)&self->transform.position;
        s128 point = (s128)__builtin_mips5900_vadd(15, pos, offset, pos);
        s128 unit = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
        chipItems_drop(0, point, unit, (s32)chipKind_fromText(&result), 1, 0, 0.0f);
#else
        void *object = chipKind_fromText(&result);
        /* matching device: reuse the packed upper lanes for the two vectors. */
        s128 unit = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
        Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 10.0f, 0.0f, 1.0f);
        Vec pos = (Vec)*(s128 *)&self->transform.position;
        s128 point = (s128)__builtin_mips5900_vadd(15, pos, offset, pos);
        chipItems_drop(0, point, unit, breakable_replaceEnergyInDemo(object), 1, 0, 0.0f);
#endif
    }
    playEffectFromMessage(self, (u8 *)self->messages);
}
}
