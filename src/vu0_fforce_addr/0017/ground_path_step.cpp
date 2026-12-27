/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations and -fforce-addr orders the constant and field addresses. */
#include "common.h"
#include "game/enemies/enemy_Move2.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z, pos; };
struct Hit {
    Vec point, normal;
    u8 pad[12];
    bool hit;
};
union Block { Name name; s128 half[2]; char text[32]; };

/* matching device: writing through the union orders the name stores against the later loads. */
static inline void put(Name &out, const Name &in)
{
    Block *block = (Block *)&out;
    block->half[0] = in.lo;
    block->half[1] = in.hi;
}

/* matching device: a type of its own gives each passed name a separate stack slot. */
struct Key {
    s128 lo, hi;
    Key(const Name &n)
    {
        Name copy;
        put(copy, n);
        lo = copy.lo;
        hi = copy.hi;
    }
};
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of effects_playWithMatrix. */
struct Handle {
    s16 index, id;
    Handle(const Handle &h) : index(h.index), id(h.id) {}
};

/* Layouts inferred from the path update and the ground test. */
struct Body { u8 pad[0x40]; s128 position; };
struct Param { u8 pad[0x254]; s32 id; };
struct Actor {
    u8 pad00[0x10];
    Param *param;
    Body *body;
    u8 pad18[0xAC - 0x18];
    f32 damage; /* of the last hit; GroundEnemy_onHit sets it */
    u8 padB0[0x200 - 0xB0];
    Matrix place;
};
struct Owner { u8 pad[8]; Actor *actor; };

struct DebugDraw;
extern "C" void DbgDraw_construct(DebugDraw *) throw();

/* The debug drawing context, built on first use (guard D_0072C6C8). */
struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &GetD_0072C6E0()
{
    static DebugDraw s;
    return s;
}

extern "C" {
extern bool preference_enemy_debug, preference_hideAll;
extern const Name D_006CE620, D_006CE640, D_006CE660;
void Puppet_setPosition(Body *, const Vec *);
void Puppet_setDirection(Body *, Vec);
const Name *enemy_getCenterMarkName();
Matrix Puppet_markMatrixByName(Body *, const Name *);
Hit LineHit_construct(Vec, Vec, void *, s32, s32);
void DbgDraw_addLine(DebugDraw *, Vec, Words, Vec, Words);
void dropItems(const Vec *, s32, s32, s32);
/* matching device: the result is returned by value and the name is passed as the copy above. */
Handle effects_playWithMatrix(const Key &, const Matrix *);
s32 sound_playAt(const Name *, Vec, s32, s32, s32, s32, s32, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 *attrVolumes_find(Vec);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: extract the rotated low word. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((Words)v)));
    return y;
}

static inline Words pack(f32 x, f32 y)
{
    Words r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Words vector(f32 x, f32 y, f32 z, f32 w)
{
    Words lo = pack(x, y);
    Words hi = pack(z, w);
    return __builtin_mips5900_ppacw(hi, lo);
}

static inline bool debugShown()
{
    return preference_enemy_debug && !preference_hideAll;
}

/* More damage than this gives the large effect. */
#ifdef VERSION_SCPS_15096
#define STRONG_HIT 10.0f
#else
#define STRONG_HIT 11.0f
#endif

/* Moves the body along its segment and stops it when it meets a surface. */
extern "C" s32 enemy_Move2_updateBusy(enemy_Move2 *self, void *machine)
{
    if ((self->time += self->speed) > 1.0f) {
        self->time = 1.0f;
        if (!self->hold)
            return 0;
    }
    f32 t = self->time;
    Body *body = ((Owner *)self->owner)->actor->body;
    s128 saved = body->position;
    Vec pos = add(scale(*(Vec *)&self->from, 1.0f - t), scale(*(Vec *)&self->to, t));
    Puppet_setPosition(body, &pos);
    Puppet_setDirection(((Owner *)self->owner)->actor->body, sub(*(Vec *)&self->from, *(Vec *)&self->to));
    if (self->collide) {
        Matrix m = Puppet_markMatrixByName(((Owner *)self->owner)->actor->body, enemy_getCenterMarkName());
        Vec d = sub(m.pos, *(Vec *)&self->last);
        Hit hit = LineHit_construct(sub(*(Vec *)&self->last, scale(normalize(d), 5.0f)), m.pos, 0, 0, 0);
        if (debugShown()) {
            DebugDraw &draw = GetD_0072C6E0();
            Words red = vector(1.0f, 0.0f, 0.0f, 1.0f);
            Vec end = add(m.pos, scale(normalize(d), 50.0f));
            DbgDraw_addLine(&draw, m.pos, red, end, vector(0.0f, 1.0f, 0.0f, 1.0f));
        }
        if (hit.hit) {
            if (self->snap && getY(hit.normal) > 0.7f)
                /* matching device: copy the position as an integer quadword. */
                *(s128 *)(Vec *)&self->last = *(s128 *)&m.pos;
            Vec mark = add(hit.point, scale(hit.normal, 15.0f));
            dropItems(&mark, 0, ((Owner *)self->owner)->actor->param->id, 0);
            Matrix n = Puppet_markMatrixByName(((Owner *)self->owner)->actor->body, enemy_getCenterMarkName());
            Owner *owner = (Owner *)self->owner;
            Handle h = owner->actor->damage > STRONG_HIT
                ? effects_playWithMatrix(Key(D_006CE620), &owner->actor->place)
                : effects_playWithMatrix(Key(D_006CE640), &owner->actor->place);
            Name name;
            put(name, D_006CE660);
            sound_playAt(&name, n.pos, 64, 64, 0, 0, 0, 1.0f);
            Puppet_setPosition(((Owner *)self->owner)->actor->body, (Vec *)&saved);
            enemy_ActionMachine_dispatch(machine, 2);
        } else {
            Matrix n = Puppet_markMatrixByName(((Owner *)self->owner)->actor->body, enemy_getCenterMarkName());
            s32 *p = attrVolumes_find(n.pos);
            if (p && !*p)
                enemy_ActionMachine_dispatch(machine, 2);
        }
        /* matching device: copy the position as an integer quadword. */
        *(s128 *)(Vec *)&self->last = *(s128 *)&m.pos;
    }
    return 0;
}
