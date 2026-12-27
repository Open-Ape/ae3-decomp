/* matching device: -mvu0-use-vf1-vf31 enables the VU0 transform of the forward axis. */
#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vector { s128 q; };
struct Matrix { Vector row[4]; };
struct Name {
    s128 word[2];
    /* matching device: copy the halves by reference, so the first load is ordered before the second store. */
    Name(const Name &other) { word[0] = other.word[0]; word[1] = other.word[1]; }
};

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct Param { const char *key, *value; };
struct Listener { void (**table)(Listener *, void *, Entity *); };
struct Point {
    u8 pad0[0x20];
    Vector position, rotation, scale;
};
struct Settings { u8 pad0[0x6C]; f32 stride; };
struct Spawner {
    u8 pad0[0x4C];
    u8 event[8];
    Listener *listener;
    Point *point;
    Settings *settings;
    u8 pad60[8];
    s32 spawned;
    u8 pad6C[9];
    bool pending;
    u8 pad76[0x5E];
    bool timed;
    u8 padD5[0x13];
    EnemyPart *enemy;
    f32 delay;
};
struct Self { void *table; Spawner *spawner; };

extern "C" {
/* matching device: not const, so its loads stay ordered with the matrix row stores. */
extern Name D_0071BB00;                /* enemy_noname2 */
extern const char D_0071B4C0[];
extern const s128 D_0071BB20;          /* enemy */
extern const Param D_006B6820;         /* ambush_type, spawn */
extern const Param D_0071BB58;         /* enter_stride */
extern const char D_0071BB60[];        /* %f */
void Matrix_construct(Matrix *);
/* matching device: the rotation is passed as a one-field struct; the matched definition takes a float vector. */
Matrix *Matrix_fromQuaternion(Matrix *, Vector);
/* matching device: the text is a pointer and the vectors are one-field structs; the matched definition takes a word and float vectors. */
Entity *EnemyEntity_create(const Name &, const Name &, const char *, Vector, Vector, Vector);
void State_enemyspawn_startSpawn(Spawner *);
int snprintf(char *, u32, const char *, ...);
}

static inline Matrix rotation(Vector q)
{
    Matrix m;
    Matrix_construct(&m);
    const Matrix *s = Matrix_fromQuaternion(&m, q);
    Matrix r;
    r.row[0] = s->row[0];
    r.row[1] = s->row[1];
    r.row[2] = s->row[2];
    r.row[3] = s->row[3];
    return r;
}

static inline Vec forwardAxis()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return v;
}

static inline Vector transform(s128 x, s128 y, s128 z, s128 w, Vec v)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)z, v, 4, t);
    v = __builtin_mips5900_vmaddbc(15, t, (Vec)w, v, 8, v);
    Vector result;
    result.q = (s128)v;
    return result;
}

/* Creates the next enemy at the point of the spawner, facing its direction, and lets it enter; makes none while the
 * last one is not released. */
extern "C" void EnemySpawn_SpawnListener_onGenerate(Self *self, s32, const Name &kind)
{
    if (!self->spawner->enemy) {
        Matrix facing = rotation(self->spawner->point->rotation);
        Vector direction = transform(facing.row[0].q, facing.row[1].q, facing.row[2].q, facing.row[3].q, forwardAxis());
        const Point *point = self->spawner->point;
        Vector scale = point->scale;
        Vector position = point->position;
        Name name = D_0071BB00;
        Entity *entity = EnemyEntity_create(name, kind, D_0071B4C0, position, direction, scale);
        EnemyPart *enemy = (EnemyPart *)entity->query(D_0071BB20);
        if (enemy) {
            enemy->setGenerator((void *)self->spawner->event);
            enemy->setOptions(2, &D_006B6820);
            f32 stride = self->spawner->settings->stride;
            if (stride > 0.0f) {
                char *text = (char *)&name;
                Param param = D_0071BB58;
                snprintf(text, sizeof(name), D_0071BB60, (double)stride);
                param.value = text;
                enemy->setOptions(2, &param);
            }
            enemy->start();
            Spawner *spawner = self->spawner;
            Listener *listener = spawner->listener;
            if (listener)
                listener->table[0](listener, spawner->event, entity);
            self->spawner->enemy = enemy;
            self->spawner->delay = 10.0f;
            if (self->spawner->timed)
                State_enemyspawn_startSpawn(self->spawner);
        }
        self->spawner->pending = false;
        ++self->spawner->spawned;
    }
}
