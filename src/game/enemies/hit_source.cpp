/*
 * Which hits count for an enemy.
 */
#include "game/enemies/hit_source.h"
#include "game/entity.h"
#include "game/entity/parts.h"
#include "m2c_ee_packed.h"

using simd::Octaword;

extern "C" {
extern const s128 D_006CF230;           /* "enemy" */
extern const s128 D_006CF240;           /* "monkey", the question to the object */
extern const s128 D_006CF250;           /* "weapon", the question to the object */
extern const s128 D_006CF260;           /* "monkey", the beginning of the name of a shot */

/* A boss says that it is a monkey, too: the first one switches this off, the second one on again. */
void boss_hideMonkeyPart();
void boss_showMonkeyPart();
void Octaword_fromText(Octaword *out, const char *text);
/* The settings of a shot, which begin with their name; each function is for one kind of shot. */
const Octaword *weapon_getBulletParams(WeaponPart *weapon);
const Octaword *weapon_getStoneParams(WeaponPart *weapon);
const Octaword *weapon_getMissileParams(WeaponPart *weapon);
const Octaword *weapon_getGrenadeParams(WeaponPart *weapon);
const Octaword *weapon_getBananaTrapParams(WeaponPart *weapon);
const Octaword *weapon_getParalyzerParams(WeaponPart *weapon);
}

/* Whether a name begins with these letters. */
static inline s32 beginsWith(s128 name, s128 letters)
{
    /* matching device: the comparison as five instructions, with the result in the register of the letters. */
    register s128 key asm("t7") = letters;
    m2c_ee_v2di mask;
    m2c_ee_v2di value = (m2c_ee_v2di)name;
    /* ones for each letter that is there */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(key));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    asm("pand %0,%0,%1" : "+r"(value) : "r"(mask));
    asm("pceqw %0,%1,%0" : "+r"(key) : "r"(value));
    s32 same;
    asm("ppach %0,$0,%1; nor %0,%0,$0; sltiu %0,%0,1" : "=r"(same) : "r"(key));
    return same;
}

extern "C" s32 enemy_isHurtBy(Entity *source)
{
    if (!source)
        return 1;
    if (beginsWith(source->name.lo, D_006CF230))
        return 0;
    boss_hideMonkeyPart();
    void *monkey = source->query(D_006CF240);
    boss_showMonkeyPart();
    if (monkey)
        return 0;
    WeaponPart *weapon = (WeaponPart *)source->query(D_006CF250);
    if (weapon) {
        Octaword shot;
        Octaword_fromText(&shot, 0);
        switch ((u32)weapon->shot) {
        case 0: shot = *weapon_getBulletParams(weapon); break;
        case 1: shot = *weapon_getStoneParams(weapon); break;
        case 2: shot = *weapon_getMissileParams(weapon); break;
        case 3: shot = *weapon_getGrenadeParams(weapon); break;
        case 4: shot = *weapon_getBananaTrapParams(weapon); break;
        case 5: shot = *weapon_getParalyzerParams(weapon); break;
        case 6: break;                  /* a returning bullet: the player's, or thrown back by him */
        }
        return !beginsWith(shot.lo, D_006CF260);
    }
    return 1;
}
