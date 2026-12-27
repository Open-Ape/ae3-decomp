/* matching device: -fno-gcse keeps the second table load after the virtual call. */
#include "common.h"
#include "m2c_macros.h"

/* Removes one entry from the target list, for example because its entity is gone or a better one needs the room. */
void AimList_remove(void **list, s32 slot)
{
    /* matching device: keep the original index in s2. */
    register s32 index asm("s2") = slot;
    s32 *entry;
    s32 offset;
    /* matching device: keep the count, last index and copy count in distinct registers. */
    s32 count;
    register s32 last asm("t5");
    register s32 remaining asm("a1");
    void **item;

    if (M2C_FIELD(list, s32 *, 8) > 0) {
        asm("" : "+r"(index) : "r"(slot));
        /* matching device: scale the original slot before the virtual call. */
        asm("sll %0,%1,2" : "=r"(offset) : "r"(slot));
        item = *(void ***)(offset + M2C_FIELD(list, s32 *, 4));
        if (item != NULL) {
            M2C_FIELD(*item, void (**)(void **), 4)(item);
        }
        s32 base = M2C_FIELD(list, s32 *, 4);
        count = M2C_FIELD(list, s32 *, 8);
        entry = (s32 *)(offset + base);
        last = count - 1;
        *entry = 0;
        if (index < last) {
            /* matching device: keep the last index live when forming the copy count. */
            asm("subu %0,%1,%2" : "=&r"(remaining) : "r"(last), "r"(index));
            do {
                remaining -= 1;
                entry[0] = entry[1];
                entry += 1;
            } while (remaining != 0);
        }
        M2C_FIELD(list, s32 *, 8) = count - 1;
    }
}
