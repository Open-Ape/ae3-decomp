#include "common.h"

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
void func_0038DC78(void *obj, s32 h, s32 a, f32 t);
void func_0038DBF8(void *obj, f32 t, s32 a);

void func_0028EBAC(Obj28E *self, s32 i, void *name, f32 t)
{
    Slot28E *s = (Slot28E *)(i * 4 + (s32)&self->s);
    s32 h;

    if (s->obj == 0)
        return;
    h = s->h;
    if (h == -1) {
        if (name != 0) {
            func_0038DC78(s->obj, func_0038E4BC(s->obj, name), 0, t);
            return;
        } else {
            func_0038DBF8(s->obj, t, 0);
            return;
        }
    }
    func_0038DC78(s->obj, h, 0, t);
}
