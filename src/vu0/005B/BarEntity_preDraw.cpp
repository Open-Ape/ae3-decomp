#include "game/entity/BarEntity.h"
#include "m2c_ee_packed.h"

/* matching device: collapse the four EE word comparisons into one flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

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

struct State { u8 pad[0x90]; bool enabled; };

extern "C" {
extern const s128 D_00715AD0;
Entity *getPlayer();
void func_0028572C(s32, s128, Matrix *, s128, BarEntity *, s32);
Matrix *func_00359E74(Matrix *, s128);
void func_00379EF8(Entry *, s128, s32);
f32 Timer_get(f32 *);
s32 func_0037AB94(const Name &);
void func_00441F40(Matrix *);
void func_005BCD4C(BarEntity *);
}

static inline bool unnamed(BarEntity *self)
{
    bool r = false;
    if (equal(self->settings.condition.lo, 0))
        r = equal(self->settings.condition.hi, 0);
    return r;
}

static inline State *state()
{
    Entity *player = getPlayer();
    State *state = 0;
    if (player)
        state = (State *)player->query(D_00715AD0);
    return state;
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
    func_00441F40(&m);
    return *func_00359E74(&m, q);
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
        ready = func_0037AB94(key);
    }
    if ((u8)ready) {
        if (state()->enabled)
            self->freeTime = 0.0f;
        if (!state()->enabled && Timer_get(&self->freeTime) > 1.0f)
            func_005BCD4C(self);
        if (!nonzero(Timer_get(&self->blockTime))) {
            s128 size = MakeVec4(10.0f, getY((s128 &)self->transform.scale), 10.0f, 0.0f);
            Matrix m = rotation((s128 &)self->transform.rotation);
            func_0028572C(1, (s128 &)self->transform.position, &m, size, self, 0x66);
        }
        if (self->camera) {
            ((Link *)self->cameraTarget)->entry = (Entry &)self->cameraAim;
            ((Child *)self->camera)->link = (Link *)self->cameraTarget;
            func_00379EF8((Entry *)&self->cameraMarker, MakeVec4(1.0f, 1.0f, 0.0f, 1.0f), 0);
            ((Child *)self->camera)->pos = (s128 &)self->cameraPosition;
            ((Child *)self->camera)->dir = (s128 &)self->cameraAim.position;
        }
    }
}
