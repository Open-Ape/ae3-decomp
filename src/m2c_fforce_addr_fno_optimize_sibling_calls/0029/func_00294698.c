/* matching device: -fforce-addr and -fno-optimize-sibling-calls keep the
 * name selection and shared call in the two state transitions. */
#include "common.h"
#include "m2c_macros.h"

void func_00293330(void *, s32, s32);
void *func_002A8FFC(void *, const char *);
s32 func_00362178(const void *);
extern char D_006F0B18[];
extern char D_006F0B30[];

/* The field at 0x30 appears to hold a frame index. */
static inline f32 last_frame(void *entry)
{
    void *clip = *M2C_FIELD(entry, void ***, 0x88);
    return M2C_FIELD(clip, f32 *, 8) - 1.0f;
}

void func_00294698(void *self, s32 flag)
{
    u8 enabled = flag & 0xFF;
    void *page = M2C_FIELD(M2C_FIELD(self, void **, 8), void **, 0x114);
    void *first;
    void *second;

    if (enabled) {
        M2C_FIELD(self, f32 *, 0x168) = 2.0f;
        M2C_FIELD(self, f32 *, 0x180) = 0.036f;
        first = func_002A8FFC(page, D_006F0B18);
        if (first)
            M2C_FIELD(first, s32 *, 0x30) = 0;
        second = func_002A8FFC(page, D_006F0B30);
        if (second)
            M2C_FIELD(second, f32 *, 0x30) = last_frame(second);
        func_00293330(self, 0, 0);
        if (!M2C_FIELD(self, u8 *, 0x15E))
            func_00362178((u8 *)self + 0x80);
    } else {
        f32 zero = 0.0f;
        M2C_FIELD(self, f32 *, 0x180) = zero;
        M2C_FIELD(self, f32 *, 0x168) = 1.0f;
        first = func_002A8FFC(page, D_006F0B18);
        if (first)
            M2C_FIELD(first, f32 *, 0x30) = last_frame(first);
        second = func_002A8FFC(page, D_006F0B30);
        if (second)
            M2C_FIELD(second, f32 *, 0x30) = zero;
        if (M2C_FIELD(self, u8 *, 0x15E))
            func_00362178((u8 *)self + 0xA0);
    }
    M2C_FIELD(self, u8 *, 0x15E) = enabled;
}
