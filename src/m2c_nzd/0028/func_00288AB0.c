#include "common.h"
#include "m2c_macros.h"

extern s32 D_00649DC4;
extern void *D_00650BB0[];

/* The size pairs and scale factors suggest a table of image dimensions. */
/* matching device: -mno-check-zero-division keeps the integer divisions unguarded. */
void func_00288AB0(void *self, s32 index, s32 width, s32 height)
{
    M2C_FIELD(self, s32 *, 0x9C) = index;
    void *table = D_00650BB0[M2C_FIELD(self, s32 *, 0x94)];
    if (table) {
        u16 *size = M2C_FIELD(table, u16 **, 0xC) + index * 2;
        u16 h = size[1];
        u16 w = size[0];
        /* matching device: hold the height in t6 while fetching the width. */
        register u16 value asm("t6") = h;
        asm("" : "+r"(value));
        M2C_FIELD(self, u16 *, 0xA2) = value;
        M2C_FIELD(self, u16 *, 0xA0) = w;
    }
    if (width != -1) {
        f32 zero = 0.0f;
        M2C_FIELD(self, f32 *, 0x64) = zero;
        M2C_FIELD(self, f32 *, 0x68) = zero;
        M2C_FIELD(self, u16 *, 0x60) = width;
        M2C_FIELD(self, u16 *, 0x62) = height;
        M2C_FIELD(self, f32 *, 0x6C) = 1.0f / (M2C_FIELD(self, u16 *, 0xA0) / width);
        M2C_FIELD(self, f32 *, 0x70) = 1.0f / (M2C_FIELD(self, u16 *, 0xA2) / height);
    } else {
        M2C_FIELD(self, u16 *, 0x60) = M2C_FIELD(self, u16 *, 0xA0);
        M2C_FIELD(self, u16 *, 0x62) = M2C_FIELD(self, u16 *, 0xA2);
    }

    s32 w = M2C_FIELD(self, u16 *, 0x60);
    s32 h = M2C_FIELD(self, u16 *, 0x62);
    s32 denom = D_00649DC4;
    f32 scale = 512.0f;
    f32 x = (f32)w / scale;
    f32 y = (f32)h / (f32)denom;
    M2C_FIELD(self, f32 *, 0x1C) = 0.0f;
    M2C_FIELD(self, f32 *, 0x20) = 0.0f;
    M2C_FIELD(self, f32 *, 0x18) = x;
    M2C_FIELD(self, f32 *, 0x28) = x;
    M2C_FIELD(self, f32 *, 0x2C) = y;
    /* matching device: keep the second vertical store in the return delay slot. */
    asm volatile("" :: "m"(M2C_FIELD(self, f32 *, 0x2C)) : "memory");
    M2C_FIELD(self, f32 *, 0x24) = y;
}
