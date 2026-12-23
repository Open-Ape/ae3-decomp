#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 permits the architectural constant in vf0. */
register Vec unit asm("vf0");

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: reduce the comparison mask to one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &n) : a(n.a), b(n.b) {}
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
    bool isZero() const { v4si z = (v4si)(__int128_t)0; return Eq128(a, z) && Eq128(b, z); }
};

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec r[4];
    void operator=(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};

struct Record {
    Name name;
    Vec pos, rot, scale;
    u8 pad50[4];
    s32 count, unknown;
    char (*lines)[32];
};

/* Receives the option lines of a spawned enemy manager. */
struct Manager {
    virtual void command(s32 count, char **args);
    virtual void finish();
};

struct Enemy {
    virtual void v0();
    virtual void v1();
    virtual void command(s32 count, char **args);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void finish();
};

struct Entity {
    virtual void v0();
    virtual void v1();
    virtual void *find(s128 type);
};

extern "C" {
extern const Name D_006D0A00;
extern const s128 D_006D0A20, D_006D0A30;
extern const char D_006D0A40[];
Name *func_0027219C(void *);
s32 func_00271764();
/* matching device: the definition takes a pointer first; the caller passes the integer result of func_00271764. */
s32 func_003713F8(s32, void *);
Matrix *func_00359E74(Matrix *, Vec);
void func_0018ACF8(Record *);
/* matching device: the definition takes the third argument as s32; the caller passes a string address. */
Entity *EnemyEntity_create(const Name &, const Name &, const char *, Vec, Vec, Vec);
s32 func_00189C04(char *, char **, int);
char *strcpy(char *, const char *);
}

static inline Vec forward(const Matrix &m)
{
    Vec p, t;
    p = __builtin_mips5900_vsub(11, unit, unit, p);
    p = __builtin_mips5900_vaddbc(4, unit, unit, 8, p);
    t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, t);
}

extern "C" void func_004C30E4(void *, Record *record)
{
    if (!func_0027219C(record)->isZero())
        return;
    if (!record->count || ((Name *)record->lines[0])->isZero())
        return;
    if ((u8)func_003713F8(func_00271764(), record))
        return;
    Matrix r, m;
    Vec q = record->rot;
    func_00441F40(&m);
    r = *func_00359E74(&m, q);
    Vec dir = forward(r);
    char (*lines)[32];
    /* matching device: one plain load of record->lines, ordered after the store of row 0. */
    asm("lw %0, %1" : "=r"(lines) : "m"(record->lines), "m"(r.r[0]));
    {
        Name spawn = D_006D0A00;
        /* matching device: empty; one more use of spawn.b settles a scheduling tie. */
        asm("" : "+r"(lines) : "r"(spawn.b));
        if (*(Name *)lines[0] == spawn) {
            func_0018ACF8(record);
            return;
        }
    }
    Vec scale = record->scale;
    Entity *entity = EnemyEntity_create(record->name, *(Name *)lines[0], D_006D0A40, record->pos, dir, scale);
    if (Manager *manager = (Manager *)entity->find(D_006D0A20)) {
        for (s32 i = 1; i < record->count;) {
            char line[32];
            char *args[8];
            strcpy(line, record->lines[i]);
            ++i;
            if (s32 n = func_00189C04(line, args, 8))
                manager->command(n, args);
        }
        manager->finish();
    }
    if (Enemy *enemy = (Enemy *)entity->find(D_006D0A30)) {
        for (s32 i = 1; i < record->count;) {
            char line[32];
            char *args[8];
            strcpy(line, record->lines[i]);
            ++i;
            if (s32 n = func_00189C04(line, args, 8))
                enemy->command(n, args);
        }
        enemy->finish();
    }
}
