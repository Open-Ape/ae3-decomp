/* matching device: enable VU0 vector arithmetic with -mvu0-use-vf1-vf31. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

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
extern char D_0071C218[];
void _ZSt20__throw_out_of_rangePKc(const char *);
void RopeEntityPoint_move(Node *);
s128 simd_withW(s128, f32);
f32 Vector_dot(s128, s128);
s32 findGroundNear(s128, s128 *);
}

/* The two position copies and the scaled difference suggest this node layout. */
struct Node {
    Chain *owner;
    u8 pad[12];
    s128 position;
    Vec velocity;
    u8 initialized;
    u8 pad31[15];
    s128 previous;
    void store(s128 v);
    void set(s128 v);
};

struct Sample { s128 value[7]; };
struct Chain {
    u8 pad[0x108];
    u8 disabled;
    u8 pad109[0x77];
    s128 start;
    u8 pad190[0xDC];
    Node **begin, **end;
    u8 pad274[4];
    f32 spacing;
    u8 pad27C[0x84];
    Sample last;
    u8 pad370[0x148];
    u8 locked;
    u8 pad4B9[0x17];
    u8 checkGround;

    u32 size() const { return end - begin; }
    Node *&at(u32 i)
    {
        if (i >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return begin[i];
    }
};

inline void Node::store(s128 v)
{
    position = simd_withW(v, 1.0f);
    if (!initialized) {
        previous = position;
        initialized = 1;
    }
}

inline void Node::set(s128 v)
{
    if (!owner->locked)
        store(v);
}

static inline s128 point(s128 p)
{
    /* matching device: supply the unit W lane using packed words. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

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

static inline bool below(s128 p, s128 hit)
{
    return getY(p) < getY(hit);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline void setLast(Chain *owner)
{
    Node *node = owner->end[-1];
    Sample s;
    /* matching device: keep the owner in t1 during the seven-vector copy. */
    register Chain *chain asm("t1") = node->owner;
    s.value[0] = owner->last.value[0];
    s.value[1] = owner->last.value[1];
    s.value[2] = owner->last.value[2];
    s.value[3] = owner->last.value[3];
    s.value[4] = owner->last.value[4];
    s.value[5] = owner->last.value[5];
    s.value[6] = owner->last.value[6];
    if (!chain->locked)
        node->store(s.value[0]);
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

/* One step of the movement of a loose rope: its points fall, keep their distance from each other and bounce off the
 * ground, both ends are held. */
extern "C" void RopeEntity_simulatePoints(Chain *self)
{
    u32 count = self->size();
    for (u32 i = 0; i < count; ++i)
        RopeEntityPoint_move(self->at(i));

    for (u32 i = 0; i < count; ++i) {
        Node *node = self->at(i);
        /* matching device: pack the gravity vector from four scalar lanes. */
        Vec gravity = (Vec)pack(0.0f, -0.01f, 0.0f, 0.0f);
        Vec pos = add((Vec)node->position, gravity);
        node->position = (s128)pos;
    }

    for (u32 i = 0; i < count - 1; ++i) {
        if (i == 0)
            self->at(i)->set(self->start);
        if (i == count - 2)
            setLast(self);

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
        if (i == count - 2)
            setLast(self);
    }

    if (!self->disabled && self->checkGround) {
        for (u32 i = 2; i < count - 1; ++i) {
            Node *node = self->at(i);
            s128 position = point(node->position);
            s128 hit;
            if (findGroundNear(position, &hit) && below(position, hit)) {
                Vec v = self->at(i)->velocity;
                /* matching device: pack the bounce and height vectors in general registers. */
                Vec bounce = (Vec)pack(1.0f, -0.3f, 1.0f, 1.0f);
                Vec velocity = __builtin_mips5900_vmul(15, v, bounce, v);
                self->at(i)->velocity = velocity;
                /* matching device: load the hit once after storing the reflected velocity. */
                s128 contact = *(volatile s128 *)&hit;
                Vec y = (Vec)pack(0.0f, getY(contact), 0.0f, 0.0f);
                Vec lift = (Vec)pack(0.0f, 5.0f, 0.0f, 0.0f);
                Vec corrected = add(add((Vec)contact, y), lift);
                node->set((s128)corrected);
            }
        }
    }
    self->at(0)->set(self->start);
    setLast(self);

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
