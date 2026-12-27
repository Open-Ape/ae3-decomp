#include "m2c_ee_packed.h"

/* The callback receives a 48-byte buffer. Its first eight words form two vectors. */
typedef struct Source Source;
struct Source {
    void (**vt)(Source *, s32 *, s32, f32);
};
typedef struct {
    u8 pad[0x180];
    Source **source;
} Owner;
void EntityTransform_construct(void *);

/* matching device: keep the packed pair separate from both scalar inputs. */
static inline s128 packPair(s32 even, s32 odd)
{
    s128 result;
    __asm__("ppacw %0,%1,%2" : "=&r"(result) : "r"(odd), "r"(even));
    return result;
}

/* matching device: read and pack each pair before combining the low words. */
static inline s128 packVector(const s32 *words)
{
    s128 xy = packPair(words[0], words[1]);
    s128 zw = packPair(words[2], words[3]);
    return m2c_ee_ppacw(zw, xy);
}

/* Position and rotation on the path of the stone at a time in seconds; used for moving it and for the debug line of
 * the path. */
s128 *Stone_samplePath(s128 *out, Owner *owner, f32 time)
{
    s32 words[12] __attribute__((aligned(16)));
    Source *source = *owner->source;
    source->vt[7](source, words, 0x111, time);
    s128 first = packVector(words);
    s128 second = packVector(words + 4);
    EntityTransform_construct(out);
    out[0] = first;
    out[1] = second;
    return out;
}
