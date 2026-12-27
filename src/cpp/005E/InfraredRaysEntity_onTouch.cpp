#include "game/entity/InfraredRaysEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* Names are compared as two consecutive 16-byte values. */
struct Name {
    u128 words[2];
    bool operator==(const Name &o) const { return sameName(words[0], o.words[0]) && sameName(words[1], o.words[1]); }
};

/* matching device: a Hit with integers for its two vectors, which keeps the order of the stores. */
struct IntegerHit { u128 direction, position; f32 power; u128 kind; s64 serial; };

extern "C" {
extern const char D_00719060[], D_00719070[], D_00719088[], D_00719098[], D_007190A8[], D_007190B8[], D_007190C8[],
    D_007190D8[], D_007190E8[], D_007190F8[];
extern u128 D_00719050;
extern s64 D_006A2F28;
Name Octaword_fromText(const char *s) throw();
s32 entity_existsAndIsPlayer(Entity *);
Entity *getPlayer();
void luaParam_setNamespaceFromEntity(s32);
f32 luaParam_getNumber(const char *, f32);
}

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

static inline bool Is(InfraredRaysEntity *self, const Name &o)
{
    return sameName(self->settings.effect.lo, o.words[0]) && sameName(self->settings.effect.hi, o.words[1]);
}

extern "C" void InfraredRaysEntity_onTouch(InfraredRaysEntity *self, Entity *other, s32 otherShape)
{
    if (!entity_existsAndIsPlayer(other))
        return;

    Name *name = (Name *)&self->settings.effect;
    Name none;
    none.words[0] = 0;
    none.words[1] = 0;
    /* The name constructors are conditional even though the final result is discarded. */
#ifdef VERSION_SCPS_15096
    /* This version does not have the name "damage2player.fire". */
    (void)(Is(self, none) ||
           Is(self, Octaword_fromText(D_00719060)) ||
           Is(self, Octaword_fromText(D_00719088)) ||
           Is(self, Octaword_fromText(D_00719098)) ||
           Is(self, Octaword_fromText(D_007190A8)) ||
           Is(self, Octaword_fromText(D_007190B8)) ||
           Is(self, Octaword_fromText(D_007190C8)) ||
           Is(self, Octaword_fromText(D_007190D8)) ||
           Is(self, Octaword_fromText(D_007190E8)));
#else
    (void)(Is(self, none) ||
           Is(self, Octaword_fromText(D_00719060)) ||
           Is(self, Octaword_fromText(D_00719070)) ||
           Is(self, Octaword_fromText(D_00719088)) ||
           Is(self, Octaword_fromText(D_00719098)) ||
           Is(self, Octaword_fromText(D_007190A8)) ||
           Is(self, Octaword_fromText(D_007190B8)) ||
           Is(self, Octaword_fromText(D_007190C8)) ||
           Is(self, Octaword_fromText(D_007190D8)) ||
           Is(self, Octaword_fromText(D_007190E8)));
#endif

    if (*name == Octaword_fromText(D_00719060)) {
        /* matching device: pack the direction in a general register before the first call. */
        s128 direction = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        if (getPlayer()) {
            luaParam_setNamespaceFromEntity((s32)self);
            f32 power = luaParam_getNumber(D_007190F8, 10.0f);
            Entity *target = getPlayer();
            IntegerHit hit;
            hit.direction = direction;
            hit.position = 0;
            hit.power = power;
            hit.kind = D_00719050;
            hit.serial = NextSerial();
            target->onHit(self, otherShape, (const Hit *)&hit);
        }
    }
    self->touchTime = 0;
}
