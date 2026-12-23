#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the node lookups, the hit list and the message passed to the seventh virtual
   function. Field names are guesses. */
typedef float Vec __attribute__((vector_size(16)));
struct Matrix;
struct Name;
struct Self;
struct Message {
    s128 direction, point;
    f32 strength;
    s128 key;
    s64 serial;
};
struct Actor { s32 (**vt)(Actor *, Self *, s32, Message *); };
struct Entry { Actor *actor; s32 part; };
struct Results { Entry *items; s32 count; u8 pad[8]; };
struct Receiver { void (**vt)(Receiver *, const Matrix &, s32); };
struct Registry { Receiver *(**vt)(Registry *, s128); };
struct Node {
    s128 position, axis;
    u8 pad20[0x1D8];
    s64 serial;
    u8 pad200[4];
    void *model;
};
struct Self {
    u8 pad[0x60];
    Node node;
    u8 pad268[0x74];
    s32 flags;
};

extern "C" {
extern const char D_006FB480[], D_006FB490[];
extern const s128 D_006FB470;
void func_0035AB88(Name *, const char *) throw();
void func_00441F40(Matrix *) throw();
void *func_00268AA4(void *);
/* matching device: pointer parameters instead of integers. */
s32 func_002564AC(void *, const Name &, Matrix *);
/* matching device: vector and pointer parameters for the full sweep call. */
void func_0028565C(Results *, Vec, Vec, f32, Self *, s32);
void func_0044BE94(Results *);
/* matching device: integer result here. */
s32 func_002C5EC0(s128 *, s128);
/* matching device: the result is used as a pointer. */
Registry *func_00221644();
void func_005491A0(Self *);
}

struct Name {
    s128 lo, hi;
};

/* matching device: the same matrix with every row accessed as a plain quadword, so its stores do not wait
   for other loads. */
struct Rows { s128 x, y, z, w; };
struct Matrix {
    s128 x, y;
    Vec z, w;
    /* matching device: copy row by row so the vector rows stay in VU registers. */
    Matrix &operator=(const Matrix &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec ahead(const Matrix &m, f32 length) { return add(m.w, scale(m.z, length)); }

static inline void find(Matrix &out, Matrix &m, void *model, const Name &name)
{
    void *skeleton = func_00268AA4(model);
    func_00441F40(&m);
    func_002564AC(skeleton, name, &m);
    out = m;
}

/* An identity rotation and a position. */
static inline void translation(Rows &out, Rows &m, s128 t)
{
    func_00441F40((Matrix *)&m);
    s128 zero = 0;
    s128 row = m2c_ee_pcpyud(m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit)), zero);
    s128 x = m2c_ee_prot3w(row);
    s128 z = m2c_ee_prot3w(x);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.w = (s128)w;
    m.x = x;
    m.y = row;
    m.z = z;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

void func_005491A0(Self *self)
{
    Matrix first;
    Name name;
    Matrix second;
    Results hits;
    Message message;
    /* matching device: the position follows the names, so the final name cursor is also its address. */
    struct { Name names[2]; s128 position; } local;
    Name *cursor;
    Node *node = &self->node;
    if (self->flags & 1) {
        func_00441F40(&first);
        func_0035AB88(&name, D_006FB480);
        find(first, second, self->node.model, name);
        Vec start = ahead(first, 20.0f);
        func_0035AB88(&name, D_006FB490);
        find(first, second, self->node.model, name);
        func_0028565C(&hits, start, ahead(first, 20.0f), 15.0f, self, 4);
        for (s32 i = 0; i < hits.count; ++i) {
            Actor *actor = hits.items[i].actor;
            s32 part = hits.items[i].part;
            message.direction = raw(scale((Vec)node->axis, 5.0f));
            message.point = (s128)start;
            message.strength = 40.0f;
            message.key = 0;
            message.serial = node->serial;
            actor->vt[6](actor, self, part, &message);
        }
        func_0044BE94(&hits);
    }

    for (s32 i = 0; i < 2; ++i) {
        /* The two names are built again on every pass. */
        cursor = local.names;
        func_0035AB88(cursor, D_006FB480);
        Name *base = cursor;
        ++cursor;
        func_0035AB88(cursor, D_006FB490);
        ++cursor;
        func_00441F40(&second);
        find(second, first, node->model, base[i]);
        Vec start = second.w;
        func_0028565C(&hits, start, ahead(second, 23.0f), 9.0f, self, 4);
        for (s32 j = 0; j < hits.count; ++j) {
            Actor *actor = hits.items[j].actor;
            /* The original takes the part from the outer index. */
            s32 part = hits.items[i].part;
            message.direction = ((Rows &)second).z;
            message.point = (s128)start;
            message.strength = 20.0f;
            message.key = 0;
            message.serial = node->serial;
            actor->vt[6](actor, self, part, &message);
        }
        func_0044BE94(&hits);
    }

    if (func_002C5EC0((s128 *)cursor, node->position)) {
        Registry *registry = func_00221644();
        Receiver *receiver = registry->vt[2](registry, D_006FB470);
        translation((Rows &)second, (Rows &)first, local.position);
        receiver->vt[0](receiver, second, 3);
    }
}
