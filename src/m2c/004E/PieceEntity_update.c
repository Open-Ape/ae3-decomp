#include "common.h"
#include "m2c_macros.h"

void Entity_kill(void *);
void func_00221180(void *, s32);
s32 func_0022130C(void *, s128, f32);

void PieceEntity_update(void *self)
{
    s32 offset;
    s32 index;
    s32 count;
    /* matching device: reserve a scratch register ahead of the loop. */
    __asm__ volatile ("" : "=r"(count));
    s32 total;
    void *entry;

    total = 0;
    if (M2C_FIELD(self, s32 *, 0x58) > 0) {
        index = 0;
        /* matching device: copy the initial count from the zeroed register. */
        __asm__ volatile ("" : "+r"(total));
        count = total;
        do {
            offset = index << 7;
            entry = M2C_FIELD(self, u8 **, 0x5C) + offset;
            if (M2C_FIELD(entry, s32 *, 0x60) != 0) {
                if ((func_0022130C(entry, M2C_FIELD(self, s128 *, 0x70), M2C_FIELD(self, f32 *, 0x64)) ^ 1) & 0xFF) {
                    func_00221180(M2C_FIELD(self, u8 **, 0x5C) + offset, M2C_FIELD(self, s32 *, 0x60));
                } else {
                    count += 1;
                }
            }
            index += 1;
        } while (index < M2C_FIELD(self, s32 *, 0x58));
        total = count;
        /* matching device: retain the result outside the loop. */
        __asm__("" : "+r"(total));
    }
    if (total == 0) {
        Entity_kill(self);
    }
}
