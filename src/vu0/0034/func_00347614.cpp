/* Per-frame debug line of the character under the camera, then one update of every queued debug shape. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the accesses below. */
struct Name {
    s128 text;
    const char *c_str() const { return (const char *)this; }
};

struct Shape {
    virtual void v0();
    virtual void update();
};

struct ShapeIterator {
    Shape **at;
    ShapeIterator(Shape **p) : at(p) {}
    Shape *operator*() const { return *at; }
    ShapeIterator &operator++() { ++at; return *this; }
};
static inline bool operator!=(const ShapeIterator &a, const ShapeIterator &b) { return a.at != b.at; }

struct Body {
    u8 pad[0x20];
    Vec position;
    u8 pad30[0x2C];
    f32 height;
};

struct Actor {
    u8 pad[0x40];
    Body *body;
};

struct State {
    u8 pad[0x10];
    Name name;
    u8 pad20[4];
    State *parent;
    Name getName() const { return name; }
};

struct Component {
    u8 pad[0x24];
    State *state;
};

struct DebugView {
    Actor *actor;
    s32 active;
    s32 pad8;
    Shape **first;
    Shape **last;
    ShapeIterator begin() { return ShapeIterator(first); }
    ShapeIterator end() { return ShapeIterator(last); }
};

struct Selector {
    virtual void v0();
    virtual s32 index();
};
struct Player {
    virtual void v0();
    virtual void v1();
    virtual Selector *find(s128 name);
};

/* The nine-digit text is copied as one object. */
struct Digits { char at[10]; };

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec rotateY(Vec v) { return (Vec)__builtin_mips5900_prot3w((Words)v); }
static inline Vec rotateZ(Vec v) { return (Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(__int128_t)0); }

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: insert the height without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)lo);
}

extern "C" {
extern bool D_006354E0, D_006354E1, D_006354F2;
extern DebugView *D_00697238;
extern const char D_00711750[], D_007118F0[], D_00711920[], D_00711928[];
extern const Digits D_007118C8;
extern s128 D_007118E0;
Component *func_0033F144(Actor *);
void *func_0015BDE0();
/* matching device: typed pointers replace the definition's void * result and s32 * argument. */
s32 *func_0015BA58(void *, s32);
void func_0015BE88(s32 *, s32, s32);
void func_0015BE30(s32 *, const char *, ...);
Player *func_00221644();
/* matching device: typed pointer for the definition's void * argument. */
s32 func_0033D2A4(Body *, s32);
/* matching device: the caller tests the whole word, so the result is s32; the definition returns u8. */
s32 func_00346D54(s32);
void *func_00344D90(Body *);
void func_0031BC90(void *);
void func_0034735C();
}

static inline bool enabled(bool requested)
{
    return (requested || D_006354E1) && !D_006354E0;
}

extern "C" void func_00347614()
{
    Actor *actor = D_00697238->actor;
    Component *component = func_0033F144(actor);
    if (!component)
        return;
    State *state = component->state;
    Body *body = actor->body;
    s32 *line = func_0015BA58(func_0015BDE0(), 2);
    if (enabled(D_006354F2)) {
        func_0015BE88(line, 12, 404);
        /* const matters: reads of the copy may then pass the stack argument stores. */
        const Digits digits = D_007118C8;
        s32 index = func_00221644()->find(D_007118E0)->index();
        Vec pos = setY(body->position, body->height);
        /* Both lanes are rotated down before the first float conversion call. */
        Vec yLane = rotateY(pos);
        Vec zLane = rotateZ(pos);
        func_0015BE30(line, D_007118F0, digits.at[index], index + 1, getX(pos), getX(yLane), getX(zLane),
                      state ? state->getName().c_str() : D_00711928,
                      state && state->parent ? state->parent->getName().c_str() : D_00711750,
                      func_0033D2A4(body, 0) ? D_00711750 : D_00711920);
        if (func_00346D54(0)) {
            func_0015BE88(line, 12, 388);
            func_0031BC90(func_00344D90(body));
        }
    }
    DebugView *view = D_00697238;
    for (ShapeIterator it = view->begin(); it != view->end(); ++it)
        (*it)->update();
    func_0034735C();
}
