/* matching device: -fno-strict-aliasing preserves the order in which the rows of the matrix are copied; the rest of the
 * original file is src/game/bosses/common_*.cpp. */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"

struct Player;

/* The part "player" of the player. */
struct PlayerControl {
    virtual s32 getState();                                 /* 0x00 */
    virtual void unknown_04();
    virtual void place(s32 hold, const WorldMatrix &place); /* 0x08: hold 1 stops the player there, 0 lets it go */
};

struct Player {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual PlayerControl *query(u128 part);                /* 0x08 */
};

extern "C" {
extern const u128 D_006B9850;               /* "player" */
/* A local static, written out because its names have no address of their own. */
extern s8 boss_playerPlaceMade;
extern WorldMatrix boss_playerPlace;
Player *getPlayer(void);

/* Puts the player somewhere and holds it there; with release it can move again at once. */
void boss_placePlayer(WorldMatrix place, u8 release)
{
    if (!boss_playerPlaceMade) {
        Matrix_construct(&boss_playerPlace);
        boss_playerPlaceMade = 1;
    }
    boss_playerPlace = place;
    Player *player = getPlayer();
    u128 name = D_006B9850;
    player->query(name)->place(0, boss_playerPlace);
    getPlayer()->query(name)->place(1, boss_playerPlace);
    if (release)
        getPlayer()->query(name)->place(0, boss_playerPlace);
}

}
