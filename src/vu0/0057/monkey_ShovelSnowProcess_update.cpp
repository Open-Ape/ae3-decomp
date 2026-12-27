/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};
inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

union Name {
    struct { s128 lo, hi; } part;
    char text[32];
};
struct NameData { s128 lo, hi; };
struct KeyTimes { f32 times[8]; s32 count; };
struct Rows {
    v4si x, y, z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct ScaleMatrix {
    Vec r[4];
    ScaleMatrix() {}
    /* matching device: copy the three scale rows and supply the last row from vf0. */
    ScaleMatrix(const ScaleMatrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = unit;
    }
};
struct Matrix { s128 r[4]; };

struct Model { u8 pad[0x40]; s128 position; };
struct Owner { void *vt; s32 id; u8 pad8[0xC]; Model *model; };
/* matching device: the integer vector types let the positions load across the float stores. */
struct Mark { u8 pad[0x20]; s128 position; u8 pad30[0x10]; Vec size; };
struct Player { u8 pad[0x30]; Vec position; };
struct Action {
    void *vt;
    Owner *owner;
    Mark *mark;
    f32 rate, length, event, timer;
    u8 thrown;
};

extern bool preference_hideAll, preference_monkey_debug;
struct Random;
extern "C" {
extern Random gameRandom;
extern f32 game_pictureTime;
extern const NameData D_00708850, D_00708870, D_00708890, D_007088B0;
u32 Random_nextPositive(Random *);
s32 Puppet_setMotion(Model *, const NameData *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
void Puppet_setRate(Model *, s32, f32);
void MotionTriggers_construct(KeyTimes *, const NameData *);
void Puppet_setDirection(Model *, Vec);
Matrix Puppet_markMatrixByName(Model *, const NameData *);
Player *getPlayer();
Vec randomHorizontalDirection();
void *ThrownStone_create(NameData *, const NameData *, s128, Vec, s32);
void Matrix_construct(void *) throw();
void Matrix_multiply(Matrix *, const void *, const void *) throw();
void DbgDraw_addBox(DbgDraw *, const Matrix *, s128, s32) throw();
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 t) { return __builtin_mips5900_vmulf(15, a, t, a); }

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], p, 1, (Vec)m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], p, 8, p);
}

/* The stores go through a union with the text, so they stay behind the loads of the call's arguments. */
static inline void clear(NameData &name)
{
    ((Name *)&name)->part.lo = 0;
    ((Name *)&name)->part.hi = 0;
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Rows Translate(s128 t)
{
    Rows m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline ScaleMatrix Scale(s128 s)
{
    ScaleMatrix m;
    Matrix_construct(&m);
    Vec v = (Vec)s;
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    /* matching device: finish the temporary as well as its returned copy. */
    m.r[3] = unit;
    return result;
}

static inline bool debugShown() { return preference_monkey_debug && !preference_hideAll; }
static inline s32 isPaused(s32 flags) { flags = (flags >> 1) & 1; return (u8)flags; }
static inline s32 coin() { s32 v = Random_nextPositive(&gameRandom); v &= 1; return (u8)v; }
static inline void drawBox(const Rows &a, const ScaleMatrix &b, s128 color)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    DbgDraw_addBox(&GetD_0072C6E0(), &r, color, 0);
}

/* Throws a snowball at the marked box: plays one of two throws, then sends the ball toward a point near the player. */
extern "C" s32 monkey_ShovelSnowProcess_update(Action *self, s32 flags)
{
    Owner *owner = self->owner;
    Model *model = owner->model;
    if (isPaused(flags))
        return 1;
    NameData name;
    KeyTimes keys;
    if (self->timer < 0.0f) {
        if (coin())
            name = D_00708850;
        else
            name = D_00708870;
        if (Puppet_setMotion(model, &name, 1, 0, 0.0f))
            Puppet_applyMotions(model);
        self->length = Puppet_getMotionLength(model, 0, 0) / self->rate;
        Puppet_setRate(model, 0, self->rate);
        MotionTriggers_construct(&keys, &name);
        self->event = keys.times[0] / self->rate;
        self->timer = 0.0f;
        Vec toMark = sub((Vec)self->mark->position, (Vec)model->position);
        self->thrown = 0;
        Puppet_setDirection(model, toMark);
    } else {
        self->timer += game_pictureTime;
        if (!(self->timer < self->event)) {
            if (!(self->timer < self->length))
                return 2;
            if (!self->thrown) {
                name = D_00708890;
                Matrix hand = Puppet_markMatrixByName(model, &name);
                Vec point = transform(hand, unit);
                Vec size = (Vec)self->mark->size;
                size = __builtin_mips5900_vmove(15, scale(size, 0.5f), size);
                Vec half = size;
                const Mark *mark = self->mark;
                /* matching device: load the box center after the half size is ready. */
                asm("" : "+r"(mark) : "j"(half));
                Vec center = (Vec)mark->position;
                Vec low = sub(center, half);
                Vec high = add(center, half);
                const Player *player = getPlayer();
                /* matching device: reload the low corner before the player position. */
                asm("" : "+r"(player) : "j"(low));
                Vec goal = player->position;
                goal = __builtin_mips5900_vmax(15, goal, low, low);
                goal = __builtin_mips5900_vmini(15, goal, high, goal);
                goal = add(goal, scale(randomHorizontalDirection(), 5.0f));
                s32 id = owner->id;
                clear(name);
                ThrownStone_create(&name, &D_007088B0, (s128)point, goal, id);
                self->thrown = 1;
            }
        }
    }
    if (debugShown())
        drawBox(Translate(self->mark->position), Scale((s128)self->mark->size), pack(1.0f, 0.0f, 0.0f, 1.0f));
    return 0;
}
