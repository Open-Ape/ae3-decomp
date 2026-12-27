#include "game/entity/MGSMetalEntity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef simd::Octaword Name;
typedef float Vec __attribute__((vector_size(16)));
struct Matrix;
struct Entry { Entity *actor; s32 part; };
struct Results { Entry *items; s32 count; u8 pad[8]; };
extern "C" {
extern const char D_006FB480[], D_006FB490[];
extern const s128 D_006FB470; /* "force" */
void Octaword_fromText(Name *, const char *) throw();
void Matrix_construct(Matrix *) throw();
void *Model_getMarks(void *);
/* matching device: pointer parameters instead of integers. */
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
/* matching device: vector and pointer parameters for the full sweep call. */
void FoundObjects_constructInCapsule(Results *, Vec, Vec, f32, MGSMetalEntity *, s32);
void EntityHitList_destruct(Results *);
/* matching device: integer result here. */
s32 mgsMetal_findPlayerPush(s128 *, s128);
Entity *getPlayer();
void MGSMetalEntity_interact(MGSMetalEntity *);
}

/* matching device: the same matrix with every row accessed as a plain quadword, so its stores do not wait
   for other loads. */
struct Rows { s128 x, y, z, w; };
struct Matrix {
    s128 x, y;
    Vec z, w;
    /* matching device: copy row by row so the vector rows stay in VU registers. */
    Matrix &operator=(const Matrix &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec ahead(const Matrix &m, f32 length) { return add(m.w, scale(m.z, length)); }

static inline void find(Matrix &out, Matrix &m, void *model, const Name &name)
{
    void *skeleton = Model_getMarks(model);
    Matrix_construct(&m);
    LocatorSet_getMatrixByName(skeleton, name, &m);
    out = m;
}

/* An identity rotation and a position. */
static inline void translation(Rows &out, Rows &m, s128 t)
{
    Matrix_construct((Matrix *)&m);
    s128 zero = 0;
    s128 row = m2c_ee_pcpyud(m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit)), zero);
    s128 x = m2c_ee_prot3w(row);
    s128 z = m2c_ee_prot3w(x);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.w = (s128)w;
    m.x = x;
    m.y = row;
    m.z = z;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

void MGSMetalEntity_interact(MGSMetalEntity *self)
{
    Matrix first;
    Name name;
    Matrix second;
    Results hits;
    Hit message;
    /* matching device: the position follows the names, so the final name cursor is also its address. */
    struct { Name names[2]; s128 position; } local;
    Name *cursor;
    MGSMetalBody *body = &self->body;
    if (self->body.options & 1) {
        Matrix_construct(&first);
        Octaword_fromText(&name, D_006FB480);
        find(first, second, self->body.model, name);
        Vec start = ahead(first, 20.0f);
        Octaword_fromText(&name, D_006FB490);
        find(first, second, self->body.model, name);
        FoundObjects_constructInCapsule(&hits, start, ahead(first, 20.0f), 15.0f, self, 4);
        for (s32 i = 0; i < hits.count; ++i) {
            Entity *actor = hits.items[i].actor;
            s32 part = hits.items[i].part;
            message.direction = raw(scale(body->direction, 5.0f));
            message.position = (s128)start;
            message.power = 40.0f;
            message.kind = 0;
            message.serial = body->attackSerial;
            actor->onHit(self, part, &message);
        }
        EntityHitList_destruct(&hits);
    }

    for (s32 i = 0; i < 2; ++i) {
        /* The two names are built again on every pass. */
        cursor = local.names;
        Octaword_fromText(cursor, D_006FB480);
        Name *base = cursor;
        ++cursor;
        Octaword_fromText(cursor, D_006FB490);
        ++cursor;
        Matrix_construct(&second);
        find(second, first, body->model, base[i]);
        Vec start = second.w;
        FoundObjects_constructInCapsule(&hits, start, ahead(second, 23.0f), 9.0f, self, 4);
        for (s32 j = 0; j < hits.count; ++j) {
            Entity *actor = hits.items[j].actor;
            /* The original takes the part from the outer index. */
            s32 part = hits.items[i].part;
            message.direction = ((Rows &)second).z;
            message.position = (s128)start;
            message.power = 20.0f;
            message.kind = 0;
            message.serial = body->attackSerial;
            actor->onHit(self, part, &message);
        }
        EntityHitList_destruct(&hits);
    }

    if (mgsMetal_findPlayerPush((s128 *)cursor, body->position)) {
        Entity *player = getPlayer();
        ForcePart *force = (ForcePart *)player->query(D_006FB470);
        translation((Rows &)second, (Rows &)first, local.position);
        force->push(second, 3);
    }
}
