/*
 * The player as an object of the stage (class "Player"): hands the calls of the stage on to his own code, gives out the parts
 * that other objects talk to, and collects items. Also the names of the models of the player and his car.
 */
#include "game/player/player.h"

/* A text that a function fills in. A static one gets a flag from the compiler, although there is nothing to construct. */
struct NameBuffer : simd::Octaword {
    NameBuffer() {}
};

/* The addresses of these flags, for the comparison with the game. */
asm("D_007421E0 = _ZGVZ27PlayerEntity_getDefaultNameE4name");
asm("D_00742210 = _ZGVZ19playerModel_getNameE4name");
asm("D_00742240 = _ZGVZ24playerModel_getShortNameE4name");
asm("D_00742270 = _ZGVZ22playerCar_getModelNameE4name");

inline void *operator new(__SIZE_TYPE__, void *memory) { return memory; }

extern "C" {
extern void *const PlayerEntity_vtable[], *const Entity_vtable[];
extern void *const PlayerForce_vtable[], *const PlayerItemCatcher_vtable[], *const PlayerHanger_vtable[];

void *_Znwj(u32 size);
void _ZdlPv(void *);

Entity *getTrapSingle();                        /* 0 in stages without a pipe for messages */
Entity *getGenie();                        /* the genie, or 0 */
f32 Vector_dot(u128 a, u128 b);              /* the dot product */
s32 PlayerCostumeState_onHit(PlayerState *costume, Entity *source, s32 shape, const Hit *hit); /* what the costume makes of a hit */
void player_addPellets(s32 pellet, s32 change);     /* pellets of the slingshot */
void Costume_pickUpEnergy(PlayerCostume *costume, bool big); /* energy for a costume: a tenth, or all of it */
void setPlayer(PlayerEntity *player);       /* tells the scripts about the player, 0: he is gone */
void playerSettings_delete();                           /* deletes the settings and the debug object */
void PlayerGrip_destruct_base(PlayerHanger *hanger);       /* its destructor */
void PlayerGrip_reset(void *hanger);               /* he lets go of it */
void PlayerRope_destruct(void *rope);                 /* its destructor */
simd::Octaword Octaword_fromText(const char *text);
extern const char D_00712338[];                 /* "pl": the files of the player begin with it */
simd::Octaword gadget_getModelName(const char *text); /* "gm_b_<text>": a file of a gadget for the character */

/* The parts of the player, as the other objects ask for them. */
static const ShortName PLAYER = { "player" }, MAIN_PLAYER = { "main_player" }, ITEM_CATCHER = { "item_chatcher" },
    FORCE = { "force" }, BAR = { "bar_interface" }, ZONE = { "iZone" }, HANGER = { "iHanger" }, ROPE = { "iRope" },
    DASH_BALL = { "iDashBall" }, HERO_SWITCH = { "iHeroSwitch" };

/* First call in a frame: moves the model to the body and takes over the position for the other objects. */
void PlayerEntity_preDraw(PlayerEntity *self)
{
    Player_preDraw(self->player);
    *(u128 *)&self->position = self->player->body->position();
}

/* Touches and pushes other objects. */
void PlayerEntity_interact(PlayerEntity *self)
{
    Player_interact(self->player);
}

/* One frame of the player. */
void PlayerEntity_update(PlayerEntity *self)
{
    Player_update(self->player);
}

/* Gives out a part by its name, 0 if there is none. The last six are only for objects of a stage with a pipe for messages. */
void *PlayerEntity_query(PlayerEntity *self, u128 part)
{
    if (sameName(part, PLAYER))
        return self->part;
    if (sameName(part, MAIN_PLAYER))
        return self->mainPart;
    if (sameName(part, ITEM_CATCHER))
        return &self->itemCatcher;
    if (sameName(part, FORCE))
        return &self->force;
    if (getTrapSingle()) {
        if (sameName(part, BAR))
            return &self->bar;
        if (sameName(part, ZONE))
            return &self->zone;
        if (sameName(part, HANGER))
            return &self->hanger;
        if (sameName(part, ROPE))
            return self->hanger.rope;
        if (sameName(part, DASH_BALL))
            return &self->dashBall;
        if (sameName(part, HERO_SWITCH))
            return &self->heroSwitch;
    }
    return 0;
}

/* Something hits him. The costume decides what comes of it; see Entity::onHit for the answer. */
s32 PlayerEntity_onHit(PlayerEntity *self, Entity *source, s32 shape, const Hit *hit)
{
    PlayerState *costume = Player_getCostume(self->player);
    s32 answer;
    if (costume)
        answer = PlayerCostumeState_onHit(costume, source, shape, hit);
    else
        answer = 0;
    return answer;
}

/*
 * The matrix of a point of the player; false for an unknown name.
 *   "target0"   where enemies aim: the genie if he is near, the first double of the ninja, otherwise the chest
 *   "target1"   the second double, if there are two
 *   "base", "head", "chest", "waist", "rhand"   parts of the model
 */
s32 PlayerEntity_getMatrix(PlayerEntity *self, u128 point, AxisMatrix *out)
{
    static const ShortName TARGET_0 = { "target0" }, TARGET_1 = { "target1" }, BASE = { "base" }, HEAD = { "head" },
        CHEST = { "chest" }, WAIST = { "waist" }, RIGHT_HAND = { "rhand" };
    Player *player = self->player;
    PlayerBody *body = player->body;
    if (sameName(point, TARGET_0)) {
        if (player_getCostume() == COSTUME_MAGICIAN) {
            Entity *genie = getGenie();
            if (genie) {
                Vec way = subtract(genie->position, self->position);
                if (__builtin_sqrtf(Vector_dot((u128)way, (u128)way)) < 50.0f) {
                    setTranslation(*out, add(genie->position, (Vec)makeVec(0.0f, 15.0f, 0.0f, 0.0f)));
                    return true;
                }
            }
        }
        MainPlayerInterface *part = &self->player->mainPart;
        if (part->countDoubles() > 0) {
            setTranslation(*out, (Vec)part->getDoublePosition(0));
            return true;
        }
        PlayerBody *now = self->player->body;
        *out = now->joints[JOINT_CHEST];
        return true;
    }
    if (sameName(point, TARGET_1)) {
        MainPlayerInterface *part = &player->mainPart;
        if (part->countDoubles() >= 2) {
            setTranslation(*out, (Vec)part->getDoublePosition(1));
            return true;
        }
    }
    if (sameName(point, BASE)) {
        *out = *PlayerBody_getModelMatrix(body);
        return true;
    }
    if (sameName(point, HEAD)) {
        *out = body->joints[JOINT_HEAD];
        return true;
    }
    if (sameName(point, CHEST)) {
        *out = body->joints[JOINT_CHEST];
        return true;
    }
    if (sameName(point, WAIST)) {
        *out = body->joints[JOINT_WAIST];
        return true;
    }
    if (sameName(point, RIGHT_HAND)) {
        *out = body->joints[JOINT_RIGHT_HAND];
        return true;
    }
    return false;
}

/* He touches an item. */
void PlayerItemCatcher_collect(PlayerItemCatcher *self, s32 item)
{
    PlayerEntity *owner = self->owner;
    PlayerBody *body = owner->player->body;

    switch (item) {
    case ITEM_CHIP:
    case ITEM_CHIPS_5:
    case ITEM_CHIPS_10:
        Player_addChips(owner->player, item == ITEM_CHIPS_10 ? 10 : item == ITEM_CHIPS_5 ? 5 : 1);
        break;
    case ITEM_BISCUIT:
        PlayerBody_heal(body, 20.0f);
        break;
    case ITEM_BIG_BISCUIT:
        PlayerBody_heal(body, 100.0f);
        break;
    case ITEM_EXPLOSIVE_PELLET:
        player_addPellets(PELLET_EXPLOSIVE, 1);
        break;
    case ITEM_GUIDED_PELLET:
        player_addPellets(PELLET_GUIDED, 1);
        break;
    case ITEM_ONE_UP:
        Player_addLife(owner->player);
        break;
    case ITEM_ENERGY:
    case ITEM_BIG_ENERGY:
        Costume_pickUpEnergy(body->costume, item == ITEM_BIG_ENERGY);
        break;
    }
}

/* Something pushes him: he is moved and turned along with the matrix. mode as in PlayerBody_carry. */
void PlayerForce_push(PlayerForce *self, const AxisMatrix *matrix, s32 mode)
{
    PlayerEntity *owner = self->owner;
    MainPlayerInterface *player = (MainPlayerInterface *)owner->query(MAIN_PLAYER);
    if (player)
        player->carry(matrix, mode);
}

/* The name of the object: "player". */
const simd::Octaword *PlayerEntity_getDefaultName()
{
    static simd::Octaword name asm("D_007421F0") = Octaword_fromText("player");
    return &name;
}

/* Puts the player into the stage, with the character and the costume from playerStatus. */
PlayerEntity *PlayerEntity_create(const simd::Octaword *name, u128 position, u128 facing)
{
    /* matching device: the name stays in register s2 and the new object comes into s3. */
    register const simd::Octaword *text asm("s2") = name;
    void *memory = _Znwj(sizeof(PlayerEntity));
    asm("" : "+r"(text));
    return new (memory) PlayerEntity(*text, playerStatus.character, playerStatus.costume, position, facing);
}

/* The model of the player as he is now: "pl_b_nrm". Not used. */
const simd::Octaword *playerModel_getName()
{
    static NameBuffer name asm("D_00742220");
    simd::Octaword *result = &name;
    s32 character = playerStatus.character;
    s32 costume = playerStatus.costume;
    *result = playerFile_make(D_00712338, character, costume, 0);
    return result;
}

/* The same without a costume and without "pl_": "b_nrm". The files of a stage are loaded with it. */
const simd::Octaword *playerModel_getShortName()
{
    static NameBuffer name asm("D_00742250");
    simd::Octaword *result = &name;
    *result = playerFile_make(D_00712338, playerStatus.character, COSTUME_NORMAL, 0);
    *result = Octaword_fromText((const char *)result + 3);
    return result;
}

/* The model of the chosen R.C. Car: "gm_b_rcc_1" to "gm_b_rcc_4". */
const simd::Octaword *playerCar_getModelName()
{
    static NameBuffer name asm("D_00742280");
    simd::Octaword *result = &name;
    *result = gadget_getModelName("rcc_1");
    s32 digit = playerStatus.car + '1';
    ((char *)&name)[9] = digit;
    return result;
}

/* Lets go of what he hangs on, then deletes his own code, the settings and the parts. */
static inline void destroy(PlayerEntity *self)
{
    *(void *const **)self = PlayerEntity_vtable;
    void *hanger = self->query(HANGER);
    if (hanger)
        PlayerGrip_reset(hanger);
    void *rope = self->query(ROPE);
    if (rope)
        PlayerGrip_reset(rope);
    delete self->player;
    playerSettings_delete();
    setPlayer(0);
    PlayerRope_destruct(self->hanger.rope);
    self->hanger.methods = PlayerHanger_vtable;
    PlayerGrip_destruct_base(&self->hanger);
    *(void *const **)self = Entity_vtable;
}

void PlayerEntity_destruct(PlayerEntity *self)
{
    destroy(self);
}

void PlayerEntity_delete(PlayerEntity *self)
{
    destroy(self);
    _ZdlPv(self);
}

void PlayerHanger_destruct(PlayerHanger *self)
{
    Frame frame;
    self->methods = PlayerHanger_vtable;
    PlayerGrip_destruct_base(self);
}

void PlayerHanger_delete(PlayerHanger *self)
{
    self->methods = PlayerHanger_vtable;
    PlayerGrip_destruct_base(self);
    _ZdlPv(self);
}

void PlayerHanger_onGrab(PlayerHanger *)
{
}

void PlayerHanger_onRelease(PlayerHanger *)
{
}

}
