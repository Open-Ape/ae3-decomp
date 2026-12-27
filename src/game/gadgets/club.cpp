/*
 * What all gadgets have in common (Gadget), the club or net that lies on the ground (LostGadget), and the Stun Club: the club
 * itself (Club) and how the player swings it. include/game/gadgets/club.h has the classes and the functions that the original
 * had inside them, gadget.h the class Gadget. docs/game/gadgets/club.md tells how it all works together.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/club.h"
#include "m2c_ee_packed.h"

/* ---- Gadget: the same for all gadgets ---- */

/* The short name of a kind of gadget, which is part of the names of its model and motions: "clb", "net", ... */
const char *gadget_getKindName(u32 kind)
{
    if (kind >= 12)
        return "";
    return D_006971A8[kind];
}

Gadget::~Gadget() {}

/* The name of a gadget's model for the hero who is played: gm_b_net or gm_g_net. */
simd::Octaword gadget_getModelName(const char *kind)
{
    /* matching device: the register of the original. */
    register const char *text asm("$17") = kind;
    asm("" : "+r"(text));
    return playerFile_make("gm", player_getCharacter(), -1, text);
}

/* The gadget is taken into the hand. */
void Gadget::select()
{
    shown = false;
    selected = true;
    if (player->gadgetShown)
        pop(true);
    onSelect();
}

/* The gadget is put away. */
void Gadget::deselect()
{
    selected = false;
    ModelHolder_setShown(this, false);
    onDeselect();
}

/* The model is shown or hidden (ModelHolder_setShown). */
void Gadget::onVisible(bool visible)
{
    setModelVisible(visible);
    shown = visible;
}

/* The gadget in the hand springs up (from half its size), or grows a little and shrinks to nothing. */
void Gadget::pop(bool appears)
{
    if (!selected)
        return;
    ModelHolder_setShown(this, true);
    if (appears) {
        popSize = -0.5f;
        popSpeed = 2.5f;
    } else {
        shown = false;
        popSize = 1.3f;
        popSpeed = 0.5f;
    }
    gadget_playPopSound(model);
}

/* Puts the gadget into the hand before it is drawn, and gives it its size. */
void Gadget::preDraw()
{
    if (lost)
        return;
    if (!player->visible)
        ModelHolder_setShown(this, false);
    s32 number = ((GadgetModel *)player->model->node)->unknown_24;
    if (model->unknown_24 != number)
        ModelNode_setMaterial(model, number);
    attach();
    f32 normal = 1.0f;
    if (!shown)
        normal = 0.0f;
    f32 size = normal + popSize;
    /* matching device: the original made the matrix that changes the size in a function, which returned a copy of it. The three
     * matrices lie on the stack in this order. */
    u128 rows[12];
    Matrix &place = *(Matrix *)rows, &scale = *(Matrix *)(rows + 4), &scaleMade = *(Matrix *)(rows + 8);
    Matrix *hand = ModelNode_getMatrix(model);
    Matrix_construct(&scaleMade);
    scale.row[3] = (u128)vf0;
    register Vector sizes asm("vf1") = (Vector)makeVec(size, size, size, 0.0f);
    scaleMade.row[3] = (u128)vf0;
    Vector right = __builtin_mips5900_vsub(14, sizes, sizes, sizes);
    Vector up = __builtin_mips5900_vsub(13, sizes, sizes, sizes);
    Vector forward = __builtin_mips5900_vsub(11, sizes, sizes, sizes);
    scaleMade.row[0] = (u128)right;
    scale.row[0] = (u128)right;
    scaleMade.row[1] = (u128)up;
    scale.row[1] = (u128)up;
    scaleMade.row[2] = (u128)forward;
    scale.row[2] = (u128)forward;
    Matrix_construct(&place);
    Matrix_multiply(&place, hand, &scale);
    ModelNode_setMatrix(model, &place);
}

/* Would let the gadget act on other objects in every frame. No caller is known: the clothes call only preDraw and update. */
void Gadget::interact()
{
    if (!lost)
        onInteract();
}

/* Once per frame: moves popSize like a spring that comes to rest at 0. A gadget that vanishes is hidden when
 * it has shrunk to nothing. */
