/*
 * The player's own code between his object in the stage (player.cpp) and his body and states: what happens in a frame, the two
 * parts through which other objects talk to him, and which state follows on the buttons. The states "TopState" and "DebugMove"
 * stand at the end.
 */
#include "game/player/player.h"

extern "C" {
void *_Znwj(u32 size);
void _ZdlPv(void *);

/* the profiler of the developers: a bar with a color for the time between the two calls */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);

PlayerState *PlayerCostumeState_collide(PlayerState *costume);
s32 Costume_isWeaponVisible(PlayerCostume *costume);                          /* whether the model of the gadget in the hand is shown */
bool LostGadget_throwTo(DroppedItem *item, u128 from, u128 to, s32, bool atOnce);    /* throws it; false if there is no ground */
u128 LostGadget_getPosition(DroppedItem *item);                              /* its position */
u128 LostGadget_getEnd(DroppedItem *item);                              /* its rotation */
bool PlayerBody_wantsJump(PlayerBody *body);                               /* wants to jump and may */
s32 PlayerBody_canGrabBar(PlayerBody *body);                                /* a bar is in reach */
s32 PlayerBody_canGrabHanger(PlayerBody *body);                                /* a hanger is in reach */
PlayerState *PlayerClimb_create(PlayerBody *body);                       /* "Climb" */
PlayerState *PlayerHangerState_create(PlayerBody *body, s32);                  /* "Hanger" */
char *playerFile_setPart(char *text, u32 place, const char *part, bool end); /* writes a part into a text of 32 letters */

s32 gameProgress_isSurvival();                                                /* in this kind of stage 1000 chips are a life */
void *statusValues_get();                                              /* the status display */
void StatusValues_setChips(void *display, s32 chips);
void StatusValues_setRestPlayer(void *display, s32 lives);
PlayerState *startCostume(PlayerBody *body, s32 kind, s32, f32 time);  /* the state "Costume" for a kind of costume */
DroppedItem *MainPlayerInterface_getDroppedGadget(MainPlayerInterface *self, s32 gadget);
extern u8 D_00647930;                                               /* 0: chips do not give lives */
extern s32 language_current;                                              /* the same in the Japanese version, 1: they do */
}

Player::Player(const simd::Octaword &name, u128 position, u128 facing) : name(name)
{
    state = 0;
    part.player = this;
    mainPart.player = this;
    body = new PlayerBody(this, position, facing);
}

/* Deletes the states, then the body. */
Player::~Player()
{
}

