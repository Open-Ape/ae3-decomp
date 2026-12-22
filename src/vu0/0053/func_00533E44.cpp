#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layouts inferred from the model lookup, the list counters and the window fields. */
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, pos; };
struct Node;
struct List { void *entries; s32 count; };
struct Picture {
    u8 pad0[0x28];
    s32 loaded, texture;
    u8 pad30[8];
    s32 x, y, width, height;
    u8 pad48[4];
    u32 color;
};
struct Arrow { u8 pad0[4]; u32 flags; u8 pad8[8]; f32 x, y; };
struct View;
struct Scene {
    u8 pad0[0x6C];
    Picture *picture;
    List *list;
    s32 id;
    u8 table[0xCC];
    s32 selected, first;
    u8 pad14C[0x38];
    Arrow *arrow;
    s32 state, entry;
    Node *stage;
    u8 pad194[8];
    u8 visible;
};

extern "C" {
extern View *D_0064943C;
extern const Name D_006F2A80;
extern const char D_006F2968[];
void func_00534870(Scene *);
void func_00278014(Node *);
/* matching device: type the table and the node as pointers; the definition uses integers. */
Node *func_0025DEE4(void *, s32);
s32 func_0029C034(s32);
/* matching device: pass the joint name by reference; the definition takes its address as an integer. */
Matrix *func_0027641C(Matrix *, Node *, const Name &);
const Matrix *func_00275FF8(Node *);
void func_00285E60(const Matrix *, f32, f32);
void func_00286ED4(f32);
/* matching device: pass the up vector in vector form; the definition takes a 128-bit integer. */
void func_002540E4(View *, s128, s128, Vec, f32);
void func_00253F38(View *, s32, s32);
void func_002B5248(Scene *);
void func_00288BD4(Arrow *, s32, u8);
void func_0031A600(s32, s32, s32, s32, s32, u32, s32, s32, s32);
void func_002B4C38(Scene *, const char *, f32, f32);
void func_002B4D0C(Scene *, const char *, f32, f32);
void func_002B4FB8(Scene *, const char *, f32, f32);
}

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec negate(Vec v)
{
    Vec zero;
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(s128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

/* Updates the stage model and its camera, then draws the list window with its scroll bar. */
extern "C" void func_00533E44(Scene *self)
{
    func_00534870(self);
    if (self->state >= 0) {
        if (self->stage)
            func_00278014(self->stage);
        Node *node = func_0025DEE4(self->table, self->entry);
        if (node) {
            func_00278014(node);
            if (func_0029C034(self->id)) {
                Matrix m;
                Name joint;
                func_0027641C(&m, node, joint = D_006F2A80);
                s128 pos = m.pos;
                m = *func_00275FF8(node);
                m.pos = m2c_ee_vec4_bits(getX(pos), getY(m.pos) - 0.5f, getZ(pos), 1.0f);
                func_00285E60(&m, 5.0f, 0.8f);
                func_00286ED4(1.0e7f);
            }
        }
    }

    View *view = D_0064943C;
    func_002540E4(view, m2c_ee_vec4_bits(0.0f, 6.0f, 60.0f, 1.0f), m2c_ee_vec4_bits(0.0f, 6.0f, 0.0f, 1.0f),
                  negate(unitY()), 0.0f);
    func_00253F38(view, 0x200, -0x40);
    if (self->visible) {
        func_00253F38(view, 0xA8, -0x20);
        func_002B5248(self);
        if (self->list) {
            Arrow *arrow = self->arrow;
            arrow->flags |= 1;
            func_00288BD4(arrow, 0, 1);
            self->arrow->x = 0.1f;
#ifdef VERSION_SCPS_15096
            self->arrow->y = (self->selected - self->first) * 0.06f + 0.27f;
#else
            self->arrow->y = (self->selected - self->first) * 0.0605f + 0.27f;
#endif
        }
        Picture *picture = self->picture;
        picture->x = 0x9700;
        picture->y = 0x7880;
        picture->width = 0x800;
        picture->height = 0x700;
        if (picture->loaded)
            func_0031A600(picture->texture, picture->x, picture->y, picture->width, picture->height,
                          picture->color, -1, 14, 0);
        func_002B4C38(self, D_006F2968, 0.5f, 0.0f);
        f32 size = 1.0f;
        f32 position = 0.0f;
        if (self->list) {
            s32 count = self->list->count;
            if (count >= 8)
                size = 7.0f / count;
            position = (f32)self->first / count;
        }
        func_002B4D0C(self, D_006F2968, 1.0f, size);
        func_002B4FB8(self, D_006F2968, 0.0f, position * 0.4464f);
    }
}