void Gadget::update()
{
    if (lost)
        return;
    f32 distance = popSize;
    f32 size = distance;
    distance = __builtin_fabsf(distance);
    if (distance > 0.0f) {
        f32 speed = popSpeed;
        size += speed * game_pictureTime;
        popSize = size;
        popSpeed = (speed - size * 12.0f) * 0.6f;
        if (!shown && size < 0.0001f) {
            popSize = 0.0f;
            setModelVisible(false);
        }
    }
    onUpdate();
}

/* The sound of a gadget that appears or disappears. */
void gadget_playPopSound(GadgetModel *model)
{
    void *source = model->colors;
    boss_ColorFlash_start(source, colorFlash_getWhiteKeys(), 1.0f, 0.7f);
}

/* What a gadget without a place and a model of its own does: nothing. */
void Gadget::attach() {}

void Gadget::setModelVisible(bool) {}

/* ---- LostGadget: the club or net on the ground ---- */

inline LostModelNames::LostModelNames(s32 which)
    : model(gadget_getModelName(gadget_getKindName(droppedGadget_getGadget(which)))),
      otherModel(gadget_getModelName(gadget_getKindName(droppedGadget_getGadget(which))))
{
    asm volatile("" : : : "memory"); /* matching device: sequence memory accesses */
}

/* Only makes it; throwTo gives it its place. */
LostGadget::LostGadget(Player *loser, s32 number)
    : LostModel(LostModelNames(number)), areaKey(lostGadget_getAreaKey(number)),
      positionKey(lostGadget_getPositionKey(number)), owner(loser), which(number), age(0.0f)
{
}

/* The effect ends with it. */
LostGadget::~LostGadget()
{
    EffectHandle_remove(&glow);
}

/* Puts the effect 4 units over the gadget, and enters the gadget into the list in which the Monkey Radar looks. */
void LostGadget::preDraw()
{
    ModelHolder_setShown(this, true);
    EffectObject *shown = EffectHandle_placement(&glow);
    shown->place.row[3] = withW(asBits(add((Vector)getPosition(), (Vector)makeVecHighFirst(0.0f, 4.0f, 0.0f, 0.0f))), 1.0f);
    transmitters_add(TARGET_LOST_GADGET, &positionKey, ModelNode_getMatrix(model));
    /* matching device: keeps the last call a call, and the order of its arguments. */
    s32 unused;
    asm("" : "=r"(unused));
}

/* After one second the player can have it back: from 9 units away; and from 20 units if the line from 10 units over the player to
 * 5 units over the gadget meets something, so probably when a wall keeps the player from coming nearer. */
void LostGadget::interact()
{
    if (age >= 1.0f) {
        bool taken = false;
        PlayerBody *player = owner->body;
        u128 target = player->position();
        Vector here = (Vector)getPosition();
        f32 distance = length(subtract((Vector)target, here));
        if (distance < 9.0f)
            taken = true;
        if (distance < 20.0f) {
            Vector from = (Vector)makeVec(0.0f, 10.0f, 0.0f, 0.0f);
            from = add((Vector)target, from);
            Vector to = add((Vector)getPosition(), (Vector)makeVec(0.0f, 5.0f, 0.0f, 0.0f));
            LineHit hit((u128)from, (u128)to, 0, 0, 0);
            if (hit.found)
                taken = true;
        }
        if (taken)
            PlayerBody_pickUpGadget(player, which);
    }
}

/* After 0.75 seconds the effect begins that shows where the gadget is. */
void LostGadget::update()
{
    age += game_pictureTime;
    if (age >= 0.75f && !EffectHandle_isAlive(&glow)) {
        EffectNumber effect;
        const char *text = which == LOST_CLUB ? club_getLostEffect() : "fx_ape_emotion_getnet";
        simd::Octaword name = Octaword_fromText(text);
        effects_playAt(&effect, &name, getPosition());
        (EffectNumber &)glow = effect;
    }
}

