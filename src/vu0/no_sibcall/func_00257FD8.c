#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern void func_00256EE0(void *, s32, s32);
extern void func_0038C7B4(void *, s32, s32, s32);
extern void func_0038CB18(void *, v4sf);
extern void func_0038CB90(void *, s32, f32);
extern void func_0038CC84(void *, f32);
extern void func_0038CC98(s32 *);

/* matching device: no sibling calls keeps the final call before the epilogue. */
void func_00257FD8(u8 *self, s32 id, u8 enabled, s128 offset)
{
    s32 *audio = (s32 *)(self + 0x30);
    v4sf v;
    func_0038C7B4(audio, id, enabled, 0);
    func_0038CC84(audio, 1.0f);
    *(s128 *)(self + 0x60) = offset;
    v = *(v4sf *)(self + 0x20);
    func_0038CB18(audio, __builtin_mips5900_vadd(15, v, (v4sf)offset, v));
    if (enabled) {
        func_00256EE0(self, 1, 0);
        func_0038CB90(audio, 1, 0.0f);
    } else {
        func_00256EE0(self, 0, 0);
        func_0038CB90(audio, 0, 0.0f);
    }
    func_0038CC98(audio);
}
