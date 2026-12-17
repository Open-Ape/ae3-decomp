#include "common.h"
#include "m2c_macros.h"

void func_002B4DE0(void *, const char *, f32, f32, f32);
void func_002B472C(void *, const char *);
extern const char *D_006B0160[];

void func_00530E54(void *arg0, s32 arg1) {
    /* matching device: keep entry in t6 across its uses. */
    register const char **entry asm("t6");
    /* matching device: calculate each text offset in t6 before adding the table base. */
    register s32 offset asm("t6");
    /* matching device: reuse t6 for the byte offset in the dimmed pass. */
    register s32 dimOffset asm("t6");
    s32 i;
    s32 j;
    s32 k;
    void *group;

    k = 0;
    if (arg1 & 0xFF) {
        i = 0;
        do {
            offset = i * 4;
            /* matching device: retain the byte offset until the color has been loaded. */
            __asm__("" : "+r"(offset));
            i += 1;
            func_002B4DE0(M2C_FIELD(arg0, void **, 0xC), *(const char **)((u8 *)D_006B0160 + offset), 1.0f,
                          1.0f, 1.0f);
        } while (i < 6);
        j = 0;
        do {
            entry = D_006B0160 + j;

            j += 1;
            func_002B472C(M2C_FIELD(arg0, void **, 0xC), *entry);
        } while (j < 6);
        group = M2C_FIELD(arg0, void **, 0xC);
        {
            /* matching device: keep the store value in t6 until the address is ready. */
            register __typeof__(M2C_FIELD(group, s32 *, 0x20)) value asm("t6") = 1;

            M2C_FIELD(group, s32 *, 0x20) = value;
        }
        M2C_FIELD(group, f32 *, 0x28) = (f32)(-1.0f);
    } else {
        do {
            dimOffset = k * 4;
            /* matching device: retain the byte offset until the color has been loaded. */
            __asm__("" : "+r"(dimOffset));
            k += 1;
            func_002B4DE0(M2C_FIELD(arg0, void **, 0xC), *(const char **)((u8 *)D_006B0160 + dimOffset), 0.5f,
                          0.5f, 0.5f);
        } while (k < 6);
    }
}
