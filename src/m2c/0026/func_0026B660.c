#include "common.h"

s32 func_0023C180(void *, s32);
void func_0026B438(s32, s32, s32);
s32 strncmp(const char *, const char *, u32);
extern const char D_006ECEB0[];
extern const char D_006ECEC0[];

s32 func_0026B660(u8 *self)
{
    s32 count = 0;
    s32 limit = *(s32 *)(*(u8 **)(self + 0xFC) + 0xC4);
    if (limit > 0) {
        s32 i = 0;
        /* matching device: keep the two loop counters in their original registers. */
        while (0) {}
        do {
            const char *name = (const char *)func_0023C180(*(void **)(self + 0xFC), i);
            if (*name == 'p') {
                if (strncmp(name, D_006ECEB0, 12) == 0) {
                    func_0026B438((s32)self, (s32)name, 1);
                    ++count;
                } else if (strncmp(name, D_006ECEC0, 10) == 0) {
                    func_0026B438((s32)self, (s32)name, 2);
                    ++count;
                }
            }
            ++i;
        } while (i < limit);
    }
    return count;
}
