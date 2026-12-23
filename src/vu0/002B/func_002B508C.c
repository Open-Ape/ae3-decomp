/* matching device: MMI asm compare (pceqb/pand/pceqw/ppach/nor/sltiu) */
#include "common.h"

typedef struct { int unknown; u8 count; } List;
typedef struct { List *list; int pad[6]; u8 enabled; } Group;
typedef struct { u128 key, extra; } Name;
u128 func_0035A17C(const char *);
s32 func_0038E4E0(Group *, int);
void Octaword_fromText(Name *, void *);
/* Keep the MMI operations separate so GCC can schedule the loop between them.
 * Zero bytes in the pattern are wildcards. */
static inline int matches(u128 key, u128 pattern)
{
    u128 mask;
    int equal;
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(pattern));
    __asm__("pceqb %0, %1, $0" : "=r"(mask) : "r"(mask));
    __asm__("pand %0, %1, %2" : "=r"(key) : "r"(key), "r"(mask));
    __asm__("pceqw %0, %1, %2" : "=r"(key) : "r"(key), "r"(pattern));
    __asm__("ppach %0, $0, %1" : "=r"(equal) : "r"(key));
    __asm__("nor %0, %1, $0" : "=r"(equal) : "r"(equal));
    __asm__("sltiu %0, %1, 1" : "=r"(equal) : "r"(equal));
    return equal;
}

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: keep the default vector in vf0. */
register v4sf vz asm("vf0");
u128 func_0038EE1C(Group *, int, int);

u128 func_002B508C(Group *group, const char *text, int slot)
{
    u128 result = (u128)vz;
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ++i) {
            Name name;
            Octaword_fromText(&name, (void *)func_0038E4E0(group, i));
            if (matches(name.key, pattern))
                goto found;
        }
        return (u128)vz;
found:
        return func_0038EE1C(group, i, slot);
    }
    return result;
}
