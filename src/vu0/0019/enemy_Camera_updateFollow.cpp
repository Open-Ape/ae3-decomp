/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Point { u128 q; };
struct Name { u128 lo, hi; };

/* Replaces the Y lane while keeping X, Z and W. */
static inline Vec withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline Vec lengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(Vec v)
{
    f32 square;
    /* matching device: extract the low word of the squared distance. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(lengthSquared(v)));
    return __builtin_sqrtf(square);
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* Layouts inferred from the handle lookups, distance limits and virtual calls. */
struct Matrix { Vec x, y, z, pos; };
struct Body { u8 pad[0x40]; Point position; };
struct Entry { u8 pad[0x30]; Point position; };
struct Handle { Entry *ptr; s32 generation; };
struct Sight;
struct SightOps {
    void *unused[3];
    s32 (*test)(Sight *, const Point *, const Point *);
};
struct Sight { SightOps *ops; };
struct State {
    u8 pad[0x1C];
    bool flag, active;
};
struct Actor {
    void *unused;
    Entity *object;
    u8 pad8[8];
    Sight *sight;
    u8 pad14[8];
    Body *body;
    u8 pad20[0x10];
    Matrix matrix;
    u8 pad70[0x380 - 0x70];
    u8 trace[0x46A - 0x380];
    bool moving;
    u8 pad46B[0x628 - 0x46B];
    State state;
    u8 pad646[0x660 - 0x646];
    u8 heading[0x758 - 0x660];
    Handle origin, target;
    u8 pad768[8];
    Point goal;
    u8 pad780[0x7B0 - 0x780];
    Name name;
    u8 pad7D0[8];
    f32 away, delay;
    u8 pad7E0[4];
    f32 speed;
    u8 pad7E8[0x970 - 0x7E8];
    u8 effect[4];
};

extern "C" {
extern f32 game_pictureTime;
extern u8 preference_enemy_debug, preference_hideAll;
extern const s128 D_006D25E0; /* "enemy" */
extern const Name D_006D26F0;
Entry *EntityHandle_get(Handle *);
u128 enemy_CameraLook_getForward(void *);
void SightSensor_update(State *, const Point *, const Point *, const Point *);
s32 zak_kiz_Machine_dispatch(void *, s32);
s32 EffectHandle_isAlive(void *);
Matrix *Puppet_getMatrix(Body *);
void enemyEffect_playWithMatrix(void *, const Name *, const Matrix *, s32);
void enemyEffect_updateMatrix(void *, const Matrix *);
Entity *enemy_next(Entity *);
u128 NavMover_limit(void *, u128);
u128 cameraEnemy_findGroundBelow(const Point *, f32);
}

static inline bool matches(const Name *name, Actor *self)
{
    return sameName(name->lo, self->name.lo) && sameName(name->hi, self->name.hi);
}

/* Follows the target, gives up after three seconds beyond 65 units, and while following the player alerts the enemies
 * of the same area and requests Generation when a place is allowed. */
extern "C" s32 enemy_Camera_updateFollow(Actor *self, void *task)
{
    State *state = &self->state;
    bool flag = false;
    if (preference_enemy_debug)
        flag = !preference_hideAll;
    self->state.flag = flag;
    self->state.active = true;
    Name key;
    struct { Point origin, position, heading; } frame;
    Handle *target = &self->target;
    frame.origin = EntityHandle_get(&self->origin)->position;
    frame.position = self->body->position;
    frame.heading.q = enemy_CameraLook_getForward(self->heading);
    SightSensor_update(state, &frame.position, &frame.heading, &frame.origin);
    self->goal = EntityHandle_get(target)->position;

    f32 distance = length(withY(sub((Vec)EntityHandle_get(target)->position.q, (Vec)self->body->position.q), 0.0f));
    if (distance < 55.0f) {
        self->away = 0.0f;
        self->moving = false;
        self->speed = 60.0f;
    } else if (distance > 65.0f) {
        self->moving = false;
        self->speed = 0.0f;
        self->away += game_pictureTime;
        if (self->away > 3.0f)
            zak_kiz_Machine_dispatch(task, 6);
    } else {
        self->moving = true;
        self->away = 0.0f;
    }

    if (self->origin.ptr == self->target.ptr) {
        void *effect = self->effect;
        if (!EffectHandle_isAlive(effect)) {
            key = D_006D26F0;
            enemyEffect_playWithMatrix(effect, &key, Puppet_getMatrix(self->body), 3);
        }
        enemyEffect_updateMatrix(effect, &self->matrix);
        Entity *obj = 0;
        while ((obj = enemy_next(obj))) {
            if (obj == self->object)
                continue;
            EnemyPart *enemy = (EnemyPart *)obj->query(D_006D25E0);
            if (matches((const Name *)enemy->place(), self))
                enemy->virtual_34();
        }
        self->delay -= game_pictureTime;
        if (self->sight && self->delay < 0.0f) {
            Point start; Vec dir;
            Point point;
            Vec flat = withY(sub((Vec)EntityHandle_get(target)->position.q, (Vec)self->body->position.q), 0.0f);
            /* matching device: keep the squared length and the result in one variable, so it stays in vf3. */
            dir = __builtin_mips5900_vmul(15, flat, flat, flat);
            dir = __builtin_mips5900_vaddbc(11, dir, dir, 2, dir);
            dir = __builtin_mips5900_vaddbc(15, dir, dir, 4, dir);
            f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, dir, 1));
            dir = __builtin_mips5900_vmulf(15, flat, inv, dir);
            Vec aim = add((Vec)self->body->position.q, scale(dir, 20.0f));
            point.q = (u128)aim;
            if (sameName(NavMover_limit(self->trace, point.q), point.q)) {
                Point *end = &point;
                end->q = cameraEnemy_findGroundBelow(end, 100.0f);
                Point *from = &start;
                Vec st = add(add((Vec)self->body->position.q, pack(0.0f, 13.0f, 0.0f, 0.0f)), scale(dir, 10.0f));
                start.q = (u128)st;
                if ((u8)self->sight->ops->test(self->sight, from, end))
                    zak_kiz_Machine_dispatch(task, 5);
            }
        }
    }
    return 0;
}
