#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: reading the height as a word lets it move past the plain float stores at 0x250 and 0x254, while
   the union members at 0x240, 0x244 and 0x24C stay ahead of it. */
union Word { f32 f; s32 i; };
/* Layouts inferred from the wall run, the camera call and the exit test. */
struct Handler { s32 fn, delta; };
struct Actor {
    u8 pad[0x10];
    f32 f10, f14;
    u8 pad18[8];
    u128 pos, previous, next;
    f32 f50, f54;
    u8 pad58[4];
    f32 y, oldY, nextY;
    u8 pad68[0x200 - 0x68];
    f32 f200, f204;
    u8 pad208[8];
    u128 f210, f220, f230;
    Word f240, f244;
    u8 pad248[4];
    Word f24C;
    f32 f250, f254;
    u8 pad258[0x3D0 - 0x258];
    u8 sound[0x464 - 0x3D0];
    f32 scale;
};
struct Wall {
    u8 pad[0x80];
    Vec normal;
    s32 contacts;
};
struct Blend { f32 time, duration, start; s32 word; };
struct Self {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Wall *wall;
    Handler next;
    u8 pad38[8];
#ifdef VERSION_SCPS_15096
    u128 velocity;
    f32 side;
    s32 framesLeft;
    f32 speed;
#else
    u128 origin, velocity;
    f32 side, speed;
#endif
    u8 pad68[4];
    f32 slipping;
    s32 cameraDelay;
    u8 pad74[4];
    s32 stepDelay;
    u8 pad7C[4];
    Blend height;
};
struct Camera;
struct CameraMethods { u8 pad[0xC]; void (*turn)(Camera *, s32, s128, f32); };
struct Camera { CameraMethods *methods; };

extern "C" {
extern f32 D_00635484, D_00635488;
extern const Handler D_0070D300;
extern const char D_0070D308[], D_0070D320[];
u128 func_0047DACC(u128, f32);
/* matching device: the vector is passed as an integer quadword; the matched definition takes a float vector. */
f32 func_0044C3A8(u128);
f32 func_00331948(Blend *);
/* matching device: the camera type replaces the plain pointer of the matched definition. */
Camera *func_0032161C();
s32 func_003439A0(Actor *, s32);
void func_00349B50(void *, const char *);
void func_003482C0(void *, void *, s32, const char *, f32);
s32 func_00351218(Self *);
}

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* The compiler needs a named value when a vector is read as 128 bits. */
static inline u128 bits(Vec v) { return (u128)v; }

/* matching device: read the low vector word as a float. */
static inline f32 getX(u128 v) { f32 x; __asm__("sll %0,%1,0" : "=r"(x) : "r"(v)); return x; }

/* Y is a float in most places and the height word in one. */
template <typename T>
static inline u128 setY(u128 v, T y)
{
    Words low;
    /* matching device: insert Y while retaining the low word of the input. */
    __asm__("pextlw %0,%2,%1" : "=r"(low) : "r"(v), "r"(y));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)low);
}

static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline u128 cross(u128 a, Vec b)
{
    return bits(__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, b), b, (Vec)a));
}

static inline u128 squared(u128 v)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return bits(__builtin_mips5900_vaddbc(15, d, d, 4, d));
}

static inline u128 normalize(u128 v)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, (Vec)v, inverse, (Vec)v);
    return bits(d);
}

static inline u128 scale(u128 v, f32 f) { return bits(__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v)); }
static inline f32 length(u128 v) { return __builtin_sqrtf(getX(squared(v))); }

static inline u128 position(Actor *actor) { return setY(actor->pos, actor->y); }

static inline void place(Actor *actor, u128 pos)
{
    actor->previous = actor->next = actor->pos = func_0047DACC(pos, 0.0f);
    actor->f10 = actor->f14 = 0.0f;
    actor->oldY = actor->nextY = actor->y = func_0044C3A8(pos);
    actor->f50 = actor->f54 = 0.0f;
}

static inline void setVelocity(Actor *actor, u128 v)
{
    actor->f220 = actor->f230 = actor->f210 = func_0047DACC(v, 0.0f);
    actor->f200 = actor->f204 = 0.0f;
}

extern "C" s32 func_005942BC(Self *self)
{
    Actor *actor = self->actor;
    u128 along = normalize(setY(cross((u128)self->wall->normal, up()), 0.0f));
    Blend *height = &self->height;
    bool slipped = false;
    u128 velocity = scale(scale(along, self->side), self->speed);
    self->velocity = velocity;
    u128 scaled = scale(velocity, actor->scale);
    setVelocity(actor, scaled);
    f32 r = func_0044C3A8(scaled);
    actor->f24C.f = r;
    actor->f244.f = 0.0f;
    actor->f240.f = 0.0f;
    u128 pos = setY(position(actor), self->height.word);
    actor->f254 = r;
    actor->f250 = r;
    place(actor, pos);
    func_00331948(height);
    if (--self->cameraDelay == 0) {
        Camera *camera = func_0032161C();
        camera->methods->turn(camera, 0, 0, 0.0f);
    }
    if (!func_003439A0(actor, 2)) {
        self->slipping += D_00635488;
        if (self->slipping >= 0.150000006f)
            slipped = true;
    }
    if (--self->stepDelay == 0) {
        u8 *sound = actor->sound;
        self->stepDelay = (s32)(D_00635484 * 6.4999986f * 0.016666666f);
        func_00349B50(sound, D_0070D308);
        func_003482C0(sound, 0, 9, D_0070D320, 1.0f);
    }
    /* The run ends after a number of frames in the Japanese version, after a distance in the later ones. */
#ifdef VERSION_SCPS_15096
    bool ended = --self->framesLeft == 0;
#else
    u128 moved = setY(bits(__builtin_mips5900_vsub(15, (Vec)position(actor), (Vec)self->origin, unit)), 0.0f);
    bool ended = length(moved) >= 200.0f;
#endif
    if (ended || slipped || self->wall->contacts <= 0) {
        self->next.fn = D_0070D300.fn;
        self->next.delta = D_0070D300.delta;
        /* matching device: the local reference keeps the last call from becoming a tail jump. */
        const s32 &value = func_00351218(self);
        return value;
    }
    return 0;
}
