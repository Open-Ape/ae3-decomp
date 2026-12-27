/*
 * The Slingback Shooter: aiming, the choice of the ammunition, and when the view through the scope opens.
 * include/game/gadgets/slingshot.h has the classes and the functions that the original had inside them; the shot itself is
 * ScopeView::shoot there. docs/game/gadgets/slingshot.md describes what happens from pushing the stick to the hit.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/slingshot.h"

/* The slingshot is taken into the hand. */
void Slingshot::onSelect()
{
    slingshotInHand = true;
    PlayerBody_setHold(player, 0);
}

/* The slingshot is put away: L2 opens the scope only for looking around. */
void Slingshot::onDeselect()
{
    slingshotInHand = false;
}

/* Where the player looks from: the search for enemies and the shots begin here. */
u128 Slingshot::getEye()
{
    Vector eye = cameras_getEye();
    return (u128)eye;
}

/*
 * Helps the player to aim, every frame while the slingshot is in the scope. When the left stick is pushed less than a fifth
 * of its way and an enemy is near the middle of the picture (within 350 units and 3 degrees), the camera turns to it.
 * Moving the stick ends that at once; after it has been pushed more than a fifth of its way the help can come again.
 */
void Slingshot::updateAimHelp()
{
    f32 stick = D_00649790;
    ScopeControl *control = findScopeControl();
    if (aimHelp == AIM_HELPED && stick > 0.0f) {
        aimHelp = AIM_LET_GO;
        control->turnTo(0);
    }
    if (aimHelp != AIM_FREE && stick > 0.2f)
        aimHelp = AIM_FREE;
    if (aimHelp == AIM_FREE && stick <= 0.2f) {
        u128 direction = getCameraDirection();
        SearchCone cone(getEye(), direction, SEARCH_SHOOTABLE, 350.0f, 3.0f * DEGREE);
        AimList_findTargets(&helpTarget, &cone, 1, true);
        if (helpTarget.count > 0) {
            Target *target = AimList_choose(&helpTarget, 0);
            if (target)
                control->turnTo(target->aimPoint);
        }
        aimHelp = AIM_HELPED;
    }
}

/* Looks for the best so many enemies within 350 units and 3 degrees of the middle of the picture (near ones are better), and
 * marks those of them for homing shots that are not marked yet. */
void Slingshot::findTargets(s32 wanted)
{
    u128 direction = getCameraDirection();
    SearchCone cone(getEye(), direction, SEARCH_SHOOTABLE, 350.0f, 3.0f * DEGREE);
    AimList_findTargets(&targets, &cone, wanted, false);
}

/* Chooses the ammunition (AmmoKind). The marks of the homing shots go when it is chosen or put away. */
void Slingshot::setAmmo(s32 kind)
{
    if (player_getPellet() == AMMO_HOMING || kind == AMMO_HOMING)
        AimList_clear(&targets);
    player_setPellet(kind);
    PlayerEffects_playSound(&player->effects, "COM3_NSYS_Cursor");
}

/* R3: the next kind, also when the player has nothing of it. */
void Slingshot::nextAmmo()
{
    setAmmo((player_getPellet() + 1) % AMMO_KINDS);
}

/* Every frame while the band is pulled: with homing shots the best enemy in the middle of the picture is marked, if
 * it is not marked yet. A fourth one takes the place of the third. */
void Slingshot::collectTarget()
{
    s32 kind = player_getPellet();
    if (player_getPellets(kind) > 0 && kind == AMMO_HOMING)
        theSlingshot->findTargets(1);
}

/* The explosion where the bomb has hit something. It is what does the damage (w_explosion.exdb). */
void BulletEntity_sling_bomb::explode()
{
    startExplosion("sling_explosion", currentPlayer, (u128)position, asBits(unitY()));
    cameras_shake(0.3f, 2.0f, 0.5f, 0.0f);
}

/* The view through the scope for a player with any gadget: the normal state of the player (0x00324A90) asks
 * player_wantsScope and then makes this state. */
PlayerState *ScopeView_create(PlayerBody *player)
{
    return new ScopeView(player);
}

/* The normal clothes of the player make a slingshot when they are put on, also when the player does not own it yet. */
Slingshot *Slingshot_create(PlayerBody *player)
{
    return new Slingshot(player);
}

/* What the player does while the slingshot is in the hand, every frame: a flick of the right stick opens the scope, R3
 * changes the ammunition. In the scope ScopeView::updateSlingshot does the rest. Returns the new state, or 0. */
PlayerState *slingshot_createAction(const PlayerState *state)
{
    static const Name16 SLING_ACTION = {"SlingAction"};
    static const Name16 SCOPE_VIEW = {"ScopeView"};
    PlayerBody *player = state->body;
    u128 running = state->inner->name;
    if (!EQ128(running, SLING_ACTION.name) && !EQ128(running, SCOPE_VIEW.name) && PlayerBody_hasInput(player, INPUT_SWING)
        && PlayerBody_hasInput(player, INPUT_PULL))
        return new SlingAction(player);
    if (PlayerBody_hasInput(player, INPUT_R3))
        theSlingshot->nextAmmo();
    return 0;
}

/*
 * L2 was pressed and the view through the scope may open. With the radar in the hand L2 has another meaning
 * (radar_wantsView). Also asked with a costume. The player has to stand, walk, run, lie or crawl; if not, the buzzer sounds.
 */
s32 player_wantsScope(PlayerBody *player)
{
    if (!PlayerBody_hasInput(player, INPUT_SCOPE) || player->noScope || player->costume->gadget == GADGET_RADAR
        || cameras_getCurrent() == scopeCamera_find())
        return 0;
    s32 action = player->action;
    if (action != ACTION_STAND && action != ACTION_SNEAK && action != ACTION_START_RUN && action != ACTION_RUN
        && action != ACTION_LIE && action != ACTION_CRAWL) {
        if (action != ACTION_RIDE || vehicles_getLatest()->state)
            FirstPersonHelp_show(FirstPersonHelp_get(0), 1);
        return 0;
    }
    return 1;
}
