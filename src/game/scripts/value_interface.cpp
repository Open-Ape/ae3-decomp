/*
 * Values that a script can move: include/game/scripts/value_interface.h says who has one and what the script writes. The
 * owner calls update once in each field and then reads the value.
 */
#include "game/scripts/value_interface.h"
#include "game/entity.h"
#include "game/entity/parts.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Floats Floats;

/* The functions of a red-black tree (std::map<std::string, bool>). */
struct TreeNode {
    s32 color;
    TreeNode *parent, *left, *right;
};

struct Tree {
    TreeNode *header;
    s32 count;
};

/* A std::string is a pointer to its letters; its header of 12 bytes stands in front of them. */
struct String {
    char *text;
} __attribute__((aligned(16)));

struct EffectNumber {
    u16 number, serial;
};

extern "C" {
extern f32 game_pictureTime;                      /* seconds of this field */
extern const u128 D_0071DED0;               /* "Trigger" */
extern const char D_0071DEE0[];             /* "kickEffect" */
extern const char D_0071DF60[];             /* "self reqDst" */
extern Tree valueInterface_commands;        /* the names that func_name can have */
extern u8 valueInterface_commandsReady;

simd::Octaword Octaword_fromText(const char *text);
Entity *entities_find(const simd::Octaword *name);
/* Starts an effect at a place. */
EffectNumber *effects_playAt(EffectNumber *result, const simd::Octaword *effect, u128 position);
/* One field of the spring. */
void ValueSpring_update(ValueSpring *spring);
/* Sets the velocity of the spring. */
void ValueSpring_setVelocity(ValueSpring *spring, simd::Vector velocity);
f32 Vector_dot(Floats a, Floats b);      /* dot product of x, y and z */
f32 simd_Vector_get(u128 v, s32 i);           /* number i of a vector */
u128 simd_Vector_with(u128 v, s32 i, f32 f);   /* the vector with another number i */

void valueInterface_fillCommands();
void string_constructWithCString(String *self, const void *text, const void *allocator);
void string_Rep_M_dispose(void *header, void *allocator);
void allocator_destruct_Char(void *allocator);
void allocator_destruct_base_Char(String *self);
void *malloc_alloc_allocate(u32 size);              /* memory for a node */
void tree_clear_StringBool(Tree *tree);             /* deletes all nodes */
void tree_freeHeader_StringBool(Tree *tree);             /* gives the header back */
}

struct TreeIterator {
    TreeNode *node;
    TreeIterator() {}
    TreeIterator(const TreeIterator &other) : node(other.node) {}
};

extern "C" TreeIterator valueInterface_findCommand(Tree *tree, const String *name);

inline void *operator new(u32, void *place) throw() { return place; }

