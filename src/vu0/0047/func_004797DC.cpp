/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "game/entity/boss_bossBase.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU constant row. */
register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
};

static inline u128 &Bits(simd::Vector &v) { return *(u128 *)&v; }

/* matching device: pack each pair of scalar words before combining the halves. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }
extern "C" void func_00441F40(void *);
struct Matrix {
    u128 r[4];
};

static inline f32 Low(u128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline u128 Normalize(u128 q)
{
    v4sf v = (v4sf)q;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return (u128)__builtin_mips5900_vmulf(15, v, inv, v);
}

/* Compare four packed words and reduce the mask to a single flag. */
static inline s32 Equal(u128 a, u128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    u128 packed = (u128)__builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)mask);
    s64 differs;
    /* matching device: invert the packed mask with the 64-bit NOR. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    /* matching device: read the 64-bit flag through its low word in t7, so the zero test stays a value. */
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    return flag;
}

struct Name { char chars[32]; };

/* Inferred from paired position, time, target and velocity stores. */
struct Motion {
    u128 pos;
    f32 time;
    u128 target;
    u128 velocity;
};

struct Actor;

/* The two objects this actor creates: a shell with its owner and the beam with its end points. */
struct boss_MissileLauncher : boss_bossBase {
    s32 kind;
    f32 life, speed;
    Actor *owner;

    boss_MissileLauncher();
};
struct boss_Laser_006A50C8 : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    u128 start;
    u8 pad140[0x540 - 0x140];

    boss_Laser_006A50C8();
};

typedef void (*ShowPart)(void *, s32, s32);

/* Layout inferred from the state dispatch, the flight and the effect parts. */
struct Actor : boss_bossBase {
    u8 pad124[0xC];
    void *shadow;
    u8 pad134[0xC];
    u8 camera[0x90];
    boss_Laser_006A50C8 *beam;
    u8 pad1D4[0xC];
    u128 aim;
    u8 pad1F0[0x100];
    s32 count;
    u8 pad2F4[0xC];
    f32 height;
    u8 pad304[8];
    f32 speed, shellSpeed, shellLife, aimRate, beamTime;
    u8 pad320[0x30];
    s32 shellKind;
    u8 pad354[0x70C];
    u8 effectA60[0x1C0];
    u8 effectC20[0x880];
    u8 effect14A0[0x80];
    u8 effect1520[0x580];
    u8 effect1AA0[0x80];
    u8 effect1B20[0x530];
    Motion motion;
    u8 pad2090[0xCE0];
    u8 part[0x24];
    void *event;

    Actor();
};

void *operator new(__SIZE_TYPE__);

