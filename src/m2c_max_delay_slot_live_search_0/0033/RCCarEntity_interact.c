/* matching device: --param max-delay-slot-live-search=0 retains the branch-likely test before the loop. */
#include "common.h"
#include "m2c_macros.h"

typedef void (*Dispatch)(void **, void *, s32, s32, s128);

void *func_00238BF8(u128);
void func_0028552C(void *, s128, f32, void *, s32);
void func_00338A04(void *, s32);
void func_00338B90(void *);
void func_0044BE94(s32 *);
extern s64 D_006A2F28;

void RCCarEntity_interact(void *self)
{
    /* matching device: preserve the alignment of the local buffer. */
    s32 sp[4] __attribute__((aligned(16)));
    s32 remaining;
    s32 index;
    u32 *entry;
    void *slot;
    void **target;

    if (M2C_FIELD(self, f32 *, 0x3EC) >= 0.2f) {
        entry = func_00238BF8(M2C_FIELD(self, s128 *, 0x30));
        if (entry && *entry < 6U) {
            func_00338A04(self, 1);
            return;
        }
    }

    func_0028552C(sp, M2C_FIELD(self, s128 *, 0x30), 3.0f, self, 1);
    if (sp[1] > 0) {
        index = 0;
        do {
            slot = (void *)(((u32)index << 3) + (u32)sp[0]);
            target = M2C_FIELD(slot, void ***, 0);
            index += 1;
            M2C_FIELD(*target, Dispatch *, 0x14)(target, self, 0, M2C_FIELD(slot, s32 *, 4),
                                                 M2C_FIELD(self, s128 *, 0x30));
        } while (index < sp[1]);
        /* matching device: retain the loop exit comparison operands. */
        __asm__ volatile("" : : "r"(index));
    }
    if (M2C_FIELD(self, u8 *, 0x3F8) != 0) {
        remaining = M2C_FIELD(self, s32 *, 0x3F4) - 1;
        M2C_FIELD(self, s32 *, 0x3F4) = remaining;
        if (remaining <= 0) {
            M2C_FIELD(self, s32 *, 0x3F4) = 8;
            s64 prev = D_006A2F28++;

            M2C_FIELD(self, s64 *, 0x3E0) = prev;
            func_00338B90(self);
        }
    }
    func_0044BE94(sp);
}
