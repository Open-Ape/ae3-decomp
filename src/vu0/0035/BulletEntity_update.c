/* matching device: enable VU0 for the two direction calculations. */
#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* The query writes the normal at 0x10 and the hit byte at 0x2C. */
typedef struct { Vec point, normal; u8 pad[12]; u8 hit; } Hit;

/* matching device: vf0 supplies the unit numerator. */
register Vec unit asm("vf0");

/* matching device: accumulate XYZ squares before waiting on the reciprocal length. */
static inline Vec Normalize(Vec v)
{
    Vec squares = __builtin_mips5900_vmul(15, v, v, v);
    squares = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
    squares = __builtin_mips5900_vaddbc(15, squares, squares, 4, squares);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squares, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Partial layouts inferred from the virtual calls, speed load and trace endpoints. */
typedef struct BulletEntity BulletEntity;
typedef struct Object Object;
struct Object {
    struct { void *pad[2]; WeaponPart *(*find)(Object *, s128); } *vt;
    u8 pad[0x48];
    u32 status;
};

typedef struct { u8 pad[0x1B8]; f32 speed; } Settings;
struct BulletEntity {
    struct {
        void *pad[11];
        void (*reset)(BulletEntity *);
        void (*hit)(BulletEntity *, s128, Vec);
        void (*move)(BulletEntity *, Vec, Vec);
        void *pad38;
        void (*finish)(BulletEntity *);
    } *vt;
    u8 pad[0x2C];
    Vec position;
    u8 pad40[0x18];
    u8 handle[8];
    Settings *settings;
    u8 flags;
    u8 pad65[11];
    Vec direction;
};

extern s128 D_00713760; /* "weapon" */
extern f32 game_pictureTime;
Object *EntityHandle_get(void *);
void LineHit_construct(Hit *, Vec, Vec, s32, s32, s32);
void BulletEntity_kill(BulletEntity *);

static inline u8 Finished(Object *object)
{
    return object->status < 2U;
}

/* Runs the flight hook while the bullet is live, then dispatches object hits, wall hits or other endings once the
 * bullet is marked for removal. */
void BulletEntity_update(BulletEntity *self)
{
    void *handle = self->handle;
    if (Finished(EntityHandle_get(handle)))
        goto finish;
    Object *object = EntityHandle_get(handle);
    WeaponPart *weapon = object->vt->find(object, D_00713760);
    if (weapon) {
        Vec velocity = __builtin_mips5900_vmulf(15, self->direction, self->settings->speed, self->direction);
        Vec move = __builtin_mips5900_vmulf(15, velocity, game_pictureTime, velocity);
        Vec pos = self->position;
        s128 saved = (s128)move;
        Vec normal = Normalize(move);
        if (weapon->event == 2) {
            self->vt->move(self, pos, normal);
            u32 flags = self->flags;
            /* matching device: test the low bit after promoting the flags byte. */
            asm("" : "+r"(flags));
            if (!(flags & 1)) {
                BulletEntity_kill(self);
            }
            return;
        }
        if (weapon->event == 3) {
            Hit hit;
            Vec start = __builtin_mips5900_vsub(15, pos, move, pos);
            LineHit_construct(&hit, start, pos, 0, 3, 0);
            Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
            normal = __builtin_mips5900_vsub(15, zero, normal, normal);
            if (hit.hit)
                normal = hit.normal;
            self->vt->hit(self, saved, normal);
            BulletEntity_kill(self);
            return;
        }
    }
    self->vt->reset(self);
    BulletEntity_kill(self);
    return;
finish:
    self->vt->finish(self);
}
