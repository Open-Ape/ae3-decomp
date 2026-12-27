/* The part of kungfu.cpp that begins the catch of the fighter. It is a file of its own because the order of its instructions is
 * only right without the first scheduling pass of the compiler (see build.flags). */
#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/kungfu.h"

/* matching device: the original reads theKungfuWeapon after the constructor of CatchAction and before the first store of
 * KungfuCatch. The destructor of WeaponReader runs exactly there, and the register carries the address to where it is used: first
 * of the weapon, then of the place in it. */
register void *held asm("t6");
struct WeaponReader {
    PlayerBody *player;

    WeaponReader(KungfuCostume *worn) : player(worn->player) {}
    ~WeaponReader() { held = theKungfuWeapon; }
};

/* The net that the player holds catches; it can also push things away. */
inline KungfuCatch::KungfuCatch(KungfuCostume *worn)
    : CatchAction(WeaponReader(worn).player), kungfu(worn), updatesToStop(0)
{
    held = &((KungfuWeapon *)held)->netEnd;
    hold = (Matrix *)held;
    /* matching device: the number 1 is loaded twice, once for each field. */
    register bool yes asm("t7") = true;
    asm("" : "+r"(yes));
    unknown_198 = yes;
    shoves = true;
}

PlayerState *KungfuCatch_create(KungfuCostume *kungfu)
{
    return new KungfuCatch(kungfu);
}
