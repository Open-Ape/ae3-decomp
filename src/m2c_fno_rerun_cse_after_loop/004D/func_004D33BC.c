/* matching device: compile with -Os -G0 -fno-rerun-cse-after-loop to preserve instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_002801EC(void *, s32);
void func_004D3474(void *, u32);

void func_004D33BC(void *self, s32 mode, f32 value)
{
    u32 current = M2C_FIELD(self, u32 *, 0x2C);
    s32 valid = current <= 2;
    if ((u8)valid) {
        u32 next = M2C_FIELD(self, u32 *, 0x30);
        if (next != 2) {
            s32 handle;
            switch (mode) {
            case 0:
                M2C_FIELD(self, u32 *, 0x2C) = next;
                /* fall through */
            default:
            update:
                handle = M2C_FIELD(self, s32 *, 0x34);
                if (handle) {
                    func_002801EC(M2C_FIELD(self, void **, 0x24), handle);
                }
                func_004D3474(self, M2C_FIELD(self, u32 *, 0x2C));
                M2C_FIELD(self, f32 *, 0x16C) = value;
                break;
            case 2:
                if (current != mode) {
                    M2C_FIELD(self, u32 *, 0x2C) = mode;
                    goto update;
                }
                break;
            case 1:
                if (next == 0) {
                    M2C_FIELD(self, u32 *, 0x2C) = mode;
                }
                if (next == mode) {
                    M2C_FIELD(self, u32 *, 0x2C) = 2;
                }
                goto update;
            }
        }
    }
}
