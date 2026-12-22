/* matching device: -fforce-addr keeps the address of each slot field in its own register. */
#include "common.h"

/* Inferred from the 32-byte stride and the stores below; `active` is the byte tested by func_0038B048. */
struct DisplaySlot {
    u8 active;
    s32 type;
    void **handle;
    s32 id;
    f32 x, y, z, w;
};

struct DisplayPanel {
    DisplaySlot slots[128];
};

extern "C" {
void func_0038ECD4(void **handle, f32 x, f32 y, f32 z, f32 w);

/* Moves the display of one slot and remembers its rectangle. Types 0, 1 and 5 have none. */
void func_0038B1A0(DisplayPanel *self, s32 index, f32 x, f32 y, f32 z, f32 w)
{
    s32 type = self->slots[index].type;

    if ((type != 1) & (type != 5) & (type != 0)) {
        func_0038ECD4(self->slots[index].handle, x, y, z, w);
        self->slots[index].x = x;
        self->slots[index].y = y;
        self->slots[index].z = z;
        self->slots[index].w = w;
    }
}
}
