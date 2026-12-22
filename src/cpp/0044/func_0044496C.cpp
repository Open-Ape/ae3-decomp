#include "common.h"

extern "C" s32 func_002460BC();
extern "C" void func_002464B0(void *, s32, f32, f32);

/* Offset of a field given by its place in the later class. The Japanese class starts with its body, which comes 0x10 bytes
   later in the others, and is 0x20 bytes smaller between 0x184 and 0x1C0. */
#ifdef VERSION_SCPS_15096
#define AT(offset) ((offset) >= 0x1C0 ? (offset) - 0x30 : (offset) - 0x10)
#else
#define AT(offset) (offset)
#endif

extern "C" void func_0044496C(u8 *self, f32 value)
{
    if (*(s32 *)(self + AT(0x68)) == 0x10)
        return;
    if (value >= 10.0f)
        func_002464B0(self + AT(0x1CA0), func_002460BC(), 0.7f, 1.25f);
    else
        func_002464B0(self + AT(0x1CA0), func_002460BC(), 0.5f, 1.0f);
}
