/* matching device: -fno-exceptions -fforce-addr */
#include "record_vector_owners.h"

typedef int PackedWords __attribute__((vector_size(16)));

static inline TreeQuad packFloats(float x, float y, float z, float w)
{
    TreeQuad xy, zw;
    /* matching device: pack the scalar pairs before joining them into one quadword. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (TreeQuad)__builtin_mips5900_ppacw((PackedWords)zw, (PackedWords)xy);
}

// An empty node: centred on the origin, 4000 units along each axis, no entries and no children.
RecordTree0051CA54::RecordTree0051CA54()
    : center(0), extent(packFloats(4000.0f, 4000.0f, 4000.0f, 0.0f)), hasChildren(false)
{
    for (int i = 0; i < 8; ++i) {
        children[i] = 0;
    }
}
