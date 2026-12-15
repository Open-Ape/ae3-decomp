#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 mode;
    u8 pad24, flag;
    f32 value;
} Group;

typedef struct {
    u8 active, a, b, c;
    void *motion;
    Group *items;
    Group *labels;
    s32 index;
    f32 time;
} Menu;

typedef float v4sf __attribute__((vector_size(16)));
extern const char *D_006B0178[];
void func_002B5588(Group *);
void func_005310D8(Menu *, u8);
v4sf func_002B508C(Group *, const char *, s32);
f32 func_0044C3A8(v4sf);
void func_0038C44C(void *, f32, f32, f32);
void func_00530F64(Menu *, u8);
void func_002B5AB0(Group *);

/* matching device: read the low word of the position vector */
static inline f32 GetX(v4sf v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

void func_0053217C(Menu *m, void *motion, Group *items, s32 a, u8 b, u8 c)
{
    v4sf pos;
    m->a = a;
    m->b = b;
    m->c = c;
    m->motion = motion;
    m->items = items;
    func_002B5588(items);
    items->mode = 1;
    items->flag = 0;
    if (b)
        m->index = !c;
    else if (c)
        m->index = 2;
    func_005310D8(m, 1);
    pos = func_002B508C(m->items, D_006B0178[m->index], 4);
    f32 y = func_0044C3A8(pos);
    func_0038C44C(m->motion, GetX(pos), y, 0.0f);
    func_00530F64(m, 0);
    func_002B5AB0(m->labels);
    m->time = 0.0f;
    m->active = 1;
}
