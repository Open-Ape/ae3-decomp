#include "common.h"
#include "mmi.h"
typedef unsigned int size_t;

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef int Words __attribute__((vector_size(16)));
/* The builtin compare can move between the stores that clear a name. */
static inline s32 Zero(u128 a)
{
    Words t = __builtin_mips5900_pceqw((Words)a, (Words)(u128)0);
    s32 r;
    /* matching device: reduce the lane masks to one flag, which has no C form. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 v[2];
    Name() { v[0] = 0; v[1] = 0; }
    bool empty() const { return Zero(v[0]) && Zero(v[1]); }
};

struct Matrix {
    Vec x, y, z, w;
    Vec transform(Vec point) const
    {
        Vec v = __builtin_mips5900_vmulbc(15, x, point, 1, point);
        v = __builtin_mips5900_vmaddbc(15, v, y, point, 2, v);
        v = __builtin_mips5900_vmaddbc(15, v, z, point, 4, v);
        return __builtin_mips5900_vmaddbc(15, v, w, point, 8, v);
    }
};

struct Node {
    struct Methods {
        void *pad[3];
        s32 (*bone)(Node *, u128, Matrix *);
    } *vt;
    u8 pad4[0x2C];
    Vec position;
};

/* What to start: the effect, the part it follows and the text of the bone it sits on. */
struct Request {
    Name effect;
    Name part;
    char bone[0x40];
};

/* std::deque with 512-byte blocks. */
struct Iter {
    s32 *cur, *first, *last, **node;
};
static inline size_t buffer_size() { return 128; }
static inline s32 operator-(const Iter &a, const Iter &b)
{
    return s32(buffer_size()) * (a.node - b.node - 1) + (a.cur - a.first) + (b.last - b.cur);
}

inline void *operator new(size_t, void *p) throw() { return p; }

struct Deque;
extern "C" {
u128 func_0035A17C(const char *);
s32 func_0036252C(const void *, Vec, s32, s32, s32, s32, s32, f32);
void func_00441F40(Matrix *);
void func_005D78EC(Deque *, const s32 &);
void func_005D7990(Deque *);
}

struct Deque {
    s32 **map;
    size_t map_size;
    Iter start, finish;
    size_t size() const { return finish - start; }
    void push_front(const s32 &x)
    {
        if (start.cur != start.first) {
            new (start.cur - 1) s32(x);
            --start.cur;
        } else {
            func_005D78EC(this, x);
        }
    }
    void pop_back()
    {
        if (finish.cur != finish.first)
            --finish.cur;
        else
            func_005D7990(this);
    }
};

/* One effect of the list. The mark and direction fields after the names are not used here. */
struct Event {
    Name effect;
    u8 pad20[0x60];
};

/* The ids of the last six effects precede the event list. */
struct Events {
    Deque running;
    s32 pad28;
    s32 count;
    Event event[1];
};

struct Emitter {
    u8 pad0[0x30];
    Events *events;
};

extern "C" void func_0037437C(Emitter *);

/* The first half is read through the reference and the second through the list, which keeps retail's address order. */
static inline bool same(const Events *events, s32 i, const Event &event, const Name &effect)
{
    return EQ128(event.effect.v[0], effect.v[0]) && EQ128(events->event[i].effect.v[1], effect.v[1]);
}

// SeEntityHolder_kick: starts the requested effect for each matching event at the bone, or at the part when it has
// no such bone, and drops the oldest id beyond six. func_0037437C stops all running effects, func_0035A17C packs the
// bone text, func_0036252C starts an effect, func_005D78EC and func_005D7990 are deque::_M_push_front_aux and
// _M_pop_back_aux.
extern "C" void SeEntityHolder_kick(Emitter *self, const Request *request, Node *node)
{
    {
        Name zero;
        if (request->effect.empty())
            func_0037437C(self);
    }

    for (s32 i = 0; i < self->events->count; i++) {
        const Events *events = self->events;
        const Event &event = events->event[i];
        if (same(events, i, event, request->effect)) {
            u128 bone = func_0035A17C(request->bone);
            Matrix matrix;
            func_00441F40(&matrix);
            Vec position;
            if (node->vt->bone(node, bone, &matrix) & 0xFF)
                position = matrix.transform(unit);
            else
                position = node->position;
            Events *list = self->events;
            list->running.push_front(func_0036252C(&list->event[i].effect, position, 0x40, 0x40, 0, 0, 0, 1.0f));
            if (self->events->running.size() > 6)
                self->events->running.pop_back();
        }
    }
}