/* The shape: three spheres in a row along the handle. */
void LostGadget::virtual_18()
{
    void *body = this->body;
    f32 one = 1.0f;
    /* matching device: the register of the original, and the number is kept until here, so that the two zeros are put together
     * first. */
    register Vector front asm("s1") = (Vector)vectorOf(0.0f, 0.0f, one, 0.0f);
    asm("" : "+r"(front) : "r"(one));
    Vector side = cross(front, unitX());
    Vector tip = scale(front, 10.0f);
    FallingBody_addSphere(body, add(tip, scale(side, -3.0f)), 3.0f);
    FallingBody_addSphere(body, add(tip, scale(side, 3.0f)), 4.0f);
    Vector handle = scale(front, -3.0f);
    FallingBody_addSphere(body, handle, 2.0f);
    FallingBody_setPivot(body, add(scale(add(tip, handle), 0.5f), (Vector)vectorOf(-0.7f, 0.0f, 0.0f, 0.0f)));
    FallingBody_setWeight(body, 2.5f);
    FallingBody_setRightTurns(body, 8.0f);
    asm(""); /* matching device: the call before it stays a call */
}

/* The same as getY, for a number of 128 bits. */
static inline f32 heightOf(u128 v)
{
    f32 y;
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w((VectorWords)v)));
    return y;
}

/* Lets the gadget fly from the one who lost it to a place on the ground, or puts it there at once (when the player comes back to
 * the stage), and notes in the table of the stage where it is. False if there is no place for it where a monkey could walk;
 * `anywhere` allows that. */
bool LostGadget::throwTo(u128 from, u128 to, bool liesAlready, bool anywhere)
{
    s32 failed = 0;
    if (!findPlace(from, to)) {
        if (anywhere)
            asm("" : "+r"(failed)); /* matching device: keeps this way apart until the test */
        else
            failed = 1;
    }
    if ((u8)failed) {
        getStageValues()->set(areaKey, StageValue(0, 0));
        getStageValues()->set(positionKey, StageValue(0, 0));
        return false;
    }
    age = 0.0f;
    ModelHolder_addMover(this);
    if (liesAlready) {
        void *body = this->body;
        start = from;
        end = from;
        PointTween *flight = FallingBody_getPath(body);
        u128 place = end;
        u128 ground = withY(place, 0.0f);
        f32 height = heightOf(place);
        flight->flat.start = ground;
        flight->flat.value = ground;
        flight->flat.duration = 0.0f;
        flight->flat.time = 0.0f;
        /* matching device: the last store of the place waits for the height. */
        asm("" : "+r"(ground));
        flight->height.value = height;
        flight->height.end = height;
        flight->height.start = height;
        flight->flat.end = ground;
        flight->height.duration = 0.0f;
        flight->height.time = 0.0f;
    } else {
        f32 factor = randomRange(0.9f, 1.1f);
        f32 seconds = factor * 1.4f;
        FallingBody_throwTo(body, start, end, seconds, factor * 30.0f, -200.0f);
        PointTween *flight = FallingBody_getPath(body);
        u128 ground = VectorTween_getValueAt(&flight->flat, seconds);
        f32 height = Tween_getValueAt(&flight->height, seconds);
        end = withY(ground, height);
        FallingBody_turnAtRandom(body, randomRange(1.0f, 1.3f));
        simd::Octaword name = Octaword_fromText("fx_pl_com_HitKnight");
        EffectNumber effect;
        VectorWords place = (VectorWords)start;
        VectorWords size = __builtin_mips5900_ppacw((VectorWords)packPair(0.8f, 0.0f), (VectorWords)packPair(0.8f, 0.8f));
        effects_playScaled(&effect, &name, place, size);
    }
    getStageValues()->set(areaKey, *stage_getAreaName());
    getStageValues()->set(positionKey, StageValue(end, 0));
    return true;
}

/* Finds where the gadget lands: as far towards `to` as the polygons for the monkeys go, at the height of the last one (5 %
 * nearer to the start). False without such a place; then it stays where it begins. */
