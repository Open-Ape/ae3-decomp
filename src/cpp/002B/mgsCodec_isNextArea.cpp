#include "common.h"
#include "name_compare.h"

/* The two packed halves are inferred from the equality and empty-name tests. */
struct Name {
    u128 a, b;
    bool empty() const { return sameNameAsm2(a, 0) && sameNameAsm2(b, 0); }
    u8 operator==(const Name &o) const { return sameNameAsm2(a, o.a) && sameNameAsm2(b, o.b); }
};

extern "C" Name mgsCodec_getNextArea();

/* Tells whether the given area is the next one in the story, so that a radio call comes first; an empty name also
 * counts, earlier areas do not. */
extern "C" s32 mgsCodec_isNextArea(const Name *self)
{
    u8 result = 0;
    Name current = mgsCodec_getNextArea();

    /* matching device: load the current name before testing whether the input is empty. */
    asm("" : "+r"(result) : "m"(current.a));
    if (*self == current || self->empty()) {
        result = 1;
    }
    return result;
}
