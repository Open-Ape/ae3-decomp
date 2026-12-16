#include "common.h"

typedef struct { u8 pad[0x60]; f32 x0, y0, x1, y1, x, y; } Part;
typedef struct { s32 handle; u8 pad[0x14]; } Entry;
typedef struct { void *data; u32 pad; Entry *entries; } Model;

s32 func_0038E4E0(void **, s32);
void func_002889A8(s32, f32, f32, f32, f32);

void func_0038EC34(Model *m, s32 i, f32 x, f32 y)
{
    Part *p;
    func_0038E4E0(&m->data, i);
    p = (Part *)func_0038E4E0(&m->data, i);
    func_002889A8(m->entries[i].handle, p->x0 + p->x + x, p->y0 + p->y + y,
                  p->x1 + p->x + x, p->y1 + p->y + y);
}