extern "C" {

static const ShortName COSTUME = { "Costume" };

/* The state with this name, from the outermost one inwards; 0 if there is none. */
PlayerState *Player_findState(Player *self, u128 name)
{
    PlayerState *state = self->state;
    for (;;) {
        if (sameName(state->name, name))
            return state;
        PlayerState *inner = state->inner;
        if (!inner)
            break;
        state = inner;
    }
    return 0;
}

/* The state of the costume. It is 0 only while the player is being made. */
PlayerState *Player_getCostume(Player *self)
{
    return Player_findState(self, COSTUME);
}

/* Places the model for this frame. The profiler calls this "update" and Player_update "step". */
void Player_preDraw(Player *self)
{
    profiler_beginSection("player update", 0x80FF5F00);
    PlayerBody_preDraw(self->body);
    PlayerState_preDrawAll(self->state);
    playerDebug_draw();
    profiler_endSection("player update");
}

/* Touches and pushes other objects, swings at them. */
void Player_interact(Player *self)
{
    PlayerBody_interact(self->body);
    PlayerState_interactAll(self->state);
}

/*
 * One frame: the controller is read, the states act on it, then the body moves and may ask for another state itself (falling,
 * landing, a ledge). During a hit stop only the first and the last part run.
 */
void Player_update(Player *self)
{
    profiler_beginSection("player step", 0x80FF5F00);
    if (!PlayerBody_skipsFrame(self->body)) {
        PlayerBody_beginUpdate(self->body);
        if (self->body->hitStopFrames <= 0) {
            PlayerState *next = PlayerState_updateAll(self->state);
            if (next)
                PlayerState_changeTo(self->state, next);
        }
        PlayerState *costume = Player_getCostume(self);
        if (costume) {
            PlayerState *next = PlayerCostumeState_collide(costume);
            if (next)
                PlayerState_changeTo(self->state, next);
        }
        PlayerBody_endUpdate(self->body);
    }
    profiler_endSection("player step");
}

/* What he does when nothing else is wanted: "Fall" in the air, "LieDown" where he was lying, otherwise "Stand". 0 in water. */
PlayerState *playerState_createResting(PlayerBody *body, s32 blendFrames, bool lieAgain)
{
    f32 one = 1.0f;

    PlayerFace_setMood(&body->face, 0);
    body->lookParts = 3;
    body->lookSpeed = one;
    PlayerBody_startSlide(body, 0.0f);
    if (body->swimming)
        return 0;
    if (PlayerBody_isInAir(body))
        return PlayerFall_create(body, true, one, body->mover.velocity.height.value);
    if (body->lying)
        return PlayerLieDown_create(body, lieAgain);
    return PlayerStand_create(body, blendFrames);
}

static inline bool has(s32 flags, s32 flag) { return flags & flag; }

/*
 * The state that the player asks for with the controller, among those that the request allows; 0 to go on as before. The order
 * is: jump, swing, move, lie down.
 */
PlayerState *playerState_createFromInput(PlayerBody *body, const StateRequest &request)
{
    s32 flags = request.flags;
    bool ready = request.frame >= 0.0f ? request.frame <= PlayerBody_getMotionFrame(body) : true;
    PlayerState *next;
    if (ready) {
        if (has(flags, REQUEST_JUMP) && PlayerBody_wantsJump(body)) {
            f32 zero = 0.0f;
            body->noHoldTime = zero;
            next = PlayerJump_create(body, AIR_JUMP, 1.0f, zero);
            goto done;
        }
        if (has(flags, REQUEST_AIM) && PlayerBody_hasInput(body, INPUT_AIM)) {
            next = playerState_createResting(body, request.blendFrames, has(flags, REQUEST_LIE_AGAIN));
            goto done;
        }
        if (has(flags, REQUEST_MOVE) && PlayerBody_hasInput(body, INPUT_MOVE)) {
            if (body->lying) {
                next = PlayerLieDown_create(body, true);
                goto done;
            }
            if (body->age >= game_pictureTime * 2.0f) {
                next = PlayerRunning_create(body, request.blendFrames);
                goto done;
            }
        }
        if (has(flags, REQUEST_LIE) && PlayerBody_hasInput(body, INPUT_LIE)) {
            next = PlayerLieDown_create(body, body->lying);
            goto done;
        }
    }
    if (has(flags, REQUEST_REST) || (has(flags, REQUEST_REST_AT_END) && PlayerBody_isMotionOver(body)))
        next = playerState_createResting(body, request.blendFrames, has(flags, REQUEST_LIE_AGAIN));
    else
        next = 0;
done:
    return next;
}

/* The state in which he holds on to a bar or a hanger in reach; 0 if there is none, or if he is dead. */
PlayerState *playerState_createHolding(PlayerBody *body)
{
    if (!body->isDead()) {
        if (PlayerBody_canGrabBar(body))
            return PlayerClimb_create(body);
        if (PlayerBody_canGrabHanger(body))
            return PlayerHangerState_create(body, 0);
        return 0;
    }
    return 0;
}

/* Puts another character into the name of a file: "pl_b_nrm" becomes "pl_g_nrm". Not used. */
simd::Octaword *playerFile_setCharacter(simd::Octaword *name, s32 character)
{
    playerFile_setPart((char *)name, 3, playerFile_getCharacter(character), false);
    return name;
}

/* The same for the costume: "pl_b_nrm" becomes "pl_b_knt". Not used. */
simd::Octaword *playerFile_setCostume(simd::Octaword *name, s32 costume)
{
    playerFile_setPart((char *)name, 5, playerFile_getCostume(costume), false);
    return name;
}

/* The part "player" (PlayerInterface). */

s32 PlayerInterface_getAction(PlayerInterface *self)
{
    return self->player->body->action;
}

/* Takes the controls away from the player (true) or gives them back, for demos and menus. With a place he is put there. */
void PlayerInterface_setControlled(PlayerInterface *self, bool on, const AxisMatrix *place)
{
    PlayerBody *body = self->player->body;
    if ((body->controlled != 0) != on) {
        if (on) {
            PlayerBody_setControlled(body, true, place);
            PlayerState *costume = Player_getCostume(self->player);
            if (costume)
                CostumeAction_stopForScene(costume);
        } else {
            PlayerBody_setControlled(body, false, place);
        }
    }
}

/* Whether somebody else has the controls (setControlled). */
bool MainPlayerInterface_isControlled(MainPlayerInterface *self)
{
    return self->player->body->controlled != 0;
}

/* An enemy takes hold of the player (state "Holding") or lets go. False if that is not possible now. */
bool PlayerInterface_hold(PlayerInterface *self, bool on, s32 kind, s32 frames)
{
    PlayerState *costume = Player_getCostume(self->player);
    bool done;
    if (costume)
        done = CostumeAction_setHolding(costume, on, kind, frames);
    else
        done = false;
    return done;
}

/* Hides or shows the player with his gadget. */
void PlayerInterface_setVisible(PlayerInterface *self, bool on)
{
    PlayerBody *body = self->player->body;
    body->visible = on;
    if (on)
        PlayerBody_showGadget(body);
    else
        PlayerBody_hideGadget(body);
}

/* The part "main_player" (MainPlayerInterface). */

/* Moves and turns the player along with a matrix; mode as in PlayerBody_carry. */
void MainPlayerInterface_carry(MainPlayerInterface *self, const AxisMatrix *matrix, s32 mode)
{
    PlayerBody_carry(self->player->body, matrix, mode);
}

/* The player gets into a vehicle (state "Riding") or out of it. False if that is not possible now. */
bool MainPlayerInterface_ride(MainPlayerInterface *self, bool on, void *vehicle)
{
    PlayerState *costume = Player_getCostume(self->player);
    bool done;
    if (costume)
        done = CostumeAction_setRiding(costume, on, vehicle);
    else
        done = false;
    return done;
}

/* The last monkey of the stage is caught: slow motion and flashes. */
void MainPlayerInterface_startClear(MainPlayerInterface *self, bool on)
{
    PlayerState *costume = Player_getCostume(self->player);
    if (costume)
        CostumeAction_slowDown(costume, on);
}

/* The player comes into the stage with the state "Warpin". */
void MainPlayerInterface_warpIn(MainPlayerInterface *self, f32 time)
{
    PlayerState *costume = Player_getCostume(self->player);
    if (costume)
        CostumeAction_warpIn(costume, time);
}

/* The dance at the end of a stage and the way out: the state "Clear". */
void MainPlayerInterface_clear(MainPlayerInterface *self)
{
    PlayerState *costume = Player_getCostume(self->player);
    if (costume)
        CostumeAction_clearStage(costume);
}

/* An object that he drags or pushes tells where it is, in each frame. */
void MainPlayerInterface_dragFrom(MainPlayerInterface *self, u128 point)
{
    PlayerBody *body = self->player->body;
    body->dragPoint = point;
    body->dragging = true;
}

/* A monkey picks up the gadget that lies on the ground: GADGET_CLUB or GADGET_NET. */
bool MainPlayerInterface_removeGadget(MainPlayerInterface *self, s32 gadget)
{
    s32 slot = droppedGadget_getSlot(gadget);

    return PlayerBody_loseDroppedGadget(self->player->body, slot);
}

/* The gadget falls to the ground again, for example out of the hand of a monkey. False if it lies there already. */
bool MainPlayerInterface_dropGadget(MainPlayerInterface *self, s32 gadget, u128 from, u128 to, bool atOnce)
{
    if (MainPlayerInterface_getDroppedGadget(self, gadget))
        return false;
    s32 slot = droppedGadget_getSlot(gadget);
    if (slot == -1)
        return false;
    PlayerBody *body = self->player->body;
    DroppedItem *item = PlayerBody_createDroppedGadget(body, gadget);
    bool falls = LostGadget_throwTo(item, from, to, 0, atOnce);
    if (falls) {
        body->droppedGadgets[slot] = item;
        return true;
    }
    delete item;
    return false;
}

/* Where the gadget lies. False if it does not lie on the ground. */
bool MainPlayerInterface_findGadget(MainPlayerInterface *self, s32 gadget, u128 *rotation, u128 *position)
{
    DroppedItem *item = MainPlayerInterface_getDroppedGadget(self, gadget);
    bool found;
    if (item) {
        *rotation = LostGadget_getPosition(item);
        *position = LostGadget_getEnd(item);
        found = true;
    } else {
        found = false;
    }
    return found;
}

/* Touches the objects around him outside of the usual order. */
void MainPlayerInterface_touch(MainPlayerInterface *self)
{
    PlayerBody_touchObjects(self->player->body);
}

/* The player has caught a monkey (who is he himself), or is caught by one in a mini game: the state "Getyou". */
void MainPlayerInterface_getCaught(MainPlayerInterface *self, Entity *who, void *how)
{
    PlayerState *costume = Player_getCostume(self->player);
    if (costume)
        CostumeAction_beginCatch(costume, who, how);
}

/* The gadget that lies on the ground; 0 if he has it. */
DroppedItem *MainPlayerInterface_getDroppedGadget(MainPlayerInterface *self, s32 gadget)
{
    s32 slot = droppedGadget_getSlot(gadget);
    if (slot != -1)
        return self->player->body->droppedGadgets[slot];
    return 0;
}

/* Whether the model of the gadget in his hand is shown. */
s32 MainPlayerInterface_isModelShown(MainPlayerInterface *self)
{
    s32 shown = 0;
    PlayerCostume *costume = self->player->body->costume;
    if (costume)
        shown = Costume_isWeaponVisible(costume);
    return shown;
}

/* Adds chips. 100 of them (1000 in some stages) become a life. */
void Player_addChips(Player *self, s32 chips)
{
    s32 total = playerStatus.chips + chips;
#ifdef VERSION_SCPS_15096
    s32 limit = -1;
    if (language_current == 1)
        limit = 100;
#else
    s32 limit = -1;
    if (D_00647930)
        limit = 100;
#endif
    if (gameProgress_isSurvival())
        limit = 1000;
    if (limit > 0 && total >= limit) {
        total -= limit;
        Player_addLife(self);
        PlayerEffects_playSound(&self->body->effects, "COM2_SYS_Tshirt_Get1");
    }
    PlayerStatus_setChips(&playerStatus, total);
    StatusValues_setChips(statusValues_get(), total);
}

void Player_addLife(Player *)
{
    PlayerStatus_addLives(&playerStatus, 1);
    StatusValues_setRestPlayer(statusValues_get(), 1);
}

/* 0: he stands, 1: he is low (lies, crawls, swims), 2: he hides. */
s32 MainPlayerInterface_getPosture(MainPlayerInterface *self)
{
    return PlayerBody_getPosture(self->player->body);
}

}

