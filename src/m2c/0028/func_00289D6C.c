#include "common.h"

/* The loop visits 22 handles at offset 0xF0 and stores the flag at 0x180. */
typedef struct {
    u8 pad[0xF0];
    s32 handles[22];
    u8 pad148[0x38];
    u8 enabled;
} Group;

typedef struct Obj Obj;
void func_001E4A64(Obj *, f32, f32, f32, f32, f32, u32);
void func_001E4BC4(Obj *, f32, f32, f32, f32, f32, u32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);

void func_00289D6C(Group *group, s32 value)
{
    u8 enabled = value;
    group->enabled = enabled;
    if (enabled) {
        u8 *cursor = (u8 *)group;
        s32 i = 0;
        do {
            if (func_0037052C(*(s32 *)(cursor + 0xF0)) & 0xFF) {
                Obj *obj = (Obj *)func_003704E8(*(s32 *)(cursor + 0xF0));
                /* matching device: set a1 before forwarding the object in a0. */
                register u32 channel asm("a1") = 2;
                func_001E4BC4(obj, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, channel);
                /* matching device: separate the two sets of outgoing arguments. */
                asm("");
                func_001E4A64(obj, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                /* matching device: keep both constants live through the second call. */
                asm("" :: "f"(0.0f), "f"(1.0f));
            }
            ++i;
            cursor += sizeof(s32);
        } while (i < 22);
    } else {
        u8 *cursor = (u8 *)group;
        s32 i = 21;
        do {
            if (func_0037052C(*(s32 *)(cursor + 0xF0)) & 0xFF) {
                Obj *obj = (Obj *)func_003704E8(*(s32 *)(cursor + 0xF0));
                func_001E4BC4(obj, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
                func_001E4A64(obj, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
            }
            --i;
            cursor += sizeof(s32);
        } while (i >= 0);
    }
}
