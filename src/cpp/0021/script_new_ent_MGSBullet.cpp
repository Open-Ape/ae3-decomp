// script_new_ent_MGSBullet: reads the "tag_..." key of the state (D_006E0AC0), takes the position of its record and
// dispatches on the given name to one of nine position handlers (MGSItem_createBullet ... MGSItem_createRationRespawn).
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    bool operator==(const Name &o) const { return sameName(a, o.a) && sameName(b, o.b); }
};

struct Key {
    s128 low, high;
};

extern "C" {
extern const char D_006E0AC0[], D_006E1EE8[], D_006E1EF8[], D_006E1F08[], D_006E1F10[], D_006E1F20[];
extern const char D_006E1F30[], D_006E1F48[], D_006E1F60[], D_006E1F70[];
Name Octaword_fromText(const char *s) throw();
Key script_getName(void *, int, const char *, const char *);
u128 *script_findPlacement(void *);
void MGSItem_createBullet(s128 position);
void MGSItem_createGrenade(s128 position);
void MGSItem_createBomb(s128 position);
void MGSItem_createRation(s128 position);
void MGSItem_createCboard(s128 position);
void MGSItem_createBulletRespawn(s128 position);
void MGSItem_createGrenadeRespawn(s128 position);
void MGSItem_createBombRespawn(s128 position);
void MGSItem_createRationRespawn(s128 position);
}

extern "C" void script_new_ent_MGSBullet(void *state, const char *name)
{
    Name key = Octaword_fromText(name);
    Key tag = script_getName(state, 2, D_006E0AC0, 0);
    s128 position = script_findPlacement(&tag)[2];
    if (key == Octaword_fromText(D_006E1EE8)) {
        MGSItem_createBullet(position);
        return;
    } else if (key == Octaword_fromText(D_006E1EF8)) {
        MGSItem_createGrenade(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F08)) {
        MGSItem_createBomb(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F10)) {
        MGSItem_createRation(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F20)) {
        MGSItem_createCboard(position);
        return;
    }
    if (key == Octaword_fromText(D_006E1F30)) {
        MGSItem_createBulletRespawn(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F48)) {
        MGSItem_createGrenadeRespawn(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F60)) {
        MGSItem_createBombRespawn(position);
        return;
    } else if (key == Octaword_fromText(D_006E1F70)) {
        MGSItem_createRationRespawn(position);
        return;
    }
}