/*
 * The state "TopState".
 */

/* First step: the costume. step is set twice because the first update of the costume can already ask for another state. */
PlayerState *PlayerTopState::begin()
{
    step = &PlayerTopState::stay;
    putOnCostume();
    step = &PlayerTopState::stay;
    return PlayerState_updateAll(this);
}

/* From then on it only holds the costume. */
PlayerState *PlayerTopState::stay()
{
    return 0;
}

/* The costume that he wore when he left the last stage, as long as its time is not over; and he stands. */
void PlayerTopState::putOnCostume()
{
    f32 time = playerStatus.costumeTime;
    PlayerBody *body = this->body;
    s32 kind = 0.0f < time ? player_getCostume() : COSTUME_NORMAL;
    PlayerState_changeTo(this, startCostume(body, kind, 0, time));
    body->action = ACTION_STAND;
    f32 zero = 0.0f;
    body->costume->unknown_20 = zero;
    body->costume->changeWait = zero;
    PlayerBody_resetMotions(body);
    PlayerBody_resetEffects(body);
}

/*
 * The state "DebugMove": while R1 and R2 are held (with one controller, L1 must not be held), he flies: the left stick moves him, the
 * right one up and down.
 */

/* First step: everything is filled up, he stands in the air and nothing can touch him. */
PlayerState *PlayerDebugMove::begin()
{
    Frame frame;
    PlayerBody *body = this->body;
    f32 speed = 0.0f;

    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_NO_HOLD | STATE_KEEPS_LANDING | STATE_NO_FALL | STATE_NO_LEDGE
        | STATE_NO_WALLS | STATE_NO_GROUND;
    body->action = ACTION_PERFORM;
    fillUp();
    body->ground.attribute = 0;
    body->ground.lastAttribute = 0;
    body->ground.material = 0;
    body->ground.liquid = 0;
    Mover_reset(&body->mover);
    body->setFlatSpeed(Vector_withHeight(0, 0.0f));
    body->setRiseSpeed(simd_getY(0));
    PlayerBody_startHitStop(body, 0);
    PlayerBody_startSlide(body, speed * -78.0f);
    MotionPlayer_clearQueue(PlayerBody_getMotion(body)->layers);
    PlayerBody_playStanding(body, 5);
    step = &PlayerDebugMove::fly;
    return PlayerState_updateAll(this);
}

