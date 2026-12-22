#include "common.h"

/* Limits are seconds multiplied by the frame rate: 400 hours for the stored total, one hour for the session. */

struct Name {
    u128 lo, hi;
};

extern "C" {
extern f32 D_00635484;
extern s32 D_00647CA8;
extern const Name D_006E74A0, D_006E74C0;
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, s32);
}

static inline s32 getValue(void *table, const Name &name)
{
    Name key = name;
    return func_003713F8(table, key);
}

static inline void setValue(void *table, const Name &name, s32 value)
{
    Name key = name;
    func_00371424(table, key, value);
}

/* matching device: packed minimum of two words. */
static inline s32 packedMin(s32 a, s32 b)
{
    s32 result;
    asm("pminw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

/* matching device: write the low word straight back to the counter so that it keeps its register. */
#define CLAMP_MAX(value, limit) asm("sll %0,%1,0" : "=r"(value) : "r"(packedMin(value, limit)))

/* Advances the stored play time and the session counter by one frame. */
extern "C" void func_0022E20C()
{
    s32 total = getValue(func_002716BC(), D_006E74A0) + 1;
    CLAMP_MAX(total, (s32)(D_00635484 * 1440000.0f));
    setValue(func_002716BC(), D_006E74C0, total);

    s32 session = D_00647CA8 + 1;
    CLAMP_MAX(session, (s32)(D_00635484 * 3600.0f));
    D_00647CA8 = session;
}
