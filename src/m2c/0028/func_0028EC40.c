#include "common.h"

/* Object pointers and handles use the same index with a 0x180-byte displacement. */
typedef struct {
    void *obj;
    u8 pad[0x17C];
    s32 h;
} Slot28E;

typedef struct {
    s32 f0;
    Slot28E s;
} Obj28E;

s32 func_0038E4BC(void *obj, void *name);
void func_0038DEB0(void *obj, s32 h, u8 a, f32 x, f32 y, f32 z);
s32 func_0038DE20(void *obj, f32 x, f32 y, f32 z);

void func_0028EC40(Obj28E *self, s32 i, void *name, f32 x, f32 y, f32 z)
{
    Slot28E *s = (Slot28E *)(i * 4 + (u32)&self->s);
    s32 h;

    if (s->obj == 0)
        return;
    h = s->h;
    if (h == -1) {
        if (name != 0) {
            func_0038DEB0(s->obj, func_0038E4BC(s->obj, name), 1, x, y, z);
            return;
        } else {
            func_0038DE20(s->obj, x, y, z);
            return;
        }
    }
    func_0038DEB0(s->obj, h, 1, x, y, z);
}
