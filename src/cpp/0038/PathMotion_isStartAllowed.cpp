#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each half of a name is compared as four packed words. */
static inline s64 equalLow(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    u64 differs = ~bits;
    s64 result = 0;
    if (differs == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

struct Name {
    u128 lo, hi;

    Name() {}
    Name(s32) : lo(0), hi(0) {}
    bool operator==(const Name &other) const { return equalLow(lo, other.lo) && sameName(hi, other.hi); }
};

struct Holder;

extern "C" {
extern u128 D_0071A0A0; /* "Trigger" */
/* matching device: the matched C definition spells the returned name as an explicit result pointer. */
Name PathMotion_getStartTrigger(Holder *self);
Entity *entities_findByName(const Name &name);
}

/* An unnamed holder counts as enabled; otherwise its entry must have the property switched on. */
extern "C" bool PathMotion_isStartAllowed(Holder *self)
{
    bool unnamed = PathMotion_getStartTrigger(self) == Name(0);
    bool enabled = true;

    if (!unnamed) {
        Entity *entity = entities_findByName(PathMotion_getStartTrigger(self));
        if (entity) {
            TriggerPart *trigger = (TriggerPart *)entity->query(D_0071A0A0);
            enabled = trigger ? trigger->on : false;
        } else {
            enabled = false;
        }
    }
    return enabled;
}
