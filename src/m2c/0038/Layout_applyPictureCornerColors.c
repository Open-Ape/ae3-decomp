#include "common.h"

/* Layout inferred from the 24-byte stride and the four destination stores. */
typedef struct {
    u8 pad[0x74];
    u32 packed;
    s32 x;
    s32 y;
    s32 z;
} Target;

typedef struct {
    Target *dst;
    u8 bytes[4];
    s32 x;
    s32 y;
    s32 z;
    s8 flag;
} Entry;

typedef struct { u8 pad[8]; Entry *entries; } Group;

void Layout_applyPictureCornerColors(Group *self, s32 i)
{
    Target *dst = self->entries[i].dst;
    s32 x = self->entries[i].x;
    u32 packed = self->entries[i].bytes[0] + (self->entries[i].bytes[1] << 8) + (self->entries[i].bytes[2] << 16);
    /* matching device: keep the byte and coordinate loads in separate registers. */
    register u32 top asm("t4") = self->entries[i].bytes[3];
    register s32 y asm("t5") = self->entries[i].y;
    s32 z = self->entries[i].z;
    top <<= 24;
    packed += top;
    /* matching device: finish the packed sum before clearing the byte flag. */
    asm("sb $0,%0" : "=m"(self->entries[i].flag) : "r"(packed));
    dst->packed = packed;
    dst->x = x;
    dst->y = y;
    dst->z = z;
}
