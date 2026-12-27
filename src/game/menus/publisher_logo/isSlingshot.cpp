/* matching device: the option -fno-schedule-insns of this folder keeps the loads of the names in the order of the source. */
#include "game/menus/publisher_logo.h"
#include "mmi.h"

/* An object, as far as it is read here. */
struct NamedObject {
    u8 pad00[0x10];
    simd::Octaword name;                /* 0x10 */
};

/* Is this object the one that makes the shots of the slingshot? Asked for the source of a hit. */
extern "C" s32 isSlingshot(const NamedObject *object)
{
    const simd::Octaword *name = slingshot_getName();
    s32 same = 0;
    /* matching device: a0 is not free during the comparison. */
    asm("" : "+r"(name) : : "a0");
    if (EQ128(object->name.lo, name->lo))
        same = EQ128(object->name.hi, name->hi) != 0;
    return same & 0xFF;
}
