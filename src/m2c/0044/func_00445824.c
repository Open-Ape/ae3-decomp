#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0044556C(s32);
extern void (*D_006A3568)(void);

void func_00445510(s32, s128, void *);

/* Only the Japanese version hands the key and the pointer on. */
void func_00445824(s32 arg0, s128 key, void *arg2) {
#ifdef VERSION_SCPS_15096
    func_00445510(arg0 - 0x124, key, arg2);
#else
    func_0044556C(arg0 - 0x10);
#endif
}
