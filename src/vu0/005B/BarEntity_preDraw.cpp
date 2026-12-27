#include "game/entity/BarEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

struct Name { s128 lo, hi; };
struct Rows { s128 x, y, z, w; };
struct Matrix { s128 x, y, z, w; };
struct Entry { s128 pos, dir, scale; Rows matrix; };

struct Link { const char *vt; Entry entry; };
struct Child {
    const char *vt;
    u8 pad4[0x2C];
    s128 pos, dir;
    u8 pad50[0x3C];
    Link *link;
};

extern "C" {
extern const s128 D_00715AD0; /* "bar_interface" */
Entity *getPlayer();
void collision_addBox(s32, s128, Matrix *, s128, BarEntity *, s32);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void EntityTransform_drawBox(Entry *, s128, s32);
f32 Timer_get(f32 *);
s32 isTriggerOn(const Name &);
void Matrix_construct(Matrix *);
void BarEntity_addStaticCollidee(BarEntity *);
}

static inline bool unnamed(BarEntity *self)
{
    bool r = false;
    if (emptyName(self->settings.condition.lo))
        r = emptyName(self->settings.condition.hi);
    return r;
}

static inline BarPart *playerBar()
{
    Entity *player = getPlayer();
    BarPart *bar = 0;
    if (player)
        bar = (BarPart *)player->query(D_00715AD0);
    return bar;
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack the first pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the second pair of float lanes. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: read the low word of the rotated lanes as a float. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline Matrix rotation(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

static inline bool nonzero(f32 v)
{
    return v != 0.0f;
}

extern "C" void BarEntity_preDraw(BarEntity *self)
{
    /* matching device: reserve the first name slot before the key. */
    Name spare;
    Name key;
    s32 ready;
    if (unnamed(self)) {
        ready = 1;
    } else {
        key = (Name &)self->settings.condition;
        ready = isTriggerOn(key);
    }
    if ((u8)ready) {
        if (playerBar()->held)
            self->freeTime = 0.0f;
        if (!playerBar()->held && Timer_get(&self->freeTime) > 1.0f)
            BarEntity_addStaticCollidee(self);
        if (!nonzero(Timer_get(&self->blockTime))) {
            s128 size = MakeVec4(10.0f, getY(self->transform.scale), 10.0f, 0.0f);
            Matrix m = rotation(self->transform.rotation);
            collision_addBox(1, self->transform.position, &m, size, self, 0x66);
        }
        if (self->camera) {
            ((Link *)self->cameraTarget)->entry = (Entry &)self->cameraAim;
            ((Child *)self->camera)->link = (Link *)self->cameraTarget;
            EntityTransform_drawBox((Entry *)&self->cameraMarker, MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), 0);
            ((Child *)self->camera)->pos = self->cameraPosition;
            ((Child *)self->camera)->dir = self->cameraAim.position;
        }
    }
}