static inline f32 clamp(f32 value, f32 limit)
{
    return value >? -limit <? limit;
}

/* The controller that moves him here: the second one if the game is tested with two. */
static inline StickInput *sticksOf(PlayerBody *body)
{
    if (game_buildKind) {
        StickInput *sticks = stickInputs;
        return sticks + 1;
    }
    return body->debugSticks;
}

/* Moves him; ends when the buttons are let go. */
PlayerState *PlayerDebugMove::fly()
{
    Frame frame;
    PlayerBody *body = this->body;
    if (!PlayerBody_hasInput(body, INPUT_DEBUG_MOVE)) {
        body->setFlatSpeed(Vector_withHeight(0, 0.0f));
        body->setRiseSpeed(simd_getY(0));
        PlayerBody_leaveGround(body, AIR_FALL);
        return playerState_createResting(body, 6, false);
    }

    PlayerBody_lean(body, 0.27925265f, 0.25f, 10.0f, 0.1f);
    StickInput *sticks = sticksOf(body);
    f32 push = sticks->leftLength;
    if (push < 0.2f) {
        body->setFlatSpeed(0);
        body->stopTurning();
    } else {
        u128 direction = sticks->leftDirection;
        Vec change = scale((Vec)direction, push * 60.0f);
        VectorTween_push(&body->mover.velocity.flat, (u128)change, 300.0f);
        Heading_turnTo(&body->mover.facing, direction, 10.471973f);
    }

    if (sticks->rightLength < 0.2f) {
        body->setRiseSpeed(0.0f);
    } else {
        f32 limit = 300.0f;
        body->setRiseSpeed(clamp(body->mover.velocity.height.value + getZ(sticks->right) * -12000.0f, limit));
    }
    return 0;
}

/* The settings of the stage, but the camera follows him at once. */
void PlayerDebugCamera::apply(void *camera)
{
    struct Follow {
        s32 height;
        f32 unknown_04, unknown_08;
        s32 distance;
        f32 unknown_10, unknown_14;
        s32 flags;
        u8 pad1C[76];
    };
    Follow *now = (Follow *)((u8 *)camera + 0x204);
    *now = *(Follow *)((u8 *)camera + 0x26C);
    now->flags &= ~0x25B;
    now->unknown_04 = now->unknown_10 = game_pictureTime;
    now->unknown_08 = game_pictureTime * 10.0f;
    now->unknown_14 = game_pictureTime * 2.0f;
}
