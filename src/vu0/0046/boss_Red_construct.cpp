/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// boss_Red_construct: constructor of an actor. Sets up the base, its interface tables and members, fills the part
// list at
// +0x98, builds the child model (+0xE0) and the effect set (+0x5F0), registers two point lights, then applies the
// setup of the current stage kind (func_00112CC4). Field names are inferred from their use.
#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the (0, 0, 0, 1) row. */
register v4sf vz asm("vf0");

static inline v4si Pair(f32 x, f32 y)
{
    v4si v;
    /* matching device: the pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}

static inline u128 ZeroPair()
{
    u128 pair;
    /* matching device: one scalar zero feeds both halves of the pack. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(0.0f));
    return pair;
}

static inline u128 Vec4(v4si xy, v4si zw) { return (u128)__builtin_mips5900_ppacw(zw, xy); }

static inline u128 Zero4()
{
    u128 pair = ZeroPair();
    return (u128)__builtin_mips5900_ppacw((v4si)pair, (v4si)pair);
}

struct Name { u128 a, b; };

/* A child model. Only the fields set here are named. */
struct Model {
    u8 pad[0xAC];
    bool visible, unkAD;
    f32 unkB0, unkB4;
    u8 padB8[0x138];
};

struct Matrix {
    s128 r[4];
    Matrix() {}
    Matrix(const Matrix &m) { r[3] = m.r[3]; r[1] = m.r[1]; r[2] = m.r[2]; r[0] = m.r[0]; }
};

extern "C" {
void *_Znwj(u32);
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, u128, s32);
/* matching device: the definition uses other argument or result types; the register use is the same. */
s32 func_001043E8(void *, s32, s32);
void func_00105300(void *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
u128 func_001063BC(u128);
void func_0010732C(void *);
void func_001081A8(void *, void *, void *);
void func_00108EB0(void *);
void func_001094B8(void *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_0010A24C(void *, const char *, bool, f32);
void func_0010A6C8(void *);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010AA48(void *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_0010AA90(void *, void *, void *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_0010AB9C(void *, void *, void *, const void *);
void func_0010AEF4(void *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_0010AF28(void *, void *, const char *, const Matrix &);
s32 func_0010B1AC();
void func_0010B234(void *);
void func_0010CD14(void *);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
s32 func_0010F894(void *);
s32 func_00112CC4();
s32 func_00208F2C(const Name &);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_00275DD8(void *, const Name &);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_00275E64(void *, const Name &);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void func_00276320(void *, const Name &);
s32 func_0027D248(void *, const void *);
u8 *func_00280190(void *, const Name &);
void func_002810C4(void *);
void *func_00281870();
/* matching device: the definition uses other argument or result types; the register use is the same. */
void *func_0028197C(void *, const Name &);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void *func_00281994(void *);
void func_00441F40(void *);
void func_004432CC(void *);
void func_00443490(void *);
void func_004434BC(void *);
void func_0046D35C(void *);
void func_0046D4AC(void *, void *);
void func_0046E190(void *);
extern u8 D_00630918[], D_006A31C0[], D_006A3348[], D_006A3390[], D_006A4A00[], boss_Red_vtable[], boss_EnemyManager_006A4B00_vtable[], Scene_PointLight_vtable[];
extern const char D_006BEAA8[], D_006BEAB0[], D_006BEAB8[], D_006BEAC8[], D_006BEAD8[], D_006BEAE8[], D_006BEAF0[],
    D_006BEAF8[], D_006BEB00[], D_006BEB08[], D_006BEB18[], D_006BEB28[], D_006BEB38[];
}

/* A point light. */
struct Light {
    void *table;
    Name name __attribute__((aligned(16)));
    u128 color;
    bool enabled;
    s32 mask;
    u128 position;
    Light(const Name &n, u128 c, bool on, s32 m, u128 p) : name(n)
    {
        color = c;
        enabled = on;
        mask = m;
        position = p;
        table = Scene_PointLight_vtable;
    }
};

/* matching device: the explicit copy keeps the working matrix and its result in separate stack slots. */
static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.r[3] = w;
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    return Matrix(m);
}

#define AT(type, off) (*(type *)(self + (off)))
#define BASE ((boss_bossBase *)self)

/* Adds a part to the list at +0x98. */
static inline void Append(u8 *self, void *part)
{
    void **items = (void **)(self + 0x9C);
    s32 n = BASE->partCount;
    items[n] = part;
    BASE->partCount = n + 1;
}

extern "C" void boss_Red_construct(u8 *self)
{
    boss_bossBase_construct_base(self, Octaword_fromText(D_006BEAA8), Zero4(), 6);
    AT(void *, 0) = boss_Red_vtable;
    AT(void *, 0x124) = boss_Red_vtable + 0x84;
    AT(void *, 0x128) = boss_Red_vtable + 0xB0;
    AT(void *, 0x12C) = boss_Red_vtable + 0xD4;
    func_00105300(self + 0x130);
    AT(s32, 0x1A8) = -1;
    AT(f32, 0x1AC) = 0;
    func_0010AA48(self + 0x1B0);
    func_0010AEF4(self + 0x460);
    func_0010732C(self + 0x5C0);
    func_004434BC(self + 0x600);
    AT(void *, 0x680) = D_006A3348;
    AT(f32, 0x684) = 0;
    AT(f32, 0x68C) = 0;
    AT(f32, 0x688) = 0;
    AT(bool, 0x694) = false;
    AT(s32, 0x690) = 0;
    func_00443490(self + 0x6A0);
    func_00443490(self + 0x6F0);
    func_00443490(self + 0x740);
    func_00443490(self + 0x790);
    /* matching device: the part address is taken here and used again when the list is filled. */
    u8 *part = self + 0x7E0;
    *(void **)part = D_006A3390;
    AT(f32, 0x7E4) = 0;
    AT(f32, 0x7E8) = 0;
    AT(f32, 0x7EC) = 0;
    AT(f32, 0x7F0) = 0;
    AT(u128, 0x810) = 0;
    AT(s32, 0x820) = 0;
    AT(s32, 0x824) = 1;
    AT(f32, 0x828) = 1;
    AT(f32, 0x82C) = 1;
    AT(s32, 0x830) = 0;
    AT(s32, 0x834) = 0;
    AT(s32, 0x838) = 0;
    AT(void *, 0x800) = D_006A31C0;
    func_004432CC(self + 0x840);
    AT(s32, 0xAD0) = func_00208F2C(Octaword_fromText(D_006BEAB0));
    func_00108EB0(self + 0xAE0);
    func_001094B8(self + 0xEF0);
    func_0010A6C8(self + 0x1380);
    func_0010B234(self + 0x13A0);
    AT(bool, 0x13A4) = false;
    AT(bool, 0x13A5) = false;
    AT(bool, 0x13A6) = false;
    AT(bool, 0x13A7) = false;
    AT(f32, 0x13A8) = 0;
    AT(f32, 0x13AC) = 0;
    AT(s32, 0x13B0) = 0;
    AT(s32, 0x13E8) = 0;
    AT(s32, 0x1404) = 0;
    AT(bool, 0x1400) = false;
    AT(s32, 0x1408) = 0;
    AT(s32, 0x1440) = 0;
    AT(u8 *, 0x5F0) = 0;
    func_0046E190(self);
    Append(self, self + 0x600);
    Append(self, self + 0x680);
    Append(self, self + 0x6A0);
    Append(self, self + 0x6F0);
    Append(self, self + 0x740);
    Append(self, part);
    Append(self, self + 0x790);

    Model *model = (Model *)_Znwj(0x1F0);
    func_0010E4CC(model, self, Octaword_fromText(D_006BEAB8), D_00630918, 0x35);
    BASE->model = model;
    func_00275DD8((Model *)BASE->model, Octaword_fromText(D_006BEAC8));
    func_00275E64((Model *)BASE->model, Octaword_fromText(D_006BEAC8));
    ((Model *)BASE->model)->unkAD = true;
    ((Model *)BASE->model)->visible = true;
    func_00276320((Model *)BASE->model, Octaword_fromText(D_006BEAD8));
    ((Model *)BASE->model)->unkB0 = 15.0f;
    ((Model *)BASE->model)->unkB4 = 200.0f;
    AT(s32, 0x838) = func_0010F894(((Model *)BASE->model));
    BASE->f79 = true;
    BASE->f7A = true;
    *(u128 *)&BASE->direction = func_001063BC(*(u128 *)&BASE->origin);

    u8 *effects = (u8 *)_Znwj(0x2930);
    func_0046D4AC(effects, self);
    AT(u8 *, 0x5F0) = effects;
    AT(bool, 0x1A0) = false;
    AT(bool, 0x1A1) = false;
    AT(bool, 0x58C) = false;
    func_001043E8(self, 3, 1);

    u128 color = Vec4(Pair(1, 0), (v4si)ZeroPair());
    Light first(Octaword_fromText(D_006BEAE8), color, false, 15, Zero4());
    Light second(Octaword_fromText(D_006BEAF0), color, false, 15, Zero4());
    AT(s32, 0x190) = func_0027D248(func_0028197C(func_00281870(), Octaword_fromText(D_006BEAF8)), &first);
    AT(s32, 0x194) = func_0027D248(func_0028197C(func_00281870(), Octaword_fromText(D_006BEAF8)), &second);
    func_002810C4(func_0028197C(func_00281870(), Octaword_fromText(D_006BEAF8)));
    func_0010A24C(self + 0x680, D_006BEB00, false, AT(f32, 0x550));
    func_001081A8(self + 0x680, self, self + 0x94);
    AT(s32, 0x590) = 0;
    AT(s32, 0x5B0) = 0;
    AT(s32, 0x198) = 0;
    AT(f32, 0x584) = 0;
    AT(bool, 0x58D) = false;
    AT(u8 *, 0x19C) = 0;

    switch (func_00112CC4()) {
    case 0: {
        func_0010CD14(AT(u8 *, 0x5F0) + 0x1EB0);
        u8 *helper = (u8 *)_Znwj(0x130);
        boss_bossBase_construct_base(helper, Octaword_fromText(D_006BEB18), Zero4(), 6);
        *(void **)helper = boss_EnemyManager_006A4B00_vtable;
        func_0046D35C(helper);
        *(f32 *)(helper + 0x124) = 0;
        AT(u8 *, 0x19C) = helper;
        break;
    }
    case 1:
        func_0010CD14(AT(u8 *, 0x5F0) + 0x1F30);
        break;
    case 2:
        *(u128 *)&BASE->origin = Vec4((v4si)ZeroPair(), Pair(110.0f, 0));
        func_00280190(func_00281994(func_00281870()), Octaword_fromText(D_006BEB28))[0x30] = 0;
        func_00280190(func_00281994(func_00281870()), Octaword_fromText(D_006BEB38))[0x30] = 0;
        break;
    case 3:
        *(u128 *)&BASE->origin = Vec4(Pair(0, -26.0f), Pair(500.0f, 0));
        func_001043E8(self, 0x13, 1);
        break;
    }
    AT(bool, 0x1A5) = true;
    if (func_00112CC4() == 1)
        func_0010AB9C(self + 0x1B0, self, ((Model *)BASE->model), D_006A4A00);
    else
        func_0010AA90(self + 0x1B0, self, ((Model *)BASE->model));
    func_0010AF28(self + 0x460, self, D_006BEB08, Identity());
    if (func_00112CC4() == 1)
        func_0010CD14(AT(u8 *, 0x5F0) + 0x2230);
    else if (!func_0010B1AC())
        func_0010CD14(AT(u8 *, 0x5F0) + 0x1EB0);
    else
        func_0010CD14(AT(u8 *, 0x5F0) + 0x1F30);
    func_0010A744(self + 0x1380, 1);
    func_0010A73C(self + 0x1380, 1);
#ifdef VERSION_SCPS_15096
    AT(bool, 0x1A6) = true;
#else
    AT(bool, 0x1A6) = false;
#endif
    AT(bool, 0x1A3) = false;
}
