/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 clears the accumulated force. */
register Vec unit asm("vf0");

/* matching device: inline the scalar pairs to keep the three divisions in their original order. */
static inline __attribute__((always_inline)) s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct Chain;
struct Node;
extern "C" {
extern char D_0071CCC0[];
void _ZSt20__throw_out_of_rangePKc(const char *);
f32 Vector_dot(s128, s128);
}

static inline s128 point(s128 p)
{
    /* matching device: supply the unit W lane using packed words. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

/* The node has the layout of the nodes in RopeEntity_simulatePoints, with a force added to its velocity once per step. */
struct Node {
    Chain *owner;
    u8 pad[12];
    s128 position;
    Vec velocity;
    bool initialized;
    u8 pad31[15];
    s128 previous;
    Vec force;

    void set(s128 v)
    {
        position = point(v);
        if (!initialized) {
            previous = position;
            initialized = true;
        }
    }
};

struct Chain {
    u8 pad[0x110];
    f32 spacing;
    f32 gravity;
    u8 pad118[0x18];
    s128 start;
    u8 pad140[0x64];
    Node **begin, **end;

    u32 size() const { return end - begin; }
    Node *&at(u32 i)
    {
        if (i >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
        return begin[i];
    }
};

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: transfer the low word into a scalar register. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(s128 v)
{
    return low(m2c_ee_prot3w(v));
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline s128 correction(s128 delta, const f32 &spacing)
{
    f32 length = __builtin_sqrtf(Vector_dot(delta, delta));
    f32 half = (spacing - length) * 0.5f;
    f32 x = half * low(delta) / length;
    f32 y = half * getY(delta) / length;
    f32 z = half * low(m2c_ee_pcpyud(delta, 0)) / length;
    /* matching device: pack the displacement without spilling its scalar components. */
    return pack(x, y, z, 0.0f);
}

/* Moves the nodes of a chain hanging from its start, then pulls each pair back to the spacing of the chain. */
extern "C" void TieEntity_moveJoints(Chain *self)
{
    u32 count = self->size();
    for (u32 i = 0; i < count; ++i) {
        Node *node = self->at(i);
        node->velocity = add(node->velocity, node->force);
    }
    for (u32 i = 0; i < count; ++i)
        self->at(i)->force = unit;
    for (u32 i = 0; i < count; ++i) {
        Node *node = self->at(i);
        Vec moved = add((Vec)node->position, node->velocity);
        node->position = (s128)moved;
    }
    for (u32 i = 0; i < count; ++i) {
        Node *node = self->at(i);
        Vec gravity = (Vec)pack(0.0f, node->owner->gravity, 0.0f, 0.0f);
        Vec moved = add((Vec)node->position, gravity);
        node->position = (s128)moved;
    }

    for (u32 i = 0; i < count - 1; ++i) {
        if (i == 0)
            self->at(i)->set(self->start);

        s128 next = point(self->at(i + 1)->position);
        s128 here = point(self->at(i)->position);
        Vec delta = sub((Vec)next, (Vec)here);
        s128 move = correction((s128)delta, self->spacing);
        Node *a = self->at(i);
        s128 start = point(self->at(i)->position);
        Vec left = sub((Vec)start, (Vec)move);
        a->set((s128)left);
        Node *b = self->at(i + 1);
        s128 end = point(self->at(i + 1)->position);
        Vec right = add((Vec)end, (Vec)move);
        b->set((s128)right);

        if (i == 0)
            self->at(i)->set(self->start);
    }
    self->at(0)->set(self->start);

    for (u32 i = 0; i < count; ++i) {
        Node *node = self->at(i);
        Vec a = (Vec)point(node->position);
        Vec b = (Vec)point(node->previous);
        Vec d = sub(a, b);
        node->velocity = __builtin_mips5900_vmulf(15, d, 0.99f, d);
    }
    for (u32 i = 0; i < count; ++i) {
        Node *node = self->at(i);
        node->previous = node->position;
    }
}
