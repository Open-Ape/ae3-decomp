#include "game/entity/boss_bossBase.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw on float words. The zw half is an s128 so that the pair shared by
   the four gear positions keeps its own register copy, which puts its constants first in the schedule. */
static inline Vec MakeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw;
    Vec xy;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((Vec)zw, xy);
}

static inline Vec SplatVec(f32 v)
{
    Vec half;
    asm("ppacw %0,%1,%1" : "=r"(half) : "r"(v));
    return __builtin_mips5900_ppacw(half, half);
}

struct Name { s128 lo, hi; };
struct GearNames { const char *name[4]; };

/* Field names are inferred from the debug menu entries and the gear lookups. */
struct boss_Giar : boss_bossBase {
    void *gear[4];
    u8 pad134[0xC];
    Vec pos[4];
    f32 angle[4];
    f32 speed[4];

    boss_Giar();
};

extern "C" {
extern u8 boss_Giar_vtable[];
extern const char D_006C3398[], D_006C34C8[], D_006C34D0[];
extern const char D_006C34E0[], D_006C34E8[], D_006C34F0[], D_006C34F8[];
extern const GearNames D_006C34B8;
extern const f32 D_006C34FC;
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(boss_Giar *, const Name &, Vec, s32);
/* matching device: the result is used as a pointer; the matched definition returns a word. */
void *func_00103E60(boss_Giar *, const char *, const char *);
/* matching device: the text is passed as a pointer; the matched definition takes a word. */
void func_0010E2FC(void *, s32, const char *);
/* matching device: the last two arguments are passed as pointers; the matched definition takes words. */
void func_0010E024(void *, f32, f32, f32, boss_Giar *, s32, const char *, f32 *);
void boss_Giar_construct(boss_Giar *self);
}

void boss_Giar_construct(boss_Giar *self)
{
    boss_bossBase_construct_base(self, Octaword_fromText(D_006C34C8), SplatVec(0.0f), 6);
    *(void **)self = boss_Giar_vtable;
    /* matching device: the empty constructors of the four positions leave this loop. */
    for (s32 n = 3; n != -1; --n) {}

    GearNames names = D_006C34B8;
    for (s32 i = 0; i < 4; i++)
        self->gear[i] = func_00103E60(self, D_006C3398, names.name[i]);

    void **menu = &self->f94;
    self->pos[0] = MakeVec(3.0f, 99.0f, -90.0f, 0.0f);
    self->pos[1] = MakeVec(-6.0f, 133.0f, -90.0f, 0.0f);
    self->pos[2] = MakeVec(-14.0f, 163.0f, -90.0f, 0.0f);
    self->pos[3] = MakeVec(-7.0f, 197.0f, -90.0f, 0.0f);
    self->speed[0] = 1.0f;
    self->speed[1] = -1.0f;
    self->speed[2] = 1.0f;
    self->speed[3] = -1.0f;
    self->angle[0] = self->angle[1] = self->angle[2] = self->angle[3] = 0.0f;

    /* matching device: the four speed addresses are formed before the menu title call. */
    f32 *speed0 = &self->speed[0], *speed1 = &self->speed[1];
    f32 *speed2 = &self->speed[2], *speed3 = &self->speed[3];
    func_0010E2FC(menu, 0, D_006C34D0);
    f32 limit = D_006C34FC;
    func_0010E024(menu, 0.01f, -limit, limit, self, 0, D_006C34E0, speed0);
    func_0010E024(menu, 0.01f, -limit, limit, self, 0, D_006C34E8, speed1);
    func_0010E024(menu, 0.01f, -limit, limit, self, 0, D_006C34F0, speed2);
    func_0010E024(menu, 0.01f, -limit, limit, self, 0, D_006C34F8, speed3);
}
