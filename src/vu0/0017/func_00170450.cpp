/* matching device: -mvu0-use-vf1-vf31 for the position arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: use the fixed VU0 constant vector. */
register Vec vz asm("vf0");

static inline bool Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    /* matching device: reduce the packed comparison to one bit. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

struct Name {
    v4si v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
    bool operator==(const Name &o) const { return Eq128((u128)v[0], (u128)o.v[0]) && Eq128((u128)v[1], (u128)o.v[1]); }
};

/* matching device: extract one lane with sll. */
static inline f32 GetX(Vec v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetY(s128 v) { return GetX((Vec)m2c_ee_prot3w(v)); }

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    /* matching device: interleave the new Y component with X. */
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

static inline Vec Dot(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

struct Pose {
    u128 m[3];
    u128 pos;
};

struct Basis {
    Vec x, y, z;
};

struct Model {
    u8 pad0[0x40];
    u128 pos;
    Vec dir;
};

struct Elem {
    u8 pad[0xA0];
    u8 unkA0[0xA0];
};

struct Slot1C {
    u8 pad[0x1C];
};

struct SlotC {
    u8 pad[0xC];
};

struct Body {
    u8 pad0[0x10];
    u8 unk10[4];
    s32 unk14;
    u8 pad18[0x20 - 0x18];
    u8 unk20[0x44 - 0x20];
    Model *model;
    u8 pad48[0x7F4 - 0x48];
    s32 unk7F4;
    u8 pad7F8[0x840 - 0x7F8];
    Elem elem;
    u8 pad980[0x9C0 - 0x980];
    Slot1C slots[2];
    SlotC slotsC[1];
};

struct Self {
    u8 pad0[4];
    Body *body;
};

extern "C" {
extern const Name D_006CE2A0, D_006CE2C0, D_006CE2E0, D_006CE300, D_006CE320, D_006CE340, D_006CE360, D_006CE380,
    D_006CE3A0, D_006CE3C0, D_006CE3E0, D_006CE400, D_006CE420;
extern char D_006CE440[], D_006CE448[], D_006CE450[], D_006CE458[];
Name Octaword_fromText(const char *) throw();
s32 atoi(const char *);
f32 atoff(const char *);
s32 strcmp(const char *, const char *);
/* matching device: the definition types the last two parameters as a pointer and an integer; this caller passes the
   parsed number first and the buffer second. The registers are the same. */
void func_0017D1F0(void *, Model *, const char *, s32, void *);
void func_0017DA00(void *, s32);
void func_0017DA10(void *, f32);
void func_00239624(void *);
void func_00199720(void *, Model *, const char *);
void func_00199BB0(void *, s32, s32);
void func_00199BD4(void *, f32);
void func_00199BDC(void *, f32);
void func_00199F18(void *, Model *, const char *);
void func_0019A110(void *, s32);
u8 func_00275ED4(Model *, s32);
Pose func_00277E6C(Model *, const Name &);
Pose func_0027641C(Model *, const Name &);
s128 func_0017042C(u8 *);
const Basis *func_00275FF8(Model *);
/* matching device: the definitions take the name and the text as plain integers. */
void *StoneEntity_006AEA10_create(const Name &, const char *, u128, u128, s32);
void *BulletEntity_006AEAB8_create(const Name &, const char *, u128, u128, s32);
void *ReturnBulletEntity_create(const Name &, const char *, u128, u128, s32, s32);
void *MissileEntity_create(const Name &, const char *, u128, u128, s32, s32);
void *ShockWaveEntity_create(const Name &, const char *, u128, s32);
}

static inline u128 DirOf(Model *m) { return (u128)m->dir; }
static inline s32 Mode(Body *b) { return b->unk7F4; }

extern "C" void func_00170450(Self *self, s32 a1, s32 a2, char **argv)
{
    Name cmd = Octaword_fromText(argv[0]);

    if (cmd == Name(D_006CE2A0)) {
        if (strcmp(argv[2], D_006CE440) == 0) {
            func_0017D1F0(&self->body->elem, self->body->model, argv[3], atoi(argv[4]), self->body->unk20);
        } else if (strcmp(argv[2], D_006CE448) == 0) {
            func_0017DA00(&self->body->elem, 1);
            func_0017DA10(&self->body->elem, atoff(argv[3]));
            func_00239624(self->body->elem.unkA0);
        }
        return;
    }
    if (cmd == Name(D_006CE2C0)) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], D_006CE440) == 0) {
            func_00199720(&self->body->slots[idx], self->body->model, argv[3]);
        } else if (strcmp(argv[2], D_006CE450) == 0) {
            func_00199BB0(&self->body->slots[idx], 1, 0);
            func_00199BD4(&self->body->slots[idx], atoff(argv[3]));
        } else if (strcmp(argv[2], D_006CE448) == 0) {
            func_00199BB0(&self->body->slots[idx], 1, 0);
            func_00199BDC(&self->body->slots[idx], atoff(argv[3]));
        } else if (strcmp(argv[2], D_006CE458) == 0) {
            func_00199BB0(&self->body->slots[idx], atoi(argv[3]) != 0, 0);
        }
        return;
    }
    if (cmd == Name(D_006CE2E0)) {
        s32 idx = atoi(argv[1]);
        if (strcmp(argv[2], D_006CE440) == 0) {
            func_00199F18(&self->body->slotsC[idx], self->body->model, argv[3]);
        } else if (strcmp(argv[2], D_006CE458) == 0) {
            func_0019A110(&self->body->slotsC[idx], atoi(argv[3]) != 0);
        }
        return;
    }
    if (!func_00275ED4(self->body->model, 0)) {
        return;
    }
    if (cmd == Name(D_006CE300)) {
        Pose p = func_00277E6C(self->body->model, Octaword_fromText(argv[2]));
        s128 r = func_0017042C(self->body->unk10);
        u128 pos = p.pos;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)r, (Vec)pos, (Vec)r);
        Vec flat = (Vec)SetY((u128)delta, 0.0f);
        f32 len = __builtin_sqrtf(GetX(Dot(flat, flat)));
        f32 h = GetY(r) + 10.0f;
        Vec dir = self->body->model->dir;
        dir = __builtin_mips5900_vmulf(15, dir, len, dir);
        Vec to = __builtin_mips5900_vadd(15, (Vec)pos, dir, dir);
        StoneEntity_006AEA10_create(Name(D_006CE320), argv[1], pos, SetY((u128)to, h), self->body->unk14);
        return;
    }
    if (cmd == Name(D_006CE340)) {
        Pose p = func_00277E6C(self->body->model, Octaword_fromText(argv[2]));
        const Basis *m = func_00275FF8(self->body->model);
        Vec v;
        /* matching device: reserve a scratch register without a move. The two masks overwrite X, Y, W and then Z
           before any lane is used. */
        asm("" : "=j"(v));
        v = __builtin_mips5900_vsub(11, vz, vz, v);
        v = __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
        Vec o = __builtin_mips5900_vmulbc(15, m->x, v, 1, m->x);
        o = __builtin_mips5900_vmaddbc(15, o, m->y, v, 2, o);
        o = __builtin_mips5900_vmaddbc(15, o, m->z, v, 4, o);
        BulletEntity_006AEAB8_create(Name(D_006CE360), argv[1], p.pos, (u128)o, self->body->unk14);
        return;
    }
    if (cmd == Name(D_006CE380)) {
        Pose p = func_00277E6C(self->body->model, Octaword_fromText(argv[2]));
        ReturnBulletEntity_create(Name(D_006CE3A0), argv[1], p.pos, DirOf(self->body->model), self->body->unk14, Mode(self->body));
        return;
    }
    if (cmd == Name(D_006CE3C0)) {
        Pose p = func_00277E6C(self->body->model, Octaword_fromText(argv[2]));
        MissileEntity_create(Name(D_006CE3E0), argv[1], p.pos, DirOf(self->body->model), Mode(self->body), self->body->unk14);
        return;
    }
    if (cmd == Name(D_006CE400)) {
        Pose p = func_0027641C(self->body->model, Octaword_fromText(argv[2]));
        ShockWaveEntity_create(Name(D_006CE420), argv[1], SetY(p.pos, GetY(self->body->model->pos)), self->body->unk14);
    }
}
