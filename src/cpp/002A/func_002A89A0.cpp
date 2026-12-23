#include "common.h"
#include "placeholder.h"

extern "C" s32 func_0038E4BC(s32, const char *);
extern "C" s32 func_0038F5D4(s32, s32, f32);

extern "C" void func_002A89A0(u8 *arg0, const char *name, f32 fparg0) {
    func_0038F5D4(FIELD(arg0, s32, 0x88), func_0038E4BC(FIELD(arg0, s32, 0x88), name), fparg0);
    FIELD(arg0, s8, 0x23) = 0;
}
