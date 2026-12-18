#include "common.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010CD14(void *);
void func_0010EFE0(void *, const char *);
s32 func_00468528(void *);
extern const char D_006BCF18[];

void func_00466628(u8 *arg0)
{
    _Bool *active;
    f32 duration;
    s32 mode = -1;

    if (*(u8 *)(arg0 + 0x78) == 0 && !(*(f32 *)(arg0 + 0x6C) > 0.0f)) {
        mode = *(s32 *)(arg0 + 0x60);
    }
    switch (mode) {
    case -1:
        break;
    case 0:
        func_0010EFE0(*(void **)(arg0 + 0xE0), D_006BCF18);
        func_0010CD14(arg0 + 0x960);
        func_00104470(arg0, 1);
        active = (_Bool *)(arg0 + 0x78);
        *(s32 *)(arg0 + 0x74) = 0;
        *(_Bool *)(arg0 + 0x7B) = 0;
        *(f32 *)(arg0 + 0x2A90) = 0.0f;
        duration = 0.5f;
        *(f32 *)(arg0 + 0x2A8C) = duration;
        *(f32 *)(arg0 + 0x2A94) = -*(f32 *)(arg0 + 0x2A88) / duration;
        *active = 1U;
        break;
    case 1:
        *(f32 *)(arg0 + 0x2A90) = 5.0f;
        *(f32 *)(arg0 + 0x2A8C) = 8.0f;
        *(f32 *)(arg0 + 0x2A94) = (5.0f - *(f32 *)(arg0 + 0x2A88)) / *(f32 *)(arg0 + 0x2A8C);
        func_001043E8(arg0, func_00468528(arg0), 1);
        break;
    }
}