s32 LostGadget::findPlace(u128 from, u128 to)
{
    WalkArea *area = NavGraph_findTriangle(navGraphs, from);
    if (area && attrVolumes_find(NavTriangle_getCentre(area)))
        area = 0;
    if (!area) {
        start = end = from;
        return false;
    }
    start = from;
    WalkPolygon *polygon = 0;
    end = navTriangle_followLine(area, from, to, &polygon);
    if (!polygon) {
        start = end = from;
        return false;
    }
    u128 a = NavTriangle_getCorner(polygon, 0);
    u128 b = NavTriangle_getCorner(polygon, 1);
    u128 c = NavTriangle_getCorner(polygon, 2);
    Vector normal = cross(subtract((Vector)b, (Vector)a), subtract((Vector)c, (Vector)b));
    u128 reached = end;
    Vector part = __builtin_mips5900_vmul(15, normal, (Vector)reached, normal);
    f32 y = (getX(dotVec(normal, (Vector)a)) - getX(part) - getZ(part)) / getY(normal);
    u128 place = asBits(add(scale((Vector)start, 0.050000012f), scale((Vector)withY(reached, y), 0.95f)));
    end = place;
#ifndef VERSION_SCPS_15096
    /* Nothing may be in the way, 4 units over the ground. */
    Vector up = scale(unitY(), 4.0f);
    LineHit hit(asBits(add((Vector)start, up)), asBits(add((Vector)place, up)), 0, 0, 0);
    if (hit.found) {
        start = end = from;
        return false;
    }
#endif
    return true;
}

/* Where it is now. */
u128 LostGadget::getPosition() const
{
    PointTween *flight = FallingBody_getPath(body);
    return withY(flight->flat.value, flight->height.value);
}

/* Where it comes down. */
u128 LostGadget::getEnd() const
{
    return end;
}

static inline void clear(u128 *halves)
{
    halves[0] = 0;
    halves[1] = 0;
}

/* The three keys of a lost gadget in the table of the stage: the part of the stage and the position where it lies, and whether a
 * monkey has it. */
simd::Octaword lostGadget_getAreaKey(s32 which)
{
    simd::Octaword key;
    clear(&key.lo);
    sprintf((char *)&key, "drop_%s_area", gadget_getKindName(droppedGadget_getGadget(which)));
    return key;
}

simd::Octaword lostGadget_getPositionKey(s32 which)
{
    simd::Octaword key;
    clear(&key.lo);
    sprintf((char *)&key, "drop_%s_position", gadget_getKindName(droppedGadget_getGadget(which)));
    return key;
}

simd::Octaword lostGadget_getMonkeyKey(s32 which)
{
    simd::Octaword key;
    clear(&key.lo);
    sprintf((char *)&key, "drop_%s_monkey", gadget_getKindName(droppedGadget_getGadget(which)));
    return key;
}

/* ---- Club ---- */

/* The club is taken into the hand. */
void Club::onSelect()
{
    PlayerBody_setHold(player, 0);
    stretch = stretchWanted = 0.0f;
}

/* The club is put away: nothing to do. */
void Club::onDeselect() {}

/* Puts the club into the hand and stretches it, before it is drawn. */
void Club::attach()
{
    Animator *animator = model->object->animator;
    Matrix *joints = Animator_getLocalMtxArray(animator);
    f32 normal = 1.0f;
    Matrix *joint = joints + endJoints[0];
    f32 longer = stretch;
    f32 thick = longer * 1.3f + normal;
    joint->row[0] = m2c_ee_vec4_bits(thick, 0, 0, 0);
    joint->row[1] = m2c_ee_vec4_bits(0, thick, 0, 0);
    joint->row[2] = m2c_ee_vec4_bits(0, 0, longer + normal, 0);
    Animator_onLocalMtxChanged(animator);
    PlayerBody_putOnJoint(player, model, JOINT_RIGHT_HAND);
    updateEnds();
    asm(""); /* matching device: the call before it stays a call */
}

/* held: the club is down already from a swing in the air. whirls: the player begins to whirl at once. */
ClubStandSwing *ClubStandSwing_create(PlayerBody *player, u8 held, u8 whirls)
{
    return new ClubStandSwing(player, held, whirls);
}

/* What the club hits in this frame, between two spheres of this radius at its ends. Without a swing nothing is counted; without a
 * range the frame of the motion does not matter. */
