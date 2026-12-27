#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 permits the architectural constant in vf0. */
register Vec unit asm("vf0");

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &n) : a(n.a), b(n.b) {}
    bool operator==(const Name &o) const { return sameName((u128)a, (u128)o.a) && sameName((u128)b, (u128)o.b); }
    bool isZero() const { return emptyName((u128)a) && emptyName((u128)b); }
};

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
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
extern "C" {
extern const Name D_006D0A00;
extern const s128 D_006D0A20, D_006D0A30;
extern const char D_006D0A40[];
Name *Placeholder_getLink(void *);
s32 getAreaValues();
/* matching device: the definition takes a pointer first; the caller passes the integer result of getAreaValues. */
s32 Variables_getNumber(s32, void *);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
void enemy_System_registerSpawnPlace(Record *);
/* matching device: the definition takes the third argument as s32; the caller passes a string address. */
Entity *EnemyEntity_create(const Name &, const Name &, const char *, Vec, Vec, Vec);
s32 enemySystem_splitWords(char *, char **, int);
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

/* For eligible unlinked places, registers enemyspawn records or creates an enemy, applies options and starts the
 * available interfaces. */
extern "C" void enemy_EnemySpawner_take(void *, Record *record)
{
    if (!Placeholder_getLink(record)->isZero())
        return;
    if (!record->count || ((Name *)record->lines[0])->isZero())
        return;
    if ((u8)Variables_getNumber(getAreaValues(), record))
        return;
    Matrix r, m;
    Vec q = record->rot;
    Matrix_construct(&m);
    r = *Matrix_fromQuaternion(&m, q);
    Vec dir = forward(r);
    char (*lines)[32];
    /* matching device: one plain load of record->lines, ordered after the store of row 0. */
    asm("lw %0, %1" : "=r"(lines) : "m"(record->lines), "m"(r.r[0]));
    {
        Name spawn = D_006D0A00;
        /* matching device: empty; one more use of spawn.b settles a scheduling tie. */
        asm("" : "+r"(lines) : "r"(spawn.b));
        if (*(Name *)lines[0] == spawn) {
            enemy_System_registerSpawnPlace(record);
            return;
        }
    }
    Vec scale = record->scale;
    Entity *entity = EnemyEntity_create(record->name, *(Name *)lines[0], D_006D0A40, record->pos, dir, scale);
    if (EnemyManagerPart *manager = (EnemyManagerPart *)entity->query(D_006D0A20)) {
        for (s32 i = 1; i < record->count;) {
            char line[32];
            char *args[8];
            strcpy(line, record->lines[i]);
            ++i;
            if (s32 n = enemySystem_splitWords(line, args, 8))
                manager->setOptions(n, args);
        }
        manager->virtual_04();
    }
    if (EnemyPart *enemy = (EnemyPart *)entity->query(D_006D0A30)) {
        for (s32 i = 1; i < record->count;) {
            char line[32];
            char *args[8];
            strcpy(line, record->lines[i]);
            ++i;
            if (s32 n = enemySystem_splitWords(line, args, 8))
                enemy->setOptions(n, args);
        }
        enemy->start();
    }
}
