#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    s128 operator=(f32 f) const;
};
struct Point {
    s128 q;
    Point() {}
    Point(s128 v) : q(v) {}
    Lane operator[](s32 i) { return Lane(this, i); }
};

/* A throw under constant gravity, solved by func_00105E98. */
struct Throw {
    f32 start, end, time, peak, gravity, speed;
    Throw() : start(0.0f), end(0.0f), time(0.0f), peak(0.0f), gravity(98.0f), speed(0.0f) {}
};

struct Name { s128 part[2]; };
struct Node { u8 pad[0x20]; s128 position; };
struct Nodes;

/* The spawned object and the part it returns for a name. Only the used slots are named. */
struct Part;
struct PartTable { void *pad[7]; void (*start)(Part *); };
struct Part { PartTable *table; };
struct Item;
struct ItemTable { void *pad[2]; Part *(*find)(Item *, s128); };
struct Item { ItemTable *table; };

extern "C" {
extern const char D_006B9C28[], D_006B9C38[], D_006B9C40[], D_006B9C48[];
extern const s128 D_006B9BF0;
extern u8 D_006B9938[];
extern Nodes *D_00649D60;
s32 sprintf(char *, const char *, ...);
/* matching device: the definition returns the name by value; the result address is spelled out here. */
void Octaword_fromText(Name *, const char *);
void *entities_find_0020B130(const Name *);
/* matching device: the definition names only the first argument; the name to find is passed on in a1. */
Node *func_0027240C(Nodes *, const Name *);
s128 func_0044BD80(s128, s32, f32);
void func_00105E98(Throw *, s32);
/* matching device: the definition takes the unused third argument as a word and the vectors as float
   vectors; here they are an address and 128-bit values in the same registers. */
Item *EnemyEntity_create(const Name *, const char *, void *, s128, s128, s128);
void *_Znwj(u32);
void EnemyJumpMoveEntity_construct(void *, Item *, s128, s128, const Throw *);
}

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline s128 Lane::operator=(f32 f) const
{
    return p->q = func_0044BD80(p->q, index, f);
}

/* matching device: same decode as m2c_ee_vec4_bits, with the low pair packed first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Node *find(const char *text)
{
    Nodes *nodes = D_00649D60;
    Name name;
    Octaword_fromText(&name, text);
    return func_0027240C(nodes, &name);
}

/* Look for the first of `count` numbered enemies that does not exist yet, spawn it at the point of
   the group and throw it to the target of the group. */
extern "C" void func_0010B974(const char *group, s32 count, const char *kind, f32 height)
{
    char name[32], targetName[32], pointName[32];
    
    s32 i;
    for (i = 0; i < count; i++) {
        sprintf(name, D_006B9C28, group, i);
        sprintf(targetName, D_006B9C38, group, D_006B9C40);
        sprintf(pointName, D_006B9C38, group, D_006B9C48);
        Name key;
        Octaword_fromText(&key, name);
        if (!entities_find_0020B130(&key))
            break;
    }
    if (i == count)
        return;
    Node *targetNode = find(targetName);
    Node *pointNode = find(pointName);
    Point target(targetNode->position);
    Point point(pointNode->position);
    Throw motion;
    motion.end = target[1];
    motion.start = point[1];
    motion.peak = point[1] + height;
    func_00105E98(&motion, 2);
    Vec distance = __builtin_mips5900_vsub(15, (Vec)target.q, (Vec)point.q, (Vec)target.q);
    distance = __builtin_mips5900_vmulf(15, distance, 1.0f / motion.time, distance);
    Point velocity((s128)distance);
    s128 direction = packLowFirst(0.0f, 0.0f, 1.0f, 0.0f);
    s128 scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
    velocity[1] = 0.0f;
    Name key;
    Octaword_fromText(&key, name);
    Item *item = EnemyEntity_create(&key, kind, D_006B9938, point.q, direction, scale);
    Part *part = item->table->find(item, D_006B9BF0);
    part->table->start(part);
    EnemyJumpMoveEntity_construct(_Znwj(0xB0), item, point.q, velocity.q, &motion);
}
