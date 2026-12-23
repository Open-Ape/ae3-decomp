#include "common.h"

typedef struct { int unknown; u8 count; } List;
typedef struct { List *list; int pad[6]; u8 enabled; u8 pad1D[0x23]; u64 mask[2]; } Group;
typedef struct { u128 key, extra; } Name;
u128 func_0035A17C(const char *);
s32 func_0038E4E0(Group *, int);
void Octaword_fromText(Name *, s32);

/* matching device: separate packed-name comparisons allow interleaved loop instructions. */
/* Zero bytes in the pattern are wildcards. */
static inline int mismatchBits(u128 key, u128 pattern)
{
    u128 mask;
    int equal;
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(pattern));
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(mask));
    __asm__("pand %0, %1, %2" : "=r"(key) : "r"(key), "r"(mask));
    __asm__("pceqw %0, %1, %2" : "=r"(key) : "r"(key), "r"(pattern));
    __asm__("ppach %0, $0, %1" : "=r"(equal) : "r"(key));
    __asm__("nor %0, %1, $0" : "=r"(equal) : "r"(equal));
    return equal;
}

void func_002B483C(Group *group, const char *text)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ) {
            Name name;
            Octaword_fromText(&name, func_0038E4E0(group, i));
            u64 bit = 1ULL << i;
            int hit = mismatchBits(name.key, pattern);
            /* matching device: advance after the packed comparison, before testing its flag. */
            __asm__("" : "+r"(i) : "r"(hit));
            ++i;
            __asm__("sltiu %0,%0,1" : "+r"(hit) : "r"(i));
            /* matching device: defer the mask complement to the branch delay slot. */
            __asm__("" : "+r"(bit) : "r"(hit));
            if (hit) {
                group->mask[1] &= ~bit;
            }
        }
    }
}
