#include "common.h"
#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the damage lookup. A name fills two quadwords; the event holds a second key at 0x30. */
struct Name { s128 lo, hi; };
struct Event { s128 value, pad[2], key; };
struct Result { s128 value; bool valid; };
struct Kind { u8 pad[0x10]; s128 key; };
struct Self { u8 pad[0x24]; Kind *kind; u8 pad28[0x10]; void *state; };

/* matching device: pack the equality lanes and reduce them to a flag. */
static inline s32 same(s128 a, s128 b)
{
    s128 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s64 mask;
    s32 r;
    asm("nor %0,$0,%1" : "=r"(mask) : "r"(bits));
    asm("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}
/* matching device: the same test with a compiler compare, which schedules after the first one. */
static inline s32 matches(s128 a, s128 b)
{
    s128 bits = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 mask;
    asm("nor %0,$0,%1" : "=r"(mask) : "r"(bits));
    return mask == 0;
}
}

extern "C" {
extern const Name D_0070BCC0;
extern const s128 D_0070BCE0, D_0070BA70;
void *func_00208F2C(const Name &);
s128 *func_00208CE8(void *, Event *);
Result *func_00208ECC(s128);
s32 func_00328D6C(void *, s32, Event *, s32);
void *func_00328E98(void *, s32, s128);
void func_0035127C(Self *, void *);

s32 func_0058DD40(Self *self, void *, void *, Event *event, s32 *status)
{
    Name key = D_0070BCC0;
    s128 value = *func_00208CE8(func_00208F2C(key), event);
    if (func_00208ECC(event->key)->valid) {
        s32 found = same(value, D_0070BCE0);
        s32 guarding = matches(self->kind->key, D_0070BA70);
        bool blown = found;
        /* matching device: pass the first flag in a1 before the second one is copied for the later test. */
        register s32 first asm("a1") = blown;
        s64 guarded;
        asm("" : "=r"(guarded) : "0"((s64)guarding), "r"(first));
        if (func_00328D6C(self->state, first, event, guarding)) {
            if (!guarded)
                func_0035127C(self, func_00328E98(self->state, blown, event->value));
            *status = 3;
            return 1;
        }
    }
    return 0;
}
}
