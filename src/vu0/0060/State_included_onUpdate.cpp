/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    s128 x, y, z;
    Vec w;
};
struct Block { s128 rows[4]; };

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct MessagePipePart;
struct Body {
    u8 pad0[0x400];
    Name name;
    u8 pad420[0x2B0];
    Block vectorMap;
};
struct Owner {
    u8 pad0[0x14];
    Body *body;
};
struct StateBase {
    const void *table;
    u8 pad4[0x3C];
    bool active;
    f32 timer;
    u8 pad48[8];
};
struct State_included {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x28];
    f32 timer;
    u8 pad44[0xC];
    s128 offset;
};

extern "C" {
extern const s128 D_0071B9C0; /* MajinPipe */
extern const char D_0071B1A8[]; /* waiting_ */
extern const char D_0071B2B8[]; /* warpout */
extern const char State_waiting_for_inrange_vtable[];
void Timer_advance(f32 *, f32);
void shortShake_getOffset(s128 *, f32, f32);
void Matrix_construct(Matrix *);
Entity *getGenie();
void MajinPipe_sendWarpout(MessagePipePart *);
s32 messagePipe_sendToEntity(const Name *, const Name *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(StateBase *, const Name &);
void Timer_set(f32 *, f32);
void EntityState_changeTo(State_included *, StateBase *);
}

static inline void translate(Matrix &out, Matrix &m, s128 position)
{
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

static inline MessagePipePart *findPipe()
{
    Entity *entry = getGenie();
    return entry ? (MessagePipePart *)entry->query(D_0071B9C0) : 0;
}

static inline void wait(State_included *self)
{
    StateBase *next = (StateBase *)::operator new(sizeof(StateBase));
    Name name;
    Octaword_fromText(&name, D_0071B1A8);
    EntityState_construct_base(next, name);
    next->table = State_waiting_for_inrange_vtable;
    Timer_set(&next->timer, 0.0f);
    next->active = false;
    EntityState_changeTo(self, next);
}

extern "C" void State_included_onUpdate(State_included *self)
{
    Timer_advance(&self->timer, 1.0f);
    shortShake_getOffset(&self->offset, self->timer, 0.5f);
    Body *body = self->owner->body;
    Matrix m, work;
    translate(m, work, self->offset);
    body->vectorMap.rows[0] = m.x;
    body->vectorMap.rows[1] = m.y;
    body->vectorMap.rows[2] = m.z;
    body->vectorMap.rows[3] = (s128)m.w;
    if (!findPipe()) {
        wait(self);
        return;
    }
    if (self->timer > 1.0f) {
        MajinPipe_sendWarpout(findPipe());
        Name name = self->owner->body->name;
        {
            Name key;
            Octaword_fromText(&key, D_0071B2B8);
            messagePipe_sendToEntity(&name, &key);
        }
        wait(self);
    }
}
