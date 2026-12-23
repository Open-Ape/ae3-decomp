#include "common.h"

typedef signed char Byte16 __attribute__((vector_size(16)));

/* Inferred from the count, enable flag and two-quadword name copy. */
typedef struct { u8 pad[4]; u8 count; } List;
typedef struct { List *list; u8 pad[24]; u8 enabled; } Group;
typedef struct { u128 key, extra; } Name;

u128 func_0035A17C(const char *);
const char *func_0038E4E0(Group *, int);
void Octaword_fromText(Name *, const char *);
void func_0038DEB0(Group *, int, u8, float, float, float);

void func_002B4EC4(Group *group, const char *text, float x, float y, float z)
{
    if (group->enabled) {
        u128 pattern = func_0035A17C(text);
        int i;
        for (i = 0; i < group->list->count; ) {
            Name name;
            /* matching device: set a1 before passing the stack destination in a0. */
            const char *slot = func_0038E4E0(group, i);
            asm("" :: "r"(slot));
            Octaword_fromText(&name, slot);

            u128 key = name.key;
            int old = i++;
            int hit;
            u128 mask;
            u64 equal;

            /* matching device: mask out zero pattern bytes and reduce the four
             * packed word comparisons before setting up the receiver. */
            mask = (u128)__builtin_mips5900_pceqb((Byte16)pattern, (Byte16)(u128)0);
            asm("pceqb %0, %1, $0" : "=r"(mask) : "r"(mask));
            asm("pand %0, %1, %2" : "=r"(key) : "r"(key), "r"(mask));
            asm("pceqw %0, %1, %2" : "=r"(key) : "r"(key), "r"(pattern));
            asm("ppach %0, $0, %1" : "=r"(equal) : "r"(key));
            asm("nor %0, %1, $0" : "=r"(equal) : "r"(equal) : "a0");

            /* matching device: insert the receiver copy before the final test. */
            register Group *obj asm("a0") = group;
            asm("sltiu %0, %1, 1" : "=r"(hit) : "r"(equal), "r"(obj) : "a2");
            if (hit)
                func_0038DEB0(obj, old, 1, x, y, z);
        }
    }
}
