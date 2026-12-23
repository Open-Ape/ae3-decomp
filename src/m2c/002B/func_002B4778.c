#include "common.h"

typedef struct { int unknown; u8 count; } List;
typedef struct { List *list; int pad[6]; u8 enabled; u8 pad1D[0x23]; u64 mask[2]; } Group;
typedef struct { u128 key, extra; } Name;
u128 func_0035A17C(const char *);
s32 func_0038E4E0(Group *, int);
void Octaword_fromText(Name *, s32);

/* matching device: separate packed-name comparisons allow interleaved loop instructions. */
/* Keep the MMI operations separate so GCC can schedule the loop between them.
 * Zero bytes in the pattern are wildcards. */
static inline int matches(u128 key, u128 pattern, int i, u64 *bit_out)
{
    u128 mask;
    int equal;
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(pattern));
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(mask));
    __asm__("pand %0, %1, %2" : "=r"(key) : "r"(key), "r"(mask));
    /* matching device: interleave the mask shift with the packed key comparison. */
    u64 bit;
    asm("li %1,1\n\tpceqw %0,%0,%2\n\tdsllv %1,%1,%3"
        : "+r"(key), "=&r"(bit) : "r"(pattern), "r"(i));
    *bit_out = bit;
    __asm__("ppach %0, $0, %1" : "=r"(equal) : "r"(key));
    __asm__("nor %0, %1, $0" : "=r"(equal) : "r"(equal));
    __asm__("sltiu %0, %1, 1" : "=r"(equal) : "r"(equal));
    return equal;
}

void func_002B4778(Group *group, const char *text)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            u64 bit;
            int hit = matches(name.key, pattern, i, &bit);
            /* matching device: keep the loop operand live through the name test. */
            __asm__("" : "+r"(hit) : "r"(i));
            if (hit) {
                group->mask[1] |= bit;
            }
        }
    }
}
