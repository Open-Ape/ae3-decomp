#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 a, b; };
struct Matrix { s128 rows[4]; };
struct Ids { s32 v[9]; };
struct Model { u8 gap0[0x114]; f32 blend; };
/* Virtual tables are read through plain structs; the first slot returns a type number. */
struct Found { struct Table { s32 (*type)(Found *); } *vt; };
struct Finder { struct Table { void *gap[2]; Found *(*find)(Finder *, s128); } *vt; };

/* Position, delay and effect fields are inferred from the movement and effect calls. */
struct Actor {
    u8 gap0[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[8];
    u8 busy, gap79[0x67];
    Model *model;
    u8 gapE4[0xC];
    s128 position, direction;
    u8 gap110[0x10];
    f32 dt;
    u8 gap124[0x3CC];
    s128 *first, *end;
    u8 gap4F8[0x286C];
    u8 trail[0x6C];
    s128 key;
};

extern "C" {
extern u8 D_00698E48[];
extern const Ids D_006BDB38;
extern s128 D_006BDB60;
extern const char D_006BDB70[], D_006BDB78[], D_006BDB80[], D_006BDB98[];
s32 func_00105B30(s32 *, s32);
int sprintf(char *, const char *, ...);
void func_0010EFE0(Model *, const char *);
void func_00104470(Actor *, s32);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);
s32 func_0036F508(void *, s32, s32);
f32 func_001062DC(s128);
f32 func_001044B8(Actor *, s32);
void func_001043E8(Actor *, s32, s32);
f32 func_001084EC(s128);
s32 func_0010E7F0(Model *, s32);
f32 func_0010F7FC(Model *, s32);
f32 func_0010F78C(Model *, s32);
s32 func_00468528(Actor *);
s32 func_00108314();
s32 func_00108378(s128);
Finder *func_00221644();
s128 func_001063BC(s128);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0035AB88(Name *, const char *);
void func_0023920C(Name *, const char *, s128, s128, Actor *);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_00468E24(Matrix *, s128);
}

static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Scale(s128 a, f32 s) { return (s128)__builtin_mips5900_vmulf(15, (Vec)a, s, (Vec)a); }

/* Starts an effect ten units above the actor and ten units along a direction. */
static inline void Emit(Actor *p, Name *name, const char *effect, s128 direction)
{
    s128 origin = p->position;
    origin = Add(origin, func_0044BD3C(0.0f, 10.0f, 0.0f, 0.0f));
    origin = Add(origin, Scale(direction, 10.0f));
    func_0035AB88(name, D_006BDB78);
    func_0023920C(name, effect, origin, direction, p);
}

/* Builds a rotation about the Y axis. */
static inline void Turn(Matrix *out, Matrix *work, f32 angle)
{
    func_00441F40(work);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = func_0044BD3C(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    work->rows[0] = x;
    work->rows[1] = y;
    work->rows[2] = z;
    work->rows[3] = w;
    *out = *work;
}

static inline const s128 &At(s128 *first, s32 index) { return first[index]; }

extern "C" void func_004653BC(Actor *p)
{
    char text[16];
    Ids ids;
    /* The unused names keep the 32-byte gap that retail leaves before each effect name. */
    Name gap0, name0;
    Matrix a, b;
    Name gap1, name1, gap2, name2;
    s32 state = -1;
    if (!p->busy && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        ids = D_006BDB38;
        sprintf(text, D_006BDB70, func_00105B30(ids.v, 9) + 1);
        p->model->blend = 0.3f;
        func_0010EFE0(p->model, text);
        func_00104470(p, 1);
        func_0010A744(p->trail, 1);
        func_0010A73C(p->trail, 1);
        break;
    case 1:
        if (func_001044B8(p, 1) >= 0.5f) {
            func_00104470(p, 1);
            Finder *finder = func_00221644();
            Found *found = finder->vt->find(finder, D_006BDB60);
            if (found && found->vt->type(found) != 0x1C && func_0036F508(D_00698E48, 0, 270) < 100) {
                s128 direction = func_001063BC(p->position);
                Emit(p, &name0, D_006BDB98, direction);
                Turn(&a, &b, 0.4f);
                s128 left = func_00468E24(&a, direction);
                Emit(p, &name1, D_006BDB80, left);
                Turn(&b, &a, -0.4f);
                s128 right = func_00468E24(&b, direction);
                Emit(p, &name2, D_006BDB80, right);
            }
        }
        /* fall through */
    case 2:
        s32 index = func_0036F508(D_00698E48, 0, p->end - p->first);
        p->key = At(p->first, index);
        if (func_001062DC(p->position) < 35.0f && func_001044B8(p, 0) >= 0.5f)
            func_001043E8(p, 3, 1);
        f32 distance = func_001084EC(p->position);
        if (distance != 0.0f && distance <= 50.0f)
            func_001043E8(p, 3, 1);
        if (func_0010E7F0(p->model, 0)
            || func_0010F7FC(p->model, 0) - func_0010F78C(p->model, 0) < 2.0f * p->dt)
            func_001043E8(p, func_00468528(p), 1);
        else if (func_00108314() && func_00108378(p->position))
            func_001043E8(p, 4, 1);
        break;
    }
}
