#include "common.h"
#include "name_compare.h"

typedef int Words __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 holds the homogeneous unit vector. */
register Vec unit asm("vf0");

/* The pose holds three axes and a position. */
struct Matrix { Vec x, y, z, pos; };

struct Piece {
    u8 pad0[0x360];
    void *owner;
    u8 pad364[0x390 - 0x364];
};
struct Model {
    u8 pad0[0x18];
    void *context;
};
struct Launcher {
    u8 pad0[0x20];
    Name key;
    u8 pad40[0x24];
    f32 spread;
};
struct Target {
    u8 pad0[0x20];
    Vec pos;
};
struct Component { u8 body[0xD0]; };
struct State {
    u8 pad0[0x10];
    u8 pieces[4];
    void *owner;
    u8 pad18[0xC];
    Model *model;
    u8 pad28[0x520 - 0x28];
    Component components[4];
    u8 pad860[0x10];
    Launcher *launcher;
    u8 pad874[8];
    s32 shots;
    u8 pad880[9];
    bool ready;
    u8 pad88A[0x8D4 - 0x88A];
    u8 pieceOwner[8];
    Target *target;
};
struct Self {
    void *owner;
    State *state;
};

extern "C" {
extern const Name D_006D1CE0, D_006D1D20;
/* matching device: not const, so that the copy of the name keeps its order with the stores. */
extern Name D_006D1D00;
extern u8 gameRandom[];
extern f32 game_pictureTime;
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
/* matching device: the definition types the last two arguments as pointer and integer. */
void Zenmai_initialize(void *, Model *, const char *, s32, void *);
void Zenmai_show(void *, s32);
void Zenmai_setDirection(void *, f32);
Matrix Puppet_markMatrixByName(Model *, const Name &) throw();
f32 Random_float(void *, f32, f32);
f32 Random_nextFloat(void *);
f32 fastSin(f32);
f32 fastCos(f32);
/* matching device: vector types; the definition uses 128-bit integers. */
Vec enemyGenerator_getThrowVelocity(const Vec *, const Vec *, f32);
void ThrownEnemy_construct(Piece *, void *, const Vec *, const Vec *, const Name *, const Name *, void *, f32, f32);
/* matching device: the result of this call is not used here. */
void GroundGenerator_addThrownEnemy(void *, Piece *);
}

static inline Vec MakeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float words in integer registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Scale(Vec v, f32 s)
{
    return __builtin_mips5900_vmulf(15, v, s, v);
}

static inline Vec Forward(const Matrix &m)
{
    Vec p, t;
    p = __builtin_mips5900_vsub(11, unit, unit, p);
    p = __builtin_mips5900_vaddbc(4, unit, unit, 8, p);
    t = __builtin_mips5900_vmulbc(15, m.x, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y, p, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, m.z, p, 4, t);
}

static inline void Start(Piece *piece, State *state, const Vec &pos, const Vec &velocity, const Name &key,
                         const Name &resource, f32 size, f32 time)
{
    ThrownEnemy_construct(piece, state->model->context, &pos, &velocity, &key, &resource, state->owner, size, time);
}

/* Responds to Generate by launching a thrown enemy from a named mark and to Zenmai by initializing or rotating a
 * winding key. */
extern "C" void GroundGeneratorCommands_onSignal(Self *self, s32, s32, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);
    Name c;

    c = D_006D1CE0;
    if (cmd == c) {
        Launcher *launcher = self->state->launcher;
        Matrix m = Puppet_markMatrixByName(self->state->model, Octaword_fromText(argv[1]));
        Vec velocity;
        Target *target = self->state->target;
        if (target) {
            /* matching device: copy the position as a 128-bit integer and use it as a vector. */
            u128 goalBits = *(const u128 *)&target->pos;
            Vec &goal = *(Vec *)&goalBits;
            if (launcher) {
                f32 zero = 0.0f;
                f32 angle = Random_float(gameRandom, -3.1415927f, 3.1415927f);
                f32 radius = launcher->spread * Random_nextFloat(gameRandom);
                f32 x = fastCos(angle);
                f32 z = fastSin(angle);
                goal = __builtin_mips5900_vadd(15, goal, Scale(MakeVec(x, zero, z, 1.0f), radius), goal);
            }
            velocity = enemyGenerator_getThrowVelocity(&m.pos, &goal, 50.0f);
        } else {
            f32 step = game_pictureTime;
            velocity = Scale(Scale(Forward(m), 20.0f), step);
        }
        Piece *piece = (Piece *)operator new(sizeof(Piece));
        Start(piece, self->state, m.pos, velocity, launcher->key, Name(D_006D1D00), 2.0f, 1.0f);
        State *s = self->state;
        piece->owner = s->pieceOwner;
        s->shots++;
        GroundGenerator_addThrownEnemy(s->pieces, piece);
        self->state->ready = false;
        return;
    }
    Name d;
    d = D_006D1D20;
    if (cmd == d) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], "init") == 0) {
            Zenmai_initialize(&self->state->components[idx], self->state->model, argv[3], atoi(argv[4]), 0);
        } else if (strcmp(argv[2], "rotate") == 0) {
            Zenmai_show(&self->state->components[idx], 1);
            Zenmai_setDirection(&self->state->components[idx], atoff(argv[3]));
        }
    }
}