/* One number of a vector: v[i] can be read and written. */
struct Lanes;
struct Lane {
    Lanes *const vector;
    const s32 index;
    Lane(Lanes *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const;
    f32 get() const;
    void operator=(f32 f) const;
    void write(f32 f) const;                /* the same without a call */
    u128 set(f32 f) const;                  /* returns the new vector */
    void operator=(const Lane &other) const { *this = other.get(); }
    bool operator>(const Lane &other) const { return f32(*this) > f32(other); }
    bool operator<(const Lane &other) const { return f32(*this) < f32(other); }
};

struct Lanes {
    u128 quad;
    Lane operator[](s32 i) { return Lane(this, i); }
};

static inline Lanes &lanes(simd::Vector &v) { return (Lanes &)v; }

inline Lane::operator f32() const
{
    u128 shifted;
    /* matching device: the shift amount register needs three instructions before it can be written. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
    f32 f;
    /* matching device: the low word goes to the floating-point unit without a conversion. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(shifted));
    return f;
}

inline f32 Lane::get() const { return simd_Vector_get(vector->quad, index); }
inline void Lane::operator=(f32 f) const { vector->quad = simd_Vector_with(vector->quad, index, f); }

inline u128 Lane::set(f32 f) const { return vector->quad = simd_Vector_with(vector->quad, index, f); }

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: the low word goes to the floating-point unit without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats scale(Floats v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

static inline u128 pair(f32 low, f32 high)
{
    u128 packed;
    /* matching device: packs the words of two floats without memory in between. */
    asm("ppacw %0,%1,%2" : "=r"(packed) : "r"(high), "r"(low));
    return packed;
}

static inline simd::Vector vectorOf(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pair(x, y);
    u128 zw = pair(z, w);
    simd::Vector v;
    v.quad = (u128)m2c_ee_ppacw(zw, xy);
    return v;
}

static inline simd::Vector vectorHighFirst(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw = pair(z, w);
    u128 xy = pair(x, y);
    simd::Vector v;
    v.quad = (u128)m2c_ee_ppacw(zw, xy);
    return v;
}

static inline bool isSame(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}


/* (x, 0, 0, 0). By reference: without that the callers would jump to the function that they call last, which retail does
 * not. */
static inline simd::Vector vectorOfX(const f32 &x)
{
    return vectorOf(x, 0.0f, 0.0f, 0.0f);
}

/* 1 if the script wants the event at this ValueEventMoment. */
s32 ValueEvent::happensAt(s32 moment)
{
    return (u32)moments >> (moment - 1) & 1;
}

/* Switches the trigger of the object on. "kickEffect" also starts the effect where the object is. */
void ValueEvent::fire()
{
    Entity *object = entities_find(&entity);
    if (object) {
        TriggerPart *trigger = (TriggerPart *)object->query(D_0071DED0);
        if (trigger)
            trigger->set(true);
    }

    simd::Octaword kick = Octaword_fromText(D_0071DEE0);
    if (isSame(name, kick)) {
        Entity *place = entities_find(&entity);
        if (place) {
            EffectNumber number;
            simd::Octaword effectName = Octaword_fromText((const char *)&effect);
            effects_playAt(&number, &effectName, place->position);
        }
    }
}

extern "C" bool valueInterface_isCommand(const simd::Octaword *name)
{
    simd::Octaword letters = *name;
    u8 place[16] __attribute__((aligned(16)));
    String key;
    u8 allocator[16];
    TreeIterator end;
    u8 cleanup[16];
    if (!valueInterface_commandsReady) {
        valueInterface_fillCommands();
        valueInterface_commandsReady = 1;
    }
    string_constructWithCString(&key, &letters, allocator);
    TreeIterator *found = new (place) TreeIterator(valueInterface_findCommand(&valueInterface_commands, &key));
    end.node = valueInterface_commands.header;
    s32 differs = (s32)found->node ^ (s32)valueInterface_commands.header;
    string_Rep_M_dispose(key.text - 12, cleanup);
    allocator_destruct_Char(cleanup);
    allocator_destruct_base_Char(&key);
    return differs != 0;
}

/* The vector with another number i: the same as simd_Vector_with, written into the caller. */
static inline u128 insertLane(u128 v, s32 i, f32 f)
{
    typedef long long Pairs __attribute__((vector_size(16)));
    i *= 4;
    s32 shift = 16 - i;
    Pairs mask = (Pairs)(s128)0xFFFFFFFFu;
    Pairs word;
    /* matching device: the bits of the float without a conversion. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(f), "r"(mask));
    /* matching device: turns the mask and the number to their place. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %1,%1,%1\n\tqfsrv %0,%0,%0" : "+r"(mask), "+r"(word) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pairs)(s128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pairs)v, mask), word);
}

static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    /* matching device: the instruction that the EE has for it. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: the instruction that the EE has for it. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

inline void Lane::write(f32 f) const { vector->quad = insertLane(vector->quad, index, f); }

/* Between the two values of reqLim. */
void ValueInterface::limit()
{
    if (isLimited) {
        for (u32 i = 0; i < 4; ++i)
            lanes(value)[i].write(smaller(larger(lanes(value)[i], lanes(lowest)[i]), lanes(highest)[i]));
    }
}

/* The value is what the watched roller handle says: how far it is turned. */
void ValueInterface::followRoller()
{
    s32 nothing = 0;
    s32 firstHalf = emptyNameAsm4(roller.lo);
    simd::Octaword *name = &roller;
    /* matching device: the address of the name is made between the two comparisons. */
    asm("" : : "r"(name));
    if (firstHalf)
        nothing = emptyNameAsm4(roller.hi) != 0;
    s32 watches;
    /* matching device: the compiler would leave out this step and test the opposite. */
    asm("xori %0,%1,1" : "=r"(watches) : "r"(nothing), "r"(name));
    if (watches) {
        Entity *handle = entities_find(name);
        if (handle) {
            TriggerPart *trigger = (TriggerPart *)handle->query(D_0071DED0);
            if (trigger)
                lanes(value)[0] = trigger->value;
        }
    }
}

void ValueInterface::loop()
{
    if (isLooped) {
        for (u32 i = 0; i < 4; ++i) {
            if (lanes(value)[i] < 0.0f)
                lanes(value)[i] = lanes(value)[i] + lanes(period)[i];
            else if (lanes(value)[i] > lanes(period)[i])
                lanes(value)[i] = lanes(value)[i] - lanes(period)[i];
        }
    }
}

static inline bool reaches(f32 before, f32 now, const simd::Vector &level)
{
    return before != getX(level) && now == getX(level);
}

static inline bool leaves(f32 before, f32 now, const simd::Vector &level)
{
    return before == getX(level) && now != getX(level);
}

/* Fires the events for the way of x from before to now. Only the first moment that fits counts for each event. */
void ValueInterface::fireEvents(f32 before, f32 now)
{
    for (s32 i = 0; i < eventCount; ++i) {
        ValueEvent *event = events[i];
        if (event) {
            bool happens = false;
            if (before == 0 && now != 0) {
                if (event->happensAt(VALUE_LEAVES_ZERO))
                    happens = true;
            } else if (before != 0 && now == 0) {
                if (event->happensAt(VALUE_BECOMES_ZERO))
                    happens = true;
            } else if (reaches(before, now, highest)) {
                if (event->happensAt(VALUE_REACHES_HIGHEST))
                    happens = true;
            } else if (leaves(before, now, highest)) {
                if (event->happensAt(VALUE_LEAVES_HIGHEST))
                    happens = true;
            } else if (before < event->level && now >= event->level) {
                if (event->happensAt(VALUE_RISES_TO_LEVEL))
                    happens = true;
            } else if (now < event->level && before >= event->level)
                happens = event->happensAt(VALUE_FALLS_BELOW_LEVEL);
            if (happens)
                event->fire();
        }
    }
}

static inline f32 wholePart(f32 x)
{
    f32 whole;
    /* matching device: keeps the whole number in a register of the floating-point unit. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    return whole;
}

static inline f32 remainder(f32 x, f32 period) { return x - wholePart(x / period) * period; }

static const f32 PI = 3.14159274f;

/* The same angle between -pi and pi. */
static inline f32 wrapAngle(f32 x)
{
    return x < 0.0f ? remainder(x - PI, 2.0f * PI) + PI : remainder(x + PI, 2.0f * PI) - PI;
}

void ValueInterface::update()
{
    u128 before = value.quad;
    if (spring) {
        ValueSpring_update(spring);
        value.quad = spring->position.quad;
    } else {
        value = add((Floats)before, scale(velocity, game_pictureTime));
    }

    if (hasTarget) {
        /* a number that has passed its target stops there */
        for (u32 i = 0; i < 4; ++i) {
            if (lanes(velocity)[i] > 0.0f) {
                if (lanes(value)[i] > lanes(target)[i]) {
                    lanes(value)[i] = lanes(target)[i];
                    lanes(velocity)[i] = 0.0f;
                }
            } else if (lanes(velocity)[i] < 0.0f) {
                if (lanes(value)[i] < lanes(target)[i]) {
                    lanes(value)[i] = lanes(target)[i];
                    lanes(velocity)[i] = 0.0f;
                }
            }
        }
    }

    if (isAngle) {
        for (u32 i = 0; i < 4; ++i)
            lanes(value)[i] = wrapAngle(lanes(value)[i]);
    }

    followRoller();
    limit();
    loop();
    fireEvents(getX(before), getX(value));
}

void ValueInterface::print(const char *)
{
}

void ValueInterface::drawDebug()
{
}

void ValueInterface::dropTarget()
{
    hasTarget = false;
}

void ValueInterface::reqLim(simd::Vector lowest, simd::Vector highest)
{
    this->highest = highest;
    this->lowest = lowest;
    isLimited = true;
}

void ValueInterface::reqLoop(simd::Vector period)
{
    this->period = period;
    isLooped = true;
}

void ValueInterface::reqLim(f32 lowest, f32 highest)
{
    reqLim(vectorOfX(lowest), vectorOfX(highest));
}

void ValueInterface::reqDst(f32 target, f32 time)
{
    hasTarget = true;
    u128 changed = lanes(this->target)[0].set(target);
    velocity = scale(subtract((Floats)changed, value), 1.0f / time);
}

void ValueInterface::reqVelocity(f32 velocity)
{
    reqVelocity(vectorOfX(velocity));
}

void ValueInterface::reqVelocity(simd::Vector velocity)
{
    if (!spring)
        this->velocity = velocity;
    else
        ValueSpring_setVelocity(spring, velocity);
}

bool ValueInterface::hasArrived()
{
    Floats way = subtract(target, value);
    return __builtin_sqrtf(Vector_dot(way, way)) <= 0.00001f;
}

void ValueInterface::reqImm(simd::Vector value)
{
    this->value = value;
    limit();
}

void ValueInterface::reqDst(simd::Vector target, f32 time)
{
    hasTarget = true;
    this->target = target;
    velocity = scale(subtract(target, value), 1.0f / time);
    print(D_0071DF60);
}

void ValueInterface::keepAsAngle()
{
    isAngle = true;
}

void ValueInterface::reset()
{
    lowest = vectorHighFirst(0.0f, 0.0f, 0.0f, 0.0f);
    isAngle = false;
    target = vectorHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    lowest = vectorHighFirst(0.0f, 0.0f, 0.0f, 0.0f);
    simd::Octaword none;
    none.lo = 0;
    none.hi = 0;
    roller.hi = none.hi;
    roller.lo = none.lo;
    isLimited = false;
    isLooped = false;
    highest = vectorHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    period = vectorHighFirst(1.0f, 1.0f, 1.0f, 1.0f);
    spring = 0;
    velocity = vectorHighFirst(0.0f, 0.0f, 0.0f, 0.0f);
    hasTarget = false;
}

void ValueInterface::addSpring(ValueSpring *spring)
{
    this->spring = spring;
}

void ValueInterface::watchRoller(simd::Octaword roller)
{
    this->roller = roller;
}

void ValueInterface::addEvent(const simd::Octaword &name, const simd::Octaword &entity, const simd::Octaword &effect,
                              u8 moments, f32 level)
{
    simd::Octaword n = name, o = entity, e = effect;
    ValueEvent *event = new ValueEvent;
    event->level = level;
    event->name = n;
    event->entity = o;
    event->effect = e;
    event->moments = moments;
    events[eventCount++] = event;
}

void ValueInterface::clearEvents()
{
    eventCount = 0;
    for (s32 i = 0; i < MOST_EVENTS; ++i)
        events[i] = 0;
}

void ValueInterface::deleteEvents()
{
    for (s32 i = 0; i < eventCount; ++i)
        ::operator delete(events[i]);
    eventCount = 0;
}

ValueInterface::ValueInterface(simd::Vector start)
{
    value = start;
    clearEvents();
    reset();
}

ValueInterface::ValueInterface(f32 start)
{
    value = vectorOf(start, 0.0f, 0.0f, 0.0f);
    clearEvents();
    reset();
}

ValueInterface::~ValueInterface()
{
    if (spring) {
        ::operator delete(spring);
        spring = 0;
    }
    deleteEvents();
}

/* Has a constructor as the allocators of the C++ library: it keeps the last call below a call and no jump. */
struct TreeAllocator {
    char unused;
    TreeAllocator() {}
    TreeAllocator(const TreeAllocator &) {}
    void giveBack(Tree *tree) { tree_freeHeader_StringBool(tree); }
};

/* Makes and deletes the names of the commands when the program starts and ends. */
extern "C" void valueInterface_initializeCommands(s32 begins, s32 priority)
{
    if (((priority ^ 0xFFFF) | (begins ^ 1)) == 0) {
        Tree *tree = &valueInterface_commands;
        tree->header = 0;
        tree->header = (TreeNode *)malloc_alloc_allocate(0x18);
        tree->count = 0;
        tree->header->color = 0;
        tree->header->parent = 0;
        tree->header->left = tree->header;
        tree->header->right = tree->header;
    }
    if (((priority ^ 0xFFFF) | begins) == 0) {
        Tree *tree = &valueInterface_commands;
        tree_clear_StringBool(tree);
        TreeAllocator().giveBack(tree);
    }
}

extern "C" void valueInterface_initialize()
{
    valueInterface_initializeCommands(1, 0xFFFF);
}

extern "C" void valueInterface_finish()
{
    valueInterface_initializeCommands(0, 0xFFFF);
}
