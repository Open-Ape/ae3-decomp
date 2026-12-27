/*
 * The costume of the ape (Super Monkey): it knocks at things, calls and dances, and it sees when there is a place in front of it
 * where it can go in. Most of its functions are in the header, as in the original.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/travel_actions.h"

extern "C" {
/* A place in the stage that means something to one of the costumes, as far as it is known here. */
struct StageSpot {
    u8 unknown_00[0x50];
    u128 position;
    s32 kind;                       /* 0x60: 5: something for the ape */
};
extern s32 transmitters_count;              /* number of these places */
StageSpot *transmitters_get(s32 index);
}

/* Once per frame: is there a place for the ape in front of the player? Then the prompt number 5 of the display appears within
 * 5 frames; when it is gone the prompt fades in 20. */
void ApeCostume::showSpot(u8 found)
{
    spotFound = found;
    if (found)
        promptStrength = lesser(promptStrength + 0.2f, 1.0f);
    else
        promptStrength = greater(promptStrength - 0.05f, 0.0f);
    f32 strength = promptStrength;
    if (strength > 0.0f)
        StatusValues_setRadar(statusValues_get(), 5, strength, strength);
}

extern const Name16 KNOCK = {"Knock"};

PlayerState *ApeKnock_create(PlayerBody *player)
{
    return new ApeKnock(player);
}

extern const Name16 GREET = {"Greet"};

/* `dance`: the long one. */
PlayerState *ApeGreet_create(PlayerBody *player, bool dance)
{
    return new ApeGreet(player, dance);
}

static inline u128 positionOf(const PlayerBody *player) { return withY(player->mover.position.flat.value, player->mover.position.height.value); }
static inline bool sameText(const simd::Octaword &a, const simd::Octaword &b) { return sameNameAsWord(a.lo, b.lo) && sameNameAsWord(a.hi, b.hi); }

/* The calculations of vector.h, for vectors that are kept as whole numbers. */
static inline u128 wayBetween(u128 from, u128 to)
{
    Vector way;
    way = __builtin_mips5900_vsub(15, (Vector)to, (Vector)from, way);
    return (u128)way;
}

static inline f32 dotOf(u128 a, u128 b)
{
    Vector sum;
    sum = __builtin_mips5900_vmul(15, (Vector)a, (Vector)b, sum);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    return getX(sum);
}

static inline f32 lengthOf(u128 v) { return __builtin_sqrtf(dotOf(v, v)); }

static inline u128 directionOf(u128 v)
{
    Vector r;
    r = __builtin_mips5900_vmul(15, (Vector)v, (Vector)v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, (Vector)v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1)), r);
    return (u128)r;
}

static inline bool isAbove(u128 a, u128 b, f32 limit) { return dotOf(a, b) > limit; }

/* Looks for a place of kind 5 that is at most 20 degrees beside the direction in which the player looks. The distance does not
 * count, except in the stage "tb_saru": there it is at most 300 units. */
void ApeAction::lookForSpot()
{
    PlayerBody *player = this->body;
    bool found = false;
    for (s32 i = 0; i < transmitters_count;) {
        StageSpot *spot = transmitters_get(i);
        f32 limit = fastCos(0.3490658f);
        u128 place = spot->position;
        u128 way = withY(wayBetween(positionOf(player), place), 0.0f);
        u128 direction = directionOf(way);
        /* matching device: counted here, the step moves into the calculation. */
        i++;
        if (isAbove(direction, (u128)player->mover.facing, limit) && spot->kind == 5) {
            if (sameText(*stage_getAreaName(), Octaword_fromText("tb_saru")))
                found = lengthOf(wayBetween(positionOf(player), place)) < 300.0f;
            else
                found = true;
        }
    }
    ape->showSpot(found);
}

CostumeAction *ApeCostume_create(PlayerBody *player)
{
    return new ApeAction(player, new ApeCostume(player));
}
