#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the transformed origin. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Layout inferred from the matrix lookups, hit arrays and virtual calls. */
struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z, pos; };
struct Ray { u8 pad[0x2C]; u8 hit; };
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
};
struct Obj;
struct Target;
struct VTable {
    u8 pad[12];
    s32 (*lookup)(Target *, s128, Matrix *);
    u8 gap[4];
    void (*touch)(Target *, Obj *, s32, s32, Vec);
    s32 (*notify)(Target *, Obj *, s32, Message *);
};
struct Target { VTable *vt; u8 pad[0x2C]; Vec position; };
struct Entry { Target *target; s32 part; };
struct List { Entry *items; s32 count; u8 active; };
struct Node {
    u8 pad[0x220];
    s128 direction;
    u8 pad230[0x30];
    u8 query[0x80];
    s128 end, start;
    u8 pad300[0x3C8];
    s64 serial;
    u8 pad6D0[0x24];
    u32 flags;
    u8 pad6F8[8];
    s32 state;
    u8 gap704[4];
    s32 mode;
#ifdef VERSION_SCPS_15096
    u8 pad70C[0x47];
#else
    u8 pad70C[0x4B];
#endif
    u8 disabled;
};
struct Obj { u8 pad[0x70]; Node node; };

extern "C" {
extern const Name D_00700B00, D_00700B20, D_00700B40;
extern const s128 D_00700B60, D_00700B70;
void func_002E5A84(void *, Node *);
void func_002E30AC(Node *);
Matrix func_00277E6C(Node *, const Name &);
void func_0028552C(List *, Vec, f32, Obj *, s32);
void func_0028565C(List *, Vec, Vec, f32, Obj *, s32);
void func_0044BE94(List *);
void func_00441F40(Matrix *);
void func_0028FFB0(Ray *, Vec, Vec, Target *, f32, s32, s32);
}

static inline Vec origin(const Matrix &m)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.x, unit, 1, m.x);
    a = __builtin_mips5900_vmaddbc(15, a, m.y, unit, 2, m.y);
    a = __builtin_mips5900_vmaddbc(15, a, m.z, unit, 4, m.z);
    return __builtin_mips5900_vmaddbc(15, a, m.pos, unit, 8, m.pos);
}

static inline f32 getW(s128 v)
{
    s128 lane = m2c_ee_prot3w(m2c_ee_pcpyud(v, 0));
    f32 w;
    /* matching device: extract the rotated low word without conversion. */
    asm("sll %0,%1,0" : "=r"(w) : "r"(lane));
    return w;
}

static inline Vec point(s128 v)
{
    /* matching device: set W while preserving the position lanes. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), v);
}

struct Contact {
    Matrix other;
    Ray ray;
    Message msg;

    void notifyTarget(Obj *self, Node *node, List &hits, const Matrix &m,
                      Vec start, f32 strength, const s128 &lookupKey, s32 i)
    {
        Target *t = hits.items[i].target;
        func_00441F40(&other);
        if (!(u8)t->vt->lookup(t, lookupKey, &other))
            other.pos = t->position;
        func_0028FFB0(&ray, m.pos, other.pos, t, 0.0f, 0, 0);
        if (!ray.hit) {
            msg.direction = node->direction;
            msg.position = (s128)start;
            msg.strength = strength;
            msg.key = 0;
            msg.serial = node->serial;
            s32 part = hits.items[i].part;
            t->vt->notify(t, self, part, &msg);
        }
    }
};

extern "C" void func_00551238(Obj *self)
{
    Node *node = &self->node;
    func_002E5A84(node->query, node);
    Matrix m;
    Name key;
    if (self->node.state != 15 && !self->node.disabled) {
        key = D_00700B00;
        new (&m) Matrix(func_00277E6C(node, key));
        Vec temp = origin(m);
        /* matching device: reuse the key address register for the low half. */
        register s128 lo asm("t7") = D_00700B20.lo;
        s128 hi = D_00700B20.hi;
        /* matching device: prepare the model argument between the key loads and stores. */
        Node *arg;
        asm("move %0,%[model]" : "=r"(arg), "+r"(lo), "+r"(hi) : [model] "r"(node));
        key.lo = lo;
        key.hi = hi;
        /* matching device: keep the first origin in vf2 until both halves are stored. */
        asm("" : "+m"(key) : "j"(temp) : "vf1");
        /* matching device: reuse the previous key pointer register across the lookup. */
        register Vec first asm("s0") = temp;
        new (&m) Matrix(func_00277E6C(arg, key));
        Vec second = origin(m);
        Vec sum = __builtin_mips5900_vadd(15, second, first, second);
        Vec mid = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
        List nearby;
        func_0028552C(&nearby, mid, 10.0f, self, 1);
        for (s32 i = 0; i < nearby.count; ++i) {
            Target *t = nearby.items[i].target;
            t->vt->touch(t, self, 0, nearby.items[i].part, mid);
        }
        func_0044BE94(&nearby);
    }
    func_002E30AC(node);
    if (node->flags & 0x400) {
        key = D_00700B40;
        new (&m) Matrix(func_00277E6C(node, key));
        List hits;
        Contact contact;
        List swept;
        if (node->flags & 0x20000) {
            Vec start = point(node->start);
            f32 radius = getW(node->start);
            f32 strength = getW(node->end);
            func_0028552C(&hits, start, radius, self, 4);
            for (s32 i = 0; i < hits.count; ++i) {
                contact.notifyTarget(self, node, hits, m, start, strength, D_00700B60, i);
            }
            func_0044BE94(&hits);
        } else if (!node->mode) {
            Vec end = point(node->end);
            Vec start = point(node->start);
            f32 strength = getW(node->end);
            f32 radius = getW(node->start);
            func_0028565C(&swept, start, end, radius, self, 4);
            for (s32 i = 0; i < swept.count; ++i) {
                contact.notifyTarget(self, node, swept, m, start, strength, D_00700B70, i);
            }
            func_0044BE94(&swept);
        }
    }
}
