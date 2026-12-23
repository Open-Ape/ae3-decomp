#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic; -fforce-addr folds the member
   addresses into offsets from the player. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the identity row and the up direction. */
register Vec unit asm("vf0");

inline void *operator new(unsigned, void *p) { return p; }

struct Item;
struct Player;

struct Actor {
    u8 pad0[0x20];
    u128 position;
    u8 pad30[0x2C];
    f32 height;
};

struct Motion {
    s32 word0;
    s32 word4[2];
    s32 wordC[13];
    Actor *actor;
};

struct Hit {
    u128 point;
    s32 pad10[7];
    bool hit;
};

struct Matrix {
    u128 x, y, z, w;
    Matrix();
};

extern "C" {
extern void *D_006B3918[], *D_006B3950[], *D_006B3960[], *D_006B3970[];
extern const char D_00712348[];
void func_0020AE70(Player *, const char *, s32, s32, s32) throw();
void func_00221650(Player *);
s32 func_00236878(void);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
Item *func_00321658(Motion *);
Item *func_0020B8F0(Item *);
Item *func_003216BC(void);
Item *func_0020BC3C(Item *, s32, f32);
s32 **func_00322234(void);
void func_0033F160(Motion *, Actor *);
void func_00350820(void);
Motion *func_003508DC(Player *, s32, s32, u128, u128);
void func_0038168C(void *) throw();
void func_003825E8(void *) throw();
void func_00441F40(Matrix *) throw();
u128 func_0044BD3C(f32, f32, f32, f32) throw();
}

inline Matrix::Matrix()
{
    func_00441F40(this);
}

/* matching device: always_inline keeps the three resets in line, past the default inlining limit. */
__attribute__((always_inline)) static inline Matrix Identity()
{
    Matrix m;
    Pair zero = (Pair)(__int128_t)0;
    Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.w = (u128)w;
    m.y = y;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

/* The layouts are inferred from the stores of the constructor. */
struct Track {
    f32 time;
    u128 value, start, end;
    Matrix matrix;
    s32 curve;

    void Clear()
    {
        time = 0.0f;
        curve = 0;
        f32 zero = time;
        u128 origin = func_0044BD3C(zero, zero, zero, 1.0f);
        end = origin;
        start = origin;
        value = origin;
        matrix = Identity();
    }
    Track() { Clear(); }
};

struct Follow {
    Track track;
    bool active, pending;
    f32 delay, speed;

    Follow()
    {
        track.Clear();
        pending = false;
        active = false;
        delay = 0.0f;
        speed = 0.0f;
    }
};

struct Anchor {
    bool active;
    u128 from, to;
    Matrix matrix;

    Anchor() : matrix(Identity())
    {
        u128 origin = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        to = origin;
        from = origin;
        active = false;
    }
};

struct Update {
    void **methods;
    Player *owner;
    Update(Player *p) { owner = p; methods = D_006B3960; }
};

struct Input {
    void **methods;
    Player *owner;
    Input(Player *p) { methods = D_006B3950; owner = p; }
};

struct Slots {
    s32 first, count;
    s32 entries[32];

    void Clear()
    {
        first = 0;
        count = 0;
        for (u32 i = 0; i < 32; i++)
            entries[i] = 0;
    }
};

struct Screen {
    void **methods;
    u8 pad4[0x14];
    u8 view[0x30];

    Screen()
    {
        func_0038168C(this);
        methods = D_006B3970;
        func_003825E8(view);
    }
};

struct Player {
    void **methods;
    u8 pad4[0x2C];
    Vec position;
    u8 pad40[0x18];
    Motion *motion;
    s32 *motionWord4;
    s32 *motionWordC;
    Update update;
    u8 pad6C[4];
    Follow follow;
    Anchor anchor;
    Input input;
    Screen screen;
    Slots slots;
    s32 lastSlot;

    Player(s32 id);
};

inline Player::Player(s32 id)
    : update((func_0020AE70(this, D_00712348, 0x260, id, 2), methods = D_006B3918, this)), input(this)
{
}

static inline Vec WithY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: replace Y without unpacking the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, xy);
}

static inline Vec Up()
{
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
}

extern "C" void func_005B0258(Player *self, s32 id, s32 kind, s32 variant, u128 at, u128 facing)
{
    new (self) Player(id);
    self->slots.Clear();
    self->lastSlot = 0;
    func_00221650(self);
    func_00350820();
    if (func_00236878()) {
        Vec rise = __builtin_mips5900_vmulf(15, Up(), 15.0f, rise);
        Hit result;
        Vec from, to;
        Vec start = (Vec)at;
        to = __builtin_mips5900_vsub(15, start, rise, to);
        from = __builtin_mips5900_vadd(15, start, rise, from);
        func_0029023C(&result, from, to, 0, 0, 0);
        if (result.hit)
            at = result.point;
    }

    Motion *motion = func_003508DC(self, kind, variant, at, facing);
    self->motion = motion;
    self->motionWord4 = motion->word4;
    self->motionWordC = motion->wordC;
    self->position = WithY((Vec)motion->actor->position, motion->actor->height);
    func_0020B8F0(func_00321658(motion));
    func_0020BC3C(func_003216BC(), 0, 0.0f);
    func_00322234();
    func_0033F160(self->motion, self->motion->actor);
}
