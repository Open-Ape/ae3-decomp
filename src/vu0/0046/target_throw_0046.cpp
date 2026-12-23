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
extern const char D_006BDF70[], D_006BDF78[], D_006BDF80[], D_006BDF88[];
extern const s128 D_006BDF60;
extern u8 D_006BD2E0[];
extern Nodes *D_00649D60;
s32 sprintf(char *, const char *, ...);
void Octaword_fromText(Name *, const char *);
Node *func_0027240C(Nodes *, const Name *);
s128 func_0044BD80(s128, s32, f32);
void func_00105E98(Throw *, s32);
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

/* Spawn the named item at its point and throw it to its target. */
extern "C" void func_004695BC(void *, const char *name)
{
    char targetName[32], pointName[32];
    sprintf(targetName, D_006BDF78, name, D_006BDF70);
    sprintf(pointName, D_006BDF78, name, D_006BDF80);
    Node *targetNode = find(targetName);
    Node *pointNode = find(pointName);
    Point target(targetNode->position);
    Point point(pointNode->position);
    Throw motion;
    motion.end = target[1];
    motion.start = point[1];
    motion.peak = point[1] + 40.0f;
    func_00105E98(&motion, 2);
    Vec distance = __builtin_mips5900_vsub(15, (Vec)target.q, (Vec)point.q, (Vec)target.q);
    distance = __builtin_mips5900_vmulf(15, distance, 1.0f / motion.time, distance);
    Point velocity((s128)distance);
    s128 direction = packLowFirst(0.0f, 0.0f, 1.0f, 0.0f);
    s128 scale = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
    velocity[1] = 0.0f;
    Name key;
    Octaword_fromText(&key, name);
    Item *item = EnemyEntity_create(&key, D_006BDF88, D_006BD2E0, point.q, direction, scale);
    Part *part = item->table->find(item, D_006BDF60);
    part->table->start(part);
    EnemyJumpMoveEntity_construct(_Znwj(0xB0), item, point.q, velocity.q, &motion);
}
