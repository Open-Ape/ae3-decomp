/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the calls and field accesses. Field names are guesses. */
struct Actor {
    u8 pad[0x3D0];
    u8 sound[4];
};
struct Action {
    u8 pad[0x20];
    Actor *actor;
};
struct Targets {
    u8 pad[8];
    s32 count;
};
struct Sling {
    u8 pad[0x80];
    Targets targets;
};
struct Launcher;
typedef void *(*Launch)(Launcher *, void *);
extern "C" const Launch D_006B3D98[];
/* An enumeration, so its store does not depend on the integer loads after it. */
enum Seek { SEEK_NONE, SEEK_TARGET };
struct Launcher {
    const Launch *table;
    u8 pad[12];
    s128 position, direction;
    const char *name;
    Seek homing;

    Launcher(s128 from, s128 towards, const char *text, Seek seek)
    {
        table = D_006B3D98;
        position = from;
        direction = towards;
        name = text;
        homing = seek;
    }
};
struct BulletEntity_006B3CE0 {
    const void *table;
    u8 pad[0x7C];
};
struct Row {
    s128 bits;
};
struct Matrix {
    Row row[4];
    Matrix();
};

extern "C" {
extern Sling *D_0069721C;
extern const char D_0070F5B0[], D_0070F5C0[], D_0070F5D0[], D_0070F5E0[], D_0070F5F0[], D_0070F608[];
extern const u8 BulletEntity_sling_bomb_vtable[];
void *_Znwj(u32);
s128 func_003392F8(Sling *);
s128 func_003544E0();
s32 func_003509A0();
s32 func_00350A0C(s32);
void func_003509AC(s32, s32);
void func_00339514(Sling *, s32);
s32 func_00350970();
void *func_00221680();
s32 getPlayer();
void StoneEntity_006AEA10_create(void *, const char *, s128, s128, s32);
void *func_0029157C();
void func_0029185C(void *, s32);
void BulletEntity_006B3CE0_construct_base(BulletEntity_006B3CE0 *, const char *, void *, s128, s128);
void func_00357194(Targets *, Launcher *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00349B2C(void *, const char *);
void func_00441F40(Matrix *);
}

inline Matrix::Matrix()
{
    func_00441F40(this);
}

static inline s128 ToBits(Vec v)
{
    return (s128)v;
}

static inline Vec ToVec(s128 v)
{
    return (Vec)v;
}

/* matching device: a result of its own, so neither operand is overwritten. */
static inline Vec Scale(Vec v, f32 factor)
{
    Vec result;
    result = __builtin_mips5900_vmulf(15, v, factor, result);
    return result;
}

static inline Vec Add(Vec a, Vec b)
{
    Vec result;
    result = __builtin_mips5900_vadd(15, a, b, result);
    return result;
}

/* matching device: always_inline, because the caller has used up the inlining limit. */
static inline Matrix RotationY(f32 angle) __attribute__((always_inline));
static inline Matrix RotationY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 xy = m2c_ee_ppacw_bits(0.0f, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, -s);
    s128 row0 = m2c_ee_ppacw(zw, xy);
    s128 row1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 row2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 row3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].bits = row0;
    m.row[1].bits = row1;
    m.row[2].bits = row2;
    m.row[3].bits = row3;
    return Matrix(m);
}

static inline Vec operator*(const Matrix &m, Vec v)
{
    Vec sum, result;
    sum = __builtin_mips5900_vmulbc(15, ToVec(m.row[0].bits), v, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, ToVec(m.row[1].bits), v, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, ToVec(m.row[2].bits), v, 4, sum);
    result = __builtin_mips5900_vmaddbc(15, sum, ToVec(m.row[3].bits), v, 8, result);
    return result;
}

/* Fires the sling with the selected ammunition: normal shots, bombs or homing shots. */
extern "C" void BulletEntity_sling_bomb_create(Action *self)
{
    s128 origin = func_003392F8(D_0069721C);
    s128 direction = func_003544E0();
    s128 start = ToBits(Add((Vec)origin, Add((Vec)m2c_ee_vec4_bits(0.0f, -1.0f, 0.0f, 0.0f),
                                             Scale((Vec)direction, 4.9f))));

    s32 kind = func_003509A0();
    if (!func_00350A0C(kind)) {
        kind = 0;
        func_00339514(D_0069721C, 0);
    } else {
        func_003509AC(kind, -1);
    }

    if (kind == 0) {
        const char *name = !func_00350970() ? D_0070F5C0 : D_0070F5B0;
        s128 end = ToBits(Add((Vec)start, Scale((Vec)direction, 400.0f)));
        void *manager = func_00221680();
        StoneEntity_006AEA10_create(manager, name, start, end, getPlayer());
        func_0029185C(func_0029157C(), 0);
    } else if (kind == 1) {
        BulletEntity_006B3CE0 *bomb = (BulletEntity_006B3CE0 *)_Znwj(sizeof(BulletEntity_006B3CE0));
        BulletEntity_006B3CE0_construct_base(bomb, D_0070F5D0, 0, start, direction);
        bomb->table = BulletEntity_sling_bomb_vtable;
        func_0029185C(func_0029157C(), 1);
    } else if (kind == 2) {
        f32 angles[3], spread[3];
        spread[0] = 0.34906581f;
        spread[1] = -0.34906581f;
        spread[2] = 0.0f;
        __builtin_memcpy(angles, spread, sizeof(angles));
        Sling *sling = D_0069721C;
        Targets *targets = &sling->targets;
        Launcher homing(start, direction, D_0070F5E0, SEEK_TARGET);
        s32 count = sling->targets.count;
        func_00357194(targets, &homing);
        for (s32 i = count; i < 3; i++) {
            Matrix turn = RotationY(angles[i]);
            Launcher straight(start, ToBits(turn * (Vec)direction), D_0070F5F0, SEEK_NONE);
            straight.table[0](&straight, 0);
        }
        func_0029185C(func_0029157C(), 2);
        func_00349B2C(self->actor->sound, D_0070F608);
    }
}
