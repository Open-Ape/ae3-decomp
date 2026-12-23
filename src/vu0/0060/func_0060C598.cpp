/* matching device: enable packed quadword operations. */
#include "m2c_ee_packed.h"

struct Name;
struct Object;
extern "C" void Octaword_fromText(Name *, const char *) throw();
/* matching device: caller types; the matched definition is "void *func_00378974(void *arg0, void **arg1)". */
extern "C" void func_00378974(Name *, const Object *) throw();
struct Name {
    u128 lo, hi;
    Name(const char *text) { Octaword_fromText(this, text); }
    Name(const Object *object) { func_00378974(this, object); }
};
struct Matrix { u128 x, y, z, w; };
struct Node {
    u8 pad00[0x2C];
    void *transform;
    u128 position;
    u8 pad40[0xE0];
    Node *other;
};
struct Joint {
    u32 pad00;
    Joint *parent;
    u8 pad08[8];
    u128 position;
};
extern const char D_0071C218[], D_0071C220[], D_0071C248[];
extern "C" void _ZSt20__throw_out_of_rangePKc(const char *);
template <class T> struct Vector {
    T *start, *finish, *limit;
    u32 size() const { return finish - start; }
    T &at(u32 index)
    {
        if (index >= size())
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return start[index];
    }
};
struct Actor {
    u8 pad000[0x175];
    bool drawing, pad176, open;
    u8 pad178[8];
    u128 first;
    u8 pad190[0x60];
    u128 last;
    u8 pad200[0x60];
    Vector<Node *> nodes;
    Vector<Joint *> joints;
    u8 pad278[8];
    Object *object;
    u8 pad284[0x240];
    s32 age;
    u8 pad4C8[2];
    bool forced;
    u8 pad4CB[6];
    bool hidden;
};
struct Self {
    void *vt;
    Actor *actor;
};
extern "C" {
Matrix func_0060C088(void *);
u128 func_00468E24(const Matrix &, u128);
/* matching device: caller types; the matched definition is "s32 func_00384758(s128 arg0)". */
s32 func_00384758(u128);
/* matching device: caller types; the matched definition is "void func_00384894(s128 from, s128 to, f32 radius)". */
void func_00384894(u128, u128, f32);
/* matching device: caller types; the matched definition is "void func_003794F8(v4si pos, v4si color, f32 size)". */
void func_003794F8(u128, u128, f32);
}

static inline s32 equalWords(u128 a, u128 b)
{
    u64 inverse = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inverse));
    return result;
}

static inline bool operator==(const Name &a, const Name &b)
{
    bool equal = false;
    if (equalWords(a.lo, b.lo))
        equal = equalWords(a.hi, b.hi);
    return equal;
}

static inline u128 point(u128 v)
{
    /* matching device: pack a constant homogeneous lane without conversion. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

static inline u128 world(Node *node)
{
    return func_00468E24(func_0060C088(node->transform), point(node->position));
}

/* matching device: the visibility flags live in a one-byte structure, which keeps the branch form. */
struct Flag { u8 on; };

static inline bool visible(Node *node)
{
    Flag result = {0};
    if (func_00384758(world(node)) && func_00384758(world(node->other)))
        result.on = 1;
    return result.on;
}

static inline bool visible(Joint *joint)
{
    Flag result = {0};
    if (func_00384758(point(joint->position)) && func_00384758(point(joint->parent->position)))
        result.on = 1;
    return result.on;
}

static inline bool visible(Node *node, Self *self)
{
    Flag result = {0};
    if (func_00384758(world(node)) && func_00384758(self->actor->last))
        result.on = 1;
    return result.on;
}

static inline u128 colour(f32 red, f32 green, f32 blue, f32 alpha)
{
    /* matching device: pack the low pair first, without numeric conversion. */
    s128 low = m2c_ee_ppacw_bits(green, red);
    s128 high = m2c_ee_ppacw_bits(alpha, blue);
    return m2c_ee_ppacw(high, low);
}

extern "C" void func_0060C598(Self *self)
{
    if (!self->actor->drawing && !self->actor->forced)
        return;
    if (self->actor->age < 30)
        return;
    if (self->actor->hidden)
        return;
    Object *object = self->actor->object;
    /* matching device: a one-bit field keeps the mask on the combined test. */
    struct { s32 on : 1; } kind = {0};
    kind.on = (Name(object) == Name(D_0071C248) || Name(object) == Name(D_0071C220));
    bool chain = kind.on;
    u32 count;
    if (self->actor->open)
        count = !chain ? self->actor->joints.size() - 2 : self->actor->nodes.size() - 1;
    else
        count = self->actor->nodes.size() - 2;
    for (u32 i = 0; i < count; i++) {
        if (!chain) {
            Node *node = self->actor->nodes.at(i);
            if (visible(node)) {
                func_00384894(world(node), world(node->other), 0.5f);
                func_003794F8(world(node), colour(1, 0, 0, 1), 3.0f);
            }
        } else {
            Joint *joint = self->actor->joints.at(i);
            if (visible(joint))
                func_00384894(point(joint->position), point(joint->parent->position), 0.5f);
        }
    }
    if (!chain) {
        Node *node = self->actor->nodes.at(0);
        if (visible(node))
            func_00384894(self->actor->first, world(node), 0.5f);
        node = self->actor->nodes.at(self->actor->nodes.size() - 2);
        if (visible(node, self)) {
            u128 last = self->actor->last;
            func_00384894(world(node), last, 0.5f);
        }
    }
}
