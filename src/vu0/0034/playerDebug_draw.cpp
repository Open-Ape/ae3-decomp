/* Per-frame debug line of the character under the camera, then one update of every queued debug shape. */
#include "common.h"
#include "game/entity/parts.h"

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
extern bool preference_hideAll, preference_showAll, preference_status_console;
extern DebugView *playerDebug;
extern const char D_00711750[], D_007118F0[], D_00711920[], D_00711928[];
extern const Digits D_007118C8;
extern s128 D_007118E0; /* "player" */
Component *Player_getCostume(Actor *);
void *debugConsoles_get();
/* matching device: typed pointers replace the definition's void * result and s32 * argument. */
s32 *DebugConsoles_getConsole(void *, s32);
void Console_moveTo(s32 *, s32, s32);
void Console_print(s32 *, const char *, ...);
Entity *getPlayer();
/* matching device: typed pointer for the definition's void * argument. */
s32 PlayerBody_canBeHit(Body *, s32);
/* matching device: the caller tests the whole word, so the result is s32; the definition returns u8. */
s32 playerDebug_isShown(s32);
void *PlayerBody_getMotion(Body *);
void MotionLayers_printState(void *);
void playerDebug_deleteShapes();
}

static inline bool enabled(bool requested)
{
    return (requested || preference_showAll) && !preference_hideAll;
}

extern "C" void playerDebug_draw()
{
    Actor *actor = playerDebug->actor;
    Component *component = Player_getCostume(actor);
    if (!component)
        return;
    State *state = component->state;
    Body *body = actor->body;
    s32 *line = DebugConsoles_getConsole(debugConsoles_get(), 2);
    if (enabled(preference_status_console)) {
        Console_moveTo(line, 12, 404);
        /* const matters: reads of the copy may then pass the stack argument stores. */
        const Digits digits = D_007118C8;
        s32 index = ((PlayerPart *)getPlayer()->query(D_007118E0))->actionGroup();
        Vec pos = setY(body->position, body->height);
        /* Both lanes are rotated down before the first float conversion call. */
        Vec yLane = rotateY(pos);
        Vec zLane = rotateZ(pos);
        Console_print(line, D_007118F0, digits.at[index], index + 1, getX(pos), getX(yLane), getX(zLane),
                      state ? state->getName().c_str() : D_00711928,
                      state && state->parent ? state->parent->getName().c_str() : D_00711750,
                      PlayerBody_canBeHit(body, 0) ? D_00711750 : D_00711920);
        if (playerDebug_isShown(0)) {
            Console_moveTo(line, 12, 388);
            MotionLayers_printState(PlayerBody_getMotion(body));
        }
    }
    DebugView *view = playerDebug;
    for (ShapeIterator it = view->begin(); it != view->end(); ++it)
        (*it)->update();
    playerDebug_deleteShapes();
}
