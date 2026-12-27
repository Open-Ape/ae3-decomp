/* The constructor of a placeholder: it takes the values and makes room for the lines, which PlaceholderStore_construct
 * fills. It stands by itself because it matches only as C. */
#include "game/models/placeholders.h"

void *_Znaj(u32);       /* new for an array */

void Placeholder_construct(Placeholder *self, SimdOctaword *name, u128 position, u128 rotation, u128 scale,
                           s32 optionCount, s32 linkLine, s32 unknown_50)
{
    /* matching device: the name (two parts), position, rotation and scale through a plain pointer; as fields they are stored in
     * another order. */
    u128 *quads = (u128 *)self;
    u128 *text = (u128 *)name;
    u32 count;
    /* matching device: pin the index to its original register. */
    register u32 index asm("t6");
    SimdOctaword *lines;

    quads[0] = text[0];
    SimdOctaword **place = &self->lines;
    count = linkLine != 0 ? optionCount + 1 : optionCount;
    u128 rest = text[1];
    quads[2] = position;
    /* matching device: store the first vector before the second half of the name. */
    asm("" ::: "memory");
    quads[1] = rest;
    quads[3] = rotation;
    quads[4] = scale;
    self->unknown_50 = unknown_50;
    /* matching device: separate the last vector and the counts. */
    while (0) {}
    self->optionCount = optionCount;
    self->linkLine = linkLine;
    if (count != 0) {
        lines = _Znaj(count * sizeof(SimdOctaword));
        /* matching device: keep the pointer alive across the test. */
        asm volatile("" : : "r"(lines));
        /* What is left of a loop over the empty constructors of the lines.
         * matching device: the first index is made in t7 and copied to t6. */
        register u32 last asm("t7") = count - 1;
        if (count != 0) {
            /* matching device: keep the copy in front of the empty loop. */
            asm("" : "+r"(last));
            index = last;
            do { --index; } while (index != (u32)-1);
        }
    } else {
        lines = 0;
    }
    *place = lines;
}