ClubHit *ClubHit_create(PlayerBody *player, Swing *swing, const FrameRange *range, s64 serial, f32 power, f32 radius)
{
    ClubHit *hit = new ClubHit(player, range, serial, power, radius);
    hit->swing = swing;
    return hit;
}

/* The club takes part in a special attack of the player (PlayerHipDrop_begin, PlayerSomersault_leap). */
ClubAttack *ClubAttack_create(PlayerBody *player, const ClubAttackPart &part)
{
    return new ClubAttack(player, part);
}

/* The player's clothes make their club. */
Club *Club_create(PlayerBody *player)
{
    return new Club(player);
}

/* Hits in the frames 8 to 14. */
inline ClubLieSwing::ClubLieSwing(PlayerBody *player) : SwingAction(NAME16("LieSwing"), player)
{
    camera = PlayerLieDownCamera_create(player);
    swing.turnSpeed = 0.0f;
    swing.brake = 2.0f;
    swing.hitsLeft = 1;
    swing.power = costumeRow()->damageCrouch;
    swing.hitsPerSwing = 1;
    swing.hitFrom = 8.0f;
    swing.hitTo = 14.0f;
    swing.hitPoints = theClub->spheres.spheres;
    swing.voice = 3;
    swing.sound = "Mech_MECHBO_Swing";
    swing.flags = SWING_LIES_AGAIN;
    swing.trail.effect = player_getTrailEffect();
    swing.trail.startFrame = 6.0f;
    swing.noticeReach = 3;
    swing.trail.started = false;
    swing.trail.duration = -1.0f;
    swing.trail.width = 0.1f;
}

/* Hits from frame 9 on. With the stick held the motion waits at frame 33. */
inline ClubJumpSwing::ClubJumpSwing(PlayerBody *player) : SwingAction(NAME16("JumpSwing"), player)
{
    Swing *whole = &swing;
    swing.power = costumeRow()->damageJump;
    swing.hitsLeft = 1;
    swing.hitsPerSwing = 1;
    swing.hitFrom = 9.0f;
    swing.hitTo = 99.0f;
    swing.voice = 3;
    swing.hitPoints = theClub->spheres.spheres;
    swing.sound = "Mech_MECHBO_Swing";
    swing.trail.effect = player_getTrailEffect();
    swing.trail.started = false;
    swing.trail.startFrame = 6.0f;
    swing.noticeReach = 2;
    swing.trail.duration = -1.0f;
    swing.trail.width = 0.1f;
    swing.nextFrame = 10.0f;
    setHold(swing.holdFrame, swing.holdFromFrame, 33.0f, -1.0f);
    whole->holdUpdates = 2;
}

/* What the player does when the club is in the hand: a swing if the right stick was flicked (during a jump it is enough that it is
 * pushed), a whirl if it was moved to and fro at least four times, else nothing (0). */
PlayerState *club_createSwing(const PlayerState *state)
{
    PlayerState *swing = 0;
    PlayerBody *player = state->body;
    if (PlayerBody_wantsLieSwing(player))
        swing = new ClubLieSwing(player);
    else if (PlayerBody_wantsJumpSwing(player))
        swing = new ClubJumpSwing(player);
    else if (PlayerBody_getRightLength(player) > 0.9f && rightTurns(player->sticks) >= 4 && player->air != AIR_TAKE_OFF
             && !player->lying)
        swing = ClubStandSwing_create(player, 0, 1);
    else if (PlayerBody_wantsStandSwing(player))
        swing = ClubStandSwing_create(player, 0, 0);
    return swing;
}

inline Reflected::Reflected(PlayerBody *player, f32 seconds) : PlayerState(NAME16("Reflected"), player), phase(&Reflected::begin)
{
    updatesLeft = (s32)(seconds * game_pictureRate);
    offset = 0;
}

/* The player is thrown back for a time, because a wall or an enemy stopped the blow (CostumeAction_react: 0.2 or 0.25 seconds). */
Reflected *Reflected_create(PlayerBody *player, f32 seconds)
{
    return new Reflected(player, seconds);
}
