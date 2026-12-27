/* MGSPlayerBody_stateLayBomb: the bomb state of the player's gadget handler (MGSPlayerBody_stateReadyBomb enters it). On entry it builds a frame
 * from the facing direction, 4 units ahead at the actor's height plus 2, and drops the bomb there when the place is
 * free; the gauge is lowered and the gadget put away when it is used up. The state ends after its duration. */
#include "game/entity/MGSPlayerEntity.h"

/* matching device: use VU0 arithmetic and its constant vector. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name {
    s128 q[2];
    /* matching device: copy both quadwords into the by-value argument. */
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* The rows are 128-bit integers: vector-typed rows would conflict with the float loads. */
struct Matrix {
    s128 side, up, forward, position;
};

static inline bool ready(const MGSPlayerSlot &slot)
{
    if (slot.limit > 0) {
        if (slot.amount <= 0)
            return false;
    }
    return true;
}

extern "C" {
extern f32 game_pictureTime;
extern const char D_006FE3E0[];
extern Name D_006FE3A0, D_006FE3C0;
void Matrix_construct(Matrix *);
s32 mgsBomb_putOnGround(Vec *);
s128 *slingshot_getName(void);
/* matching device: the pointers are typed; the definition takes four words. */
s32 MGSBombEntity_create(s128 *, const char *, Entity *, Matrix *);
/* matching device: the name is passed by value; the definitions take its address as a word. */
s32 Puppet_showAttached(MGSPlayerBody *, Name, s32);
s32 Model_showAttached(void *, Name, s32);
s32 MGSPlayerBody_reactToHit(MGSPlayerBody *);
void MGSPlayerBody_stateStandOrRun(MGSPlayerBody *);
void MGSPlayerBody_stateLayBomb(MGSPlayerBody *self);
}

static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }

static inline Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline Vec withY(s128 v, f32 y)
{
    Words xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"((Words)v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

void MGSPlayerBody_stateLayBomb(MGSPlayerBody *self)
{
    if (self->stateTime == 0) {
        self->stateTime = game_pictureTime * 15.5f;
        Matrix frame;
        Matrix_construct(&frame);
        s128 forward = self->direction;
        Vec up = unitY();
        Vec side = cross(up, (Vec)forward);
        frame.side = raw(side);
        frame.up = raw(up);
        frame.forward = forward;
        frame.position = raw(add(withY(self->position, self->height + 2.0f), scale((Vec)forward, 4.0f)));
        if (mgsBomb_putOnGround((Vec *)&frame.position)) {
            if (MGSBombEntity_create(slingshot_getName(), D_006FE3E0, self->owner, &frame)) {
                if (self->slots[3].limit >= 0) {
                    if (--self->slots[3].amount < 0)
                        self->slots[3].amount = 0;
                }
            }
            if (!ready(self->slots[self->weapon])) {
                Puppet_showAttached(self, D_006FE3A0, 0);
                Model_showAttached(self->weaponModel, D_006FE3C0, 0);
            }
        }
    }
    if (self->flags & 0x800000)
        self->flags |= 0x1008;
    if (MGSPlayerBody_reactToHit(self))
        return;
    self->stateTime += game_pictureTime;
    self->flags |= 0x20;
    if (self->stateDuration <= self->stateTime) {
        self->stateTime = 0;
        self->flags |= 0x10;
        self->state = MGSPlayerBody_stateStandOrRun;
    }
}
