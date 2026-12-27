#include "common.h"
#include "name_compare.h"
typedef unsigned int size_t;

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name {
    u128 v[2];
    Name() { v[0] = 0; v[1] = 0; }
    bool empty() const { return sameNameAsm2(v[0], 0) && sameNameAsm2(v[1], 0); }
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
u128 quadword_fromText(const char *);
s32 sound_playAt(const void *, Vec, s32, s32, s32, s32, s32, f32);
void Matrix_construct(Matrix *);
void deque_pushFrontAux_SeHandle(Deque *, const s32 &);
void deque_popBackAux_SeHandle(Deque *);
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
            deque_pushFrontAux_SeHandle(this, x);
        }
    }
    void pop_back()
    {
        if (finish.cur != finish.first)
            --finish.cur;
        else
            deque_popBackAux_SeHandle(this);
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

extern "C" void SeEntityHolder_stopAll(Emitter *);

/* The first half is read through the reference and the second through the list, which keeps retail's address order. */
static inline bool same(const Events *events, s32 i, const Event &event, const Name &effect)
{
    return sameName(event.effect.v[0], effect.v[0]) && sameName(events->event[i].effect.v[1], effect.v[1]);
}

// SeEntityHolder_kick: starts the requested effect for each matching event at the bone, or at the part when it has
// no such bone, and drops the oldest id beyond six. SeEntityHolder_stopAll stops all running effects, quadword_fromText packs the
// bone text, sound_playAt starts an effect, deque_pushFrontAux_SeHandle and deque_popBackAux_SeHandle are deque::_M_push_front_aux and
// _M_pop_back_aux.
extern "C" void SeEntityHolder_kick(Emitter *self, const Request *request, Node *node)
{
    {
        Name zero;
        if (request->effect.empty())
            SeEntityHolder_stopAll(self);
    }

    for (s32 i = 0; i < self->events->count; i++) {
        const Events *events = self->events;
        const Event &event = events->event[i];
        if (same(events, i, event, request->effect)) {
            u128 bone = quadword_fromText(request->bone);
            Matrix matrix;
            Matrix_construct(&matrix);
            Vec position;
            if (node->vt->bone(node, bone, &matrix) & 0xFF)
                position = matrix.transform(unit);
            else
                position = node->position;
            Events *list = self->events;
            list->running.push_front(sound_playAt(&list->event[i].effect, position, 0x40, 0x40, 0, 0, 0, 1.0f));
            if (self->events->running.size() > 6)
                self->events->running.pop_back();
        }
    }
}