extern "C" {
extern const char D_006BFA68[], D_006BFA88[], D_006C00C8[], D_006C00D0[], D_006C00F0[], D_006C03F8[], D_006C0828[],
    D_006C0830[], D_006C0910[], D_006C0950[], D_006C0960[];
extern const u128 D_006C0940;
extern const u8 boss_MissileLauncher_vtable[];
void boss_bossBase_construct_base(boss_bossBase *, const Name *, u128, s32);
void func_001043E8(void *, s32, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void func_00105378(void *);
Matrix func_00105710(s32, const char *);
void func_00107B3C(void *, const char *, const char *);
void func_00107E28(void *, s32);
void func_00107FC0(void *);
void func_00107FDC(void *, const Matrix *);
u128 func_00108830();
void func_00108990(const char *, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010BC58();
void func_0010BCD0();
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(void *, const char *);
s32 func_0010F894(void *);
void func_00207F90(void *);
void *entities_find_0020B130(const Name *);
Entity *getPlayer();
void Octaword_fromText(Name *, const char *);
u128 func_0044BD3C(f32, f32, f32, f32);
f32 func_004748AC(u128, u128);
s32 func_0047C514(Actor *);
void boss_Laser_006A50C8_construct(boss_Laser_006A50C8 *, Actor *);
void boss_ShildSp_construct(void *);
}

static inline void *Find(const char *key)
{
    Name name;
    Octaword_fromText(&name, key);
    return entities_find_0020B130(&name);
}

static inline Matrix Translate(u128 t)
{
    Matrix m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3] = (u128)w;
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    return Matrix(m);
}

extern "C" void func_004797DC(Actor *p)
{
    Matrix pose;
    func_00441F40(&pose);
    switch (p->activeStep()) {
    case 0: {
        func_0010A73C(p->part, 0);
        func_0010A744(p->part, 0);
        p->count = 2;
        f32 speed = p->speed;
        p->motion.time = 0.0f;
        p->motion.pos = Bits(p->origin);
        u128 target = Pack(0.0f, p->height, -180.0f, 0.0f);
        p->motion.target = target;
        u128 offset = Sub(p->motion.pos, target);
        f32 time = __builtin_sqrtf(func_004748AC(offset, offset)) / speed;
        p->motion.time = time;
        p->motion.velocity = Scale(Sub(target, p->motion.pos), 1.0f / time);
        func_00104470(p, 1);
        /* matching device: the unused name takes the slot that the later states share; the key has its own type,
           so its slot is not reused. */
        Name unused;
        struct Key { s128 part[2]; } key;
        Octaword_fromText((Name *)&key, D_006C0830);
        void *a = entities_find_0020B130((Name *)&key);
        if (a)
            func_001043E8(a, 1, 1);
        else
            boss_ShildSp_construct(operator new(0x230));
        break;
    }
    case 1:
        Bits(p->origin) = p->motion.pos;
        if (Equal(Bits(p->origin), Pack(0.0f, p->height, -180.0f, 0.0f))) {
            func_00104470(p, 1);
            func_0010CD9C(p->effect14A0);
            func_0010CD14(p->effect1AA0);
            func_0010CD14(p->effect1B20);
        }
        break;
    case 2: {
        func_0010EFE0(p->model, D_006BFA68);
        func_0010EFE0(p->shadow, D_006BFA68);
        func_0010CD64(p->effectC20, 0.1f);
        func_00104470(p, 1);
        p->stepDelay = 1.9f;
        func_0010CD14(p->effectA60);
        void *node = getPlayer()->query(D_006C0940);
        (*(ShowPart **)node)[2](node, 1, 0);
        func_00207F90(p->camera);
        func_0010BCD0();
        void *event = operator new(0xF0);
        func_00107B3C(event, D_006C0960, D_006C0950);
        p->event = event;
        func_00107E28(event, 1);
        Matrix place = Translate(Bits(p->origin));
        func_00107FDC(p->event, &place);
        func_00108990(D_006C00C8, 0.0f);
        break;
    }
    case 3: {
        func_00105378(p->camera);
        func_0010BC58();
        void *a = Find(D_006C00F0);
        if (a)
            func_001043E8(a, 9, 1);
        func_00108990(D_006C00D0, 0.5f);
        func_00107FC0(p->event);
        func_00104470(p, 1);
        p->stepDelay = 0.1f;
        break;
    }
    case 4: {
        func_0010CD9C(p->effect1AA0);
        func_0010CD9C(p->effect1B20);
        func_0010CD9C(p->effectA60);
        boss_MissileLauncher *shell = (boss_MissileLauncher *)operator new(sizeof(boss_MissileLauncher));
        s32 kind = p->shellKind;
        u128 position = Add(Bits(p->origin), Pack(0.0f, 20.0f, 0.0f, 0.0f));
        f32 speed = p->shellSpeed;
        f32 life = p->shellLife;
        u128 zero = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
        Name name;
        Octaword_fromText(&name, D_006C0910);
        boss_bossBase_construct_base(shell, &name, zero, 6);
        shell->speed = speed;
        Bits(shell->origin) = position;
        *(const void **)shell = boss_MissileLauncher_vtable;
        shell->kind = kind;
        shell->life = life;
        shell->owner = p;
        boss_Laser_006A50C8 *beam = (boss_Laser_006A50C8 *)operator new(sizeof(boss_Laser_006A50C8));
        boss_Laser_006A50C8_construct(beam, p);
        p->beam = beam;
        func_0010CD14(p->effect1520);
        func_00104470(p, 1);
        p->aim = func_00108830();
        break;
    }
    case 5: {
        pose = func_00105710(func_0010F894(p->model), D_006C03F8);
        p->beam->start = Bits(p->beam->origin) = pose.r[3];
        u128 target = func_00108830();
        p->aim = Add(p->aim, Scale(Scale(Sub(target, p->aim), p->aimRate), p->frameTime));
        Bits(p->beam->direction) = Normalize(Sub(Add(p->aim, Pack(0.0f, 5.0f, 0.0f, 0.0f)), pose.r[3]));
        if (func_001044B8(p, 1) >= p->beamTime)
            func_00104470(p, 1);
        break;
    }
    case 6: {
        func_0010EFE0(p->model, D_006BFA88);
        func_0010EFE0(p->shadow, D_006BFA88);
        func_0010CD9C(p->effect1520);
        void *a = Find(D_006C0828);
        if (a)
            func_001043E8(a, 2, 1);
        func_00104470(p, 1);
        p->awaitedMotion = 0;
        p->awaitsMotion = true;
        a = Find(D_006C0830);
        if (a)
            func_001043E8(a, 2, 1);
        func_0010A73C(p->part, 1);
        func_0010A744(p->part, 1);
        break;
    }
    case 7:
        func_001043E8(p, func_0047C514(p), 1);
        break;
    }
}
