#include "common.h"
#include "m2c_macros.h"

s32 func_001DBA64(void *);
s32 func_001DBD6C();
void func_004C594C();
s32 sceOpen();

/* The Japanese version has no arg5 and arg6, the two values the open request takes after the file mode. */
#ifdef VERSION_SCPS_15096
s32 func_001DC968(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 unused, u8 arg_sp0)
#else
s32 func_001DC968(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 unused, u8 arg_sp0)
#endif
{
    s32 temp_v0;
    s32 var_t4;
    s32 var_v0;
    u8 temp_s7;
    void *temp_t6;
    void *temp_t6_2;

    temp_s7 = arg_sp0;
    temp_v0 = func_001DBA64(arg0);
    *arg1 = temp_v0;
    var_t4 = 0;
    if (temp_v0 >= 0) {
        if (arg3 & 2) {
            func_004C594C(arg0 + (temp_v0 * 0x10) + 0x34);
            temp_t6 = arg0 + (*arg1 * 0x10);
            M2C_FIELD(temp_t6, u8 *, 0x3F) = (u8) ((M2C_FIELD(temp_t6, u8 *, 0x3F) & 0x81) | 6);
            var_v0 = sceOpen(arg2, arg3, arg4);
            var_t4 = 1;
            if (var_v0 >= 0) {
                var_v0 |= 0x20000000;
            }
            void *slot = (void *)(arg0 + (*arg1 * 0x10));
            M2C_FIELD(slot, s32 *, 0x40) = var_v0;
            temp_t6_2 = (u8 *)arg0 + (*arg1 * 0x10);
            M2C_FIELD(temp_t6_2, u8 *, 0x3F) = (u8) ((M2C_FIELD(temp_t6_2, u8 *, 0x3F) & 0x7F) | ~0x7F);
        } else {
#ifdef VERSION_SCPS_15096
            var_t4 = func_001DBD6C(arg0, arg0 + (temp_v0 * 0x10) + 0x34, arg2, arg3, arg4, (temp_s7 == 0) ? 0 : 4);
#else
            var_t4 = func_001DBD6C(arg0, arg0 + (temp_v0 * 0x10) + 0x34, arg2, arg3, arg4, arg5, arg6, (temp_s7 == 0) ? 0 : 4);
#endif
        }
    }
    return var_t4;
}
