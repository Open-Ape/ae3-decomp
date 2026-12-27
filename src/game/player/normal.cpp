/*
 * The normal clothes: their gadgets, their model with the parts that swing, and the state "Costume" as long as he wears them. In
 * the same original file are the functions of Tween and AngleTween (mover.h), which everything uses that glides, and the face.
 */
#include "game/player/player.h"
#include "game/player/gadget.h"
#include "random_range.h"

extern "C" {
void _ZdlPv(void *);

/* The makers of the gadgets; each is in the file of its gadget. */
Gadget *Hands_create(PlayerBody *body);    /* the hands */
Gadget *Club_create(PlayerBody *body);    /* the club */
Gadget *Net_create(PlayerBody *body);    /* the net */
Gadget *Radar_create(PlayerBody *body);    /* the radar */
Gadget *Hoop_create(PlayerBody *body);    /* the hoop */
Gadget *Slingshot_create(PlayerBody *body);    /* the slingshot */
Gadget *RCCarRemote_create(PlayerBody *body);    /* the car */
Gadget *Flyer_create(PlayerBody *body);    /* the flyer */
Gadget *WaterNet_create(PlayerBody *body);    /* the net under water */

simd::Octaword playerFile_makePlayer(const char *part, s32 number);         /* "pl_b_nrm" */
PlayerModel *Costume_loadModel(PlayerCostume *costume, const simd::Octaword *name);    /* loads it and gives it to the body */
s32 Model_attach(void *model, const simd::Octaword *name);

void NormalCostume_addShirt(NormalCostume *self);
void NormalCostume_addBoysHair(NormalCostume *self, s32 slot);
void NormalCostume_addSkirt(NormalCostume *self);
void PlayerCostume_addGirlsHair(PlayerCostume *self, s32 slot);

/* The flags and the texts that are kept from stage to stage, by name. */
void *getGameValues();
s32 Variables_getNumber(void *flags, const simd::Octaword *name);
void *getStageValues();
simd::Octaword Variables_getText(void *texts, const simd::Octaword *name);
simd::Octaword lostGadget_getPositionKey(s32 slot);                                     /* the name for a gadget on the ground */

/* The quick select of the menus. */
extern s32 gadgetButtons_instance;
s32 GadgetButtons_getReelState(s32 menu);                /* 2: it is open */
void GadgetButtons_openReel(s32 menu, s32 button);   /* opens it */
bool GadgetButtons_turnReel(s32 menu);               /* something is chosen */
s32 GadgetButtons_findNextGadget(s32 menu);                /* what */

}

/* A name that is known when the game is compiled. */
union LongName {
    char text[32];
    simd::Octaword name;
};

/*
 * NormalCostume. (Its constructor is in normal/NormalCostume_construct.cpp.)
 */

NormalCostume::~NormalCostume()
{
}

static inline u128 upVector()
{
    Vec up = upAxis();
    return (u128)up;
}

static inline u128 downVector()
{
    Vec down;
    down = __builtin_mips5900_vsub(15, vecUnit, vecUnit, down);
    Vec up = upAxis();
    down = __builtin_mips5900_vsub(15, down, up, down);
    return (u128)down;
}

static inline void addChain(ModelChains *chains, s32 slot, const ChainLink *links, s32 count, const char *prefix, const char *root,
    u128 offset, u128 up, f32 gain, f32 stretch)
{
    ChainSetup setup;
    ChainSetup filled;
    filled.links = links;
    filled.prefix = prefix;
    filled.count = count;
    filled.root = root;
    filled.offset = offset;
    filled.up = up;
    filled.gain = gain;
    filled.stretch = stretch;
    setup = filled;
    ModelChains_add(chains, slot, setup, 0);
}

/* The shirt of the boy, and his hair. */
extern "C" void NormalCostume_addShirt(NormalCostume *self)
{
    const ChainLink links[] = {
        { "Lf1", -1, 1.0f, 0.9f, 1.0f, 0, 0.0f },
        { "Lf2", 0, 0.6f, 1.0f, 1.0f, "jnt_spin1", 1.65f },
        { "Lf3", 1, 0.4f, 0.0f, 0.0f, "jnt_legL1", 1.8f },
        { "Ls1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "Ls2", 3, 0.5f, 1.0f, 1.0f, "jnt_legL1", 1.4f },
        { "Ls3", 4, 0.3f, 0.0f, 0.0f, "jnt_legL1", 1.4f },
        { "Lb1", -1, 1.0f, 0.6f, 1.0f, 0, 0.0f },
        { "Lb2", 6, 0.6f, 0.85f, 1.0f, "jnt_spin2", 1.5f },
        { "Lb3", 7, 0.3f, 0.85f, 1.0f, "jnt_pelvis", 2.0f },
        { "Lb4", 8, 0.1f, 0.0f, 0.0f, "jnt_pelvis", 1.5f },
        { "Rb1", -1, 1.0f, 0.6f, 1.0f, 0, 0.0f },
        { "Rb2", 10, 0.6f, 0.9f, 1.0f, "jnt_spin2", 1.5f },
        { "Rb3", 11, 0.3f, 0.9f, 1.0f, "jnt_pelvis", 2.0f },
        { "Rb4", 12, 0.1f, 0.0f, 0.0f, "jnt_pelvis", 1.5f },
        { "Rs1", -1, 1.0f, 0.8f, 1.0f, 0, 0.0f },
        { "Rs2", 14, 0.7f, 0.6f, 1.0f, "jnt_spin1", 1.25f },
        { "Rs3", 15, 0.3f, 0.0f, 0.0f, "jnt_pelvis", 1.25f },
        { "Rf1", -1, 1.0f, 0.9f, 1.0f, 0, 0.0f },
        { "Rf2", 17, 0.6f, 1.0f, 1.0f, "jnt_spin1", 1.55f },
        { "Rf3", 18, 0.4f, 0.0f, 0.0f, "jnt_legR1", 2.5f },
    };
    addChain(self->body->model->chains, 0, links, 20, "jnt_huku_", "jnt_spin1", makeVec(0.0f, 0.0f, 0.0f, 0.0f),
        upVector(), 0.1745329f, 0.01f);
    NormalCostume_addBoysHair(self, 1);
}

extern "C" void NormalCostume_addBoysHair(NormalCostume *self, s32 slot)
{
    const ChainLink links[] = {
        { "L1", -1, 1.0f, 0.5f, 0.7f, 0, 0.0f },
        { "L2", 0, 0.5f, 0.0f, 0.0f, 0, 0.0f },
        { "R1", -1, 1.0f, 0.5f, 0.7f, 0, 0.0f },
        { "R2", 2, 0.5f, 0.0f, 0.0f, 0, 0.0f },
    };
    addChain(self->body->model->chains, slot, links, 4, "jnt_hair", "jnt_neck", makeVec(-4.0f, 5.0f, 6.0f, 0.0f), downVector(),
        0.20943949f, 0.02f);
}

/* The skirt of the girl, and her hair. */
extern "C" void NormalCostume_addSkirt(NormalCostume *self)
{
    const ChainLink links[] = {
        { "bl1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "bl2", 0, 0.9f, 1.0f, 1.0f, "jnt_legL1", 1.4f },
        { "bl3", 1, 0.6f, 0.0f, 0.0f, "jnt_legL1", 1.4f },
        { "br1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "br2", 3, 0.9f, 1.0f, 1.0f, "jnt_legR1", 1.4f },
        { "br3", 4, 0.6f, 0.0f, 0.0f, "jnt_legR1", 1.4f },
        { "fl1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "fl2", 6, 0.85f, 0.0f, 0.0f, "jnt_legL2", 2.4f },
        { "fr1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
        { "fr2", 8, 0.85f, 0.0f, 0.0f, "jnt_legR2", 2.45f },
    };
    addChain(self->body->model->chains, 0, links, 10, "jnt_skirt_", "jnt_root", makeVec(0.0f, -1.1f, 0.3f, 0.0f),
        upVector(), 0.43633226f, 0.1f);
    PlayerCostume_addGirlsHair(self, 1);
}

/* The hair of the girl; the ninja and the cowboy have the same. */
extern "C" void PlayerCostume_addGirlsHair(PlayerCostume *self, s32 slot)
{
    const ChainLink links[] = {
        { "l1", -1, 1.0f, 0.9f, 1.15f, 0, 0.0f },
        { "l2", 0, 0.2f, 0.95f, 1.25f, 0, 0.0f },
        { "l3", 1, 0.17f, 0.0f, 0.0f, 0, 0.0f },
        { "l4", 0, 0.9f, 0.98f, 1.15f, 0, 0.0f },
        { "l5", 3, 0.2f, 0.0f, 0.0f, 0, 0.0f },
        { "r1", -1, 1.0f, 0.9f, 1.15f, 0, 0.0f },
        { "r2", 5, 0.4f, 0.96f, 1.25f, 0, 0.0f },
        { "r3", 6, 0.2f, 0.0f, 0.0f, 0, 0.0f },
        { "r4", 5, 0.8f, 0.98f, 1.15f, 0, 0.0f },
        { "r5", 8, 0.17f, 0.0f, 0.0f, 0, 0.0f },
    };
    addChain(self->body->model->chains, slot, links, 10, "jnt_hair_", "jnt_neck", makeVec(0.0f, 4.0f, 5.0f, 0.0f),
        upVector(), 0.5235987f, 0.0f);
}

extern "C" {

/* Whether the quick select may open: the story has come so far, and the stage and the state allow it. */
s32 NormalCostume_canOpenQuickSelect(NormalCostume *self)
{
    PlayerBody *body = self->body;
    if (!(body->stateFlags & STATE_NO_QUICK_SELECT) && body->gadgetShown && (body->stageFlags & 8)) {
        static const LongName FLAG = { "quick_mecha_flag" };
        void *flags = getGameValues();
        simd::Octaword name = FLAG.name;
        s16 set = !((Variables_getNumber(flags, &name) & 0xFF) ^ 1);
        if (set)
            return true;
    }
    return false;
}

/*
 * Looks at the four buttons of the gadgets. The gadget on the button comes into his hand; the same button once more opens the
 * quick select, with which the player puts another gadget on it. True if he has another gadget in his hand now.
 */
bool NormalCostume_chooseGadget(NormalCostume *self, bool mayOpen)
{
    s32 button = -1;
    PlayerBody *body = self->body;

    if (!(body->stateFlags & STATE_KEEPS_GADGET)) {
        if (PlayerBody_hasInput(body, INPUT_CIRCLE))
            button = 0;
        else if (PlayerBody_hasInput(body, INPUT_CROSS))
            button = 1;
        else if (PlayerBody_hasInput(body, INPUT_SQUARE))
            button = 2;
        else if (PlayerBody_hasInput(body, INPUT_TRIANGLE))
            button = 3;
    }
    if (button != -1) {
        s32 menu = gadgetButtons_instance;
        s32 gadget = Costume_getAssignedGadget(self, button);
        body->buttonFrames[button] = 0;
        body->unknown_914 = 0.2f;
        if (gadget != GADGET_NONE && gadget != GADGET_HANDS) {
            if (Costume_getCurrentButton(self) != button) {
                s32 before = Costume_getAssignedGadget(self, Costume_getCurrentButton(self));
                if (Costume_isMenuOpen(self)) {
                    if (Costume_getAssignedGadget(self, button) == before)
                        Costume_closeMenu(self);
                    else
                        Costume_applyMenu(self);
                }
                Costume_setCurrentButton(self, button);
                self->lastButton = button;
                if (self->gadget != gadget) {
                    PlayerEffects_playSound(&body->effects, "COM2_SYS_GaChaMeka_Change");
                    NormalCostume_takeGadget(self, gadget);
                    return true;
                }
            } else if (mayOpen && NormalCostume_canOpenQuickSelect(self) && !GadgetButtons_getReelState(menu)) {
                self->gadgetBefore = Costume_getAssignedGadget(self, button);
                GadgetButtons_openReel(menu, button);
            } else if (Costume_isMenuOpen(self) && GadgetButtons_turnReel(menu)) {
                s32 next = GadgetButtons_findNextGadget(menu);
                Costume_assignGadget(self, button, next);
                NormalCostume_takeGadget(self, next);
                return true;
            }
        }
    }
    return false;
}

/* After swimming: he takes the gadget again that he had before. */
void NormalCostume_takeLastGadget(NormalCostume *self)
{
    s32 button = self->lastButton;
    if (button != -1) {
        u32 gadget = Costume_getAssignedGadget(self, button);
        if (gadget >= 8)
            gadget = GADGET_CLUB;       /* the weapon of a costume */
        if (self->gadgets[gadget]->lost)
            gadget = GADGET_HANDS;
        Costume_selectGadget(self, gadget);
    }
}

}

/*
 * NormalCostumeState
 */

NormalCostumeState::NormalCostumeState(PlayerBody *body) : PlayerCostumeState(body, new NormalCostume(body))
{
    acts = new Act[GADGET_COUNT];
    clothes = (NormalCostume *)costume;
    acts[GADGET_HANDS] = &NormalCostumeState::actWithHands;
    acts[GADGET_CLUB] = &NormalCostumeState::actWithClub;
    acts[GADGET_NET] = &NormalCostumeState::actWithNet;
    acts[GADGET_RADAR] = &NormalCostumeState::actWithRadar;
    acts[GADGET_HOOP] = &NormalCostumeState::actWithHoop;
    acts[GADGET_FLYER] = &NormalCostumeState::actWithFlyer;
    acts[GADGET_SLINGSHOT] = &NormalCostumeState::actWithSlingshot;
    acts[GADGET_CAR] = &NormalCostumeState::actWithCar;
    acts[GADGET_WATER] = &NormalCostumeState::actInWater;
}

NormalCostumeState::~NormalCostumeState()
{
    _ZdlPv(acts);
}

static inline s32 isName(u128 value)
{
    s32 result;
    VecWords equal = __builtin_mips5900_pceqw((VecWords)value, (VecWords)(u128)0);
    /* matching device: 1 if one of the four words is not 0. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(result) : "r"(equal));
    return result;
}

/* He has them on: gadgets that he lost before still lie there (so his hand is empty), then the gadget of the last button. */
void NormalCostumeState::begin()
{
    for (s32 slot = 0; slot < 2; ++slot) {
        void *texts = getStageValues();
        s32 gadget = droppedGadget_getGadget(slot);
        /* matching device: the gadget is stored before the arguments are prepared. */
        asm("" : "+r"(texts) : "r"(gadget));
        asm("" : "+r"(texts) : "r"(gadget));
        simd::Octaword name = lostGadget_getPositionKey(slot);
        simd::Octaword place = Variables_getText(texts, &name);
        if (isName(place.lo))
            NormalCostume_loseGadget(clothes, gadget);
    }
    PlayerBody_readInput(clothes->body);
    NormalCostume_chooseGadget(clothes, false);
    NormalCostume_takeGadget(clothes, Costume_getAssignedGadget(clothes, Costume_getCurrentButton(clothes)));
    player_setChildAlive(-1, false);
}

/* One frame: he may change the gadget, then the function of the gadget in his hand says what comes next. */
PlayerState *NormalCostumeState::act()
{
    PlayerBody *body = this->body;
    Costume_refillEnergy(costume, 1);
    if (NormalCostume_chooseGadget(clothes, true) && body->gadgetShown) {
        if (playerFile_hasPart((const char *)PlayerBody_getMotion(body)->layers->current, 9, "std")) {
            MotionClip clip = playerMotion_makeWhole(body->stepPhase == 0 ? "std_s_chang1" : "std_s_chang3");
            MotionPlayer *motion = MotionPlayer_queueMotion(MotionPlayer_clearQueue(body->model->node->motion->layers), clip, 0, 2.0f);
            ((MotionTrack *)motion->newest)->once = true;
            PlayerBody_playStanding(body, 5);
            PlayerFace_setMood(&body->face, 0);
        } else if (body->stateFlags & STATE_ENDS_WITH_GADGET) {
            return playerState_createResting(body, 6, true);
        }
    }
    if (!(body->stateFlags & STATE_NO_GADGET)) {
        Act withGadget = acts[clothes->gadget];
        PlayerState *next = (self()->*withGadget)();
        if (next)
            return next;
    }
    return 0;
}

extern "C" {

/* Takes a gadget into the hand. In the water it is always the net for the water, and in place of a lost one his hands. */
void NormalCostume_takeGadget(NormalCostume *self, u32 gadget)
{
    if (self->body->swimming)
        gadget = GADGET_WATER;
    else {
        if (gadget >= 8)
            gadget = GADGET_CLUB;       /* the weapon of a costume */
        if (self->gadgets[gadget]->lost)
            gadget = GADGET_HANDS;
    }
    if (self->gadget != gadget)
        Costume_selectGadget(self, gadget);
}

/* The club or the net is gone. False for other gadgets: they cannot get lost. */
bool NormalCostume_loseGadget(NormalCostume *self, s32 gadget)
{
    bool lost = false;
    if (gadget == GADGET_CLUB || gadget == GADGET_NET) {
        Gadget *item = self->gadgets[gadget];
        item->lost = true;
        ModelHolder_setShown(item, 0);
        Costume_selectGadget(self, GADGET_HANDS);
        lost = true;
    }
    return lost;
}

/* A monkey or a hit knocks the gadget out of his hand; it falls to the ground. False if that is not possible. */
s32 MainPlayerInterface_loseGadget(MainPlayerInterface *self)
{
    s32 costume = player_getCostume();
    s32 lost = false;
    if (costume == COSTUME_NORMAL) {
        s32 inHand = self->player->body->costume->gadget;
        s32 gadget;
        if (inHand != GADGET_CLUB)
            gadget = inHand == GADGET_NET ? GADGET_NET : GADGET_HANDS;
        else
            gadget = GADGET_CLUB;
        lost = false;
        if (gadget) {
            s32 slot = droppedGadget_getSlot(gadget);
            if (slot != -1) {
                NormalCostume *clothes = (NormalCostume *)self->player->body->costume;
                Gadget *item = clothes->gadgets[clothes->gadget];
                AxisMatrix *place = ModelNode_getMatrix(item->node);
                if (PlayerBody_dropGadget(self->player->body, gadget, place->position, 0)) {
                    s32 kind = GADGET_CLUB;
                    if (slot)
                        kind = GADGET_NET;
                    s32 done = NormalCostume_loseGadget(clothes, kind);
                    if (done)
                        PlayerEffects_playSound(&self->player->body->effects, "COM2_PC_Damage_Ice");
                    lost = done;
                } else {
                    goto failed;
                }
            } else {
failed:
                lost = false;
            }
        }
    }
    return lost;
}

/* The gadgets on the buttons have changed, or he has got one back. */
void MainPlayerInterface_takeChosenGadget(MainPlayerInterface *self)
{
    if (player_getCostume() != COSTUME_NORMAL)
        return;
    NormalCostume_takeChosenGadget((NormalCostume *)self->player->body->costume);
}

void NormalCostume_takeChosenGadget(NormalCostume *self)
{
    u32 gadget = Costume_getAssignedGadget(self, Costume_getCurrentButton(self));
    if (gadget != self->gadget && !self->body->swimming)
        NormalCostume_takeGadget(self, gadget);
}

PlayerState *NormalCostumeState_create(PlayerBody *body)
{
    return new NormalCostumeState(body);
}

}

/*
 * Curves of a Tween
 */

extern "C" {

/* Slow at both ends: speeds up for the first 0.3 of the time, then slows down. */
f32 easeInOutEarly(f32 part)
{
    if (part < 0.3f) {
        f32 x = part * 3.333333f;
        return x * x * 0.3f;
    } else {
        f32 x = (part - 0.3f) * 1.4285714f;
        return (x + x - x * x) * 0.7f + 0.3f;
    }
}

/* The same with the change in the middle. */
f32 easeInOut(f32 part)
{
    f32 half = 0.5f;
    if (part < half) {
        f32 x = part + part;
        return x * x * half;
    }
    f32 x = part - half;
    x += x;
    f32 way;
    /* matching device: 2x - x*x in the accumulator of the floating-point unit. */
    asm("adda.s %1,%1\n\tmsub.s %0,%1,%1" : "=f"(way) : "f"(x));
    return way * half + half;
}

/*
 * Tween: a number that glides
 */

/* How much of the time is over at `time`, 0.0 to 1.0. A tween without a duration is at its end. */
f32 Tween_getPart(Tween *self, f32 time)
{
    if (self->duration != 0.0f)
        return ((time / self->duration) >? 0.0f) <? 1.0f;
    return 1.0f;
}

f32 Tween_getValueAt(Tween *self, f32 time)
{
    TweenCurve curve = self->curve;
    if (!curve)
        return self->value;
    f32 part = Tween_getPart(self, time);
    return self->start + (self->end - self->start) * curve(part);
}

static inline f32 least(f32 a, f32 b)
{
    f32 r;
    /* matching device: the shorter form with <? takes the other operand first. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* 0, where a tween begins. (Below 0 if the duration is, which never happens.) */
static inline f32 beginning(f32 duration)
{
    f32 r;
    /* matching device: another register than the one with the 0. */
    asm("min.s %0,%1,%2" : "=&f"(r) : "f"(0.0f), "f"(duration));
    return r;
}

static inline f32 most(f32 a, f32 b)
{
    f32 r;
    /* matching device: as in least. */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

f32 Tween_update(Tween *self)
{
    self->time = least(self->time + game_pictureTime, self->duration);
    f32 before = self->value;
    self->value = Tween_getValueAt(self, self->time);
    return self->value - before;
}

/*
 * VectorTween and PointTween: the same for vectors. Only x and z glide with a VectorTween; the height of a point has a Tween of
 * its own.
 */

/* From where it is now to `end`. */
void VectorTween_start(VectorTween *self, u128 end, TweenCurve curve, f32 duration)
{
    self->curve = curve;
    self->start = self->value;
    self->end = end;
    self->time = beginning(duration);
    /* matching device: the time is stored before the duration. */
    asm volatile("" : : : "memory");
    self->duration = duration;
}

u128 VectorTween_getValueAt(VectorTween *self, f32 time)
{
    TweenCurve curve = self->curve;
    if (!curve)
        return self->value;
    f32 part = Tween_getPart((Tween *)self, time);
    Vec start = *(Vec *)&self->start;
    Vec way = subtract(*(Vec *)&self->end, start);
    f32 x = getX(start) + getX(way) * curve(part);
    f32 z = getZ(self->start) + getZ(way) * curve(part);
    return makeVecHighFirst(x, 0, z, 0);
}

Vec VectorTween_update(VectorTween *self)
{
    u128 before = self->value;
    self->time = least(self->time + game_pictureTime, self->duration);
    u128 now = VectorTween_getValueAt(self, self->time);
    self->value = now;
    return subtract((Vec)now, (Vec)before);
}

static inline Vec dividedByRoot(Vec v, Vec square)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, square, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* Adds to the vector at once. It keeps its direction, but it does not get longer than `limit`: speeds. */
void VectorTween_push(VectorTween *self, u128 change, f32 limit)
{
    f32 zero = 0.0f;
    Vec sum = add(*(Vec *)&self->value, (Vec)withY(change, zero));
    Vec square = __builtin_mips5900_vmul(15, sum, sum, sum);
    /* matching device: the square of the length is calculated twice, once for the test and once to make the length 1. These
       registers and barriers keep the compiler from joining the two. */
    register Vec direction asm("vf3") = __builtin_mips5900_vmove(15, sum, sum);
    asm("" : "+j"(direction));
    u128 result = (u128)sum;
    asm("" : "+j"(sum) : "j"(square));
    register Vec squareAgain asm("vf2") = __builtin_mips5900_vmul(15, sum, sum, sum);
    squareAgain = __builtin_mips5900_vaddbc(11, squareAgain, squareAgain, 2, squareAgain);
    asm("" : "+j"(squareAgain));
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    f32 length = __builtin_sqrtf(getX(square));
    asm("" : "+j"(squareAgain) : "f"(length));
    squareAgain = __builtin_mips5900_vaddbc(15, squareAgain, squareAgain, 4, squareAgain);
    s32 tooLong = limit < length ? 1 : 0;
    if (tooLong & 0xFF) {
        asm("" : "+j"(squareAgain));
        Vec unit = dividedByRoot(direction, squareAgain);
        register Vec factor asm("vf1") = __builtin_mips5900_vpromotef(limit);
        asm("" : "+j"(factor));
        Vec shortened = __builtin_mips5900_vmulbc(15, unit, factor, 1, factor);
        result = (u128)shortened;
    }
    u128 flat = withY(result, zero);
    self->duration = zero;
    self->time = zero;
    self->value = flat;
    self->end = flat;
    self->start = flat;
}

/* Multiplies x and z at once, for example to brake. */
void VectorTween_scale(VectorTween *self, u128 factors)
{
    Vec product;
    f32 zero = 0.0f;
    self->time = zero;
    self->duration = zero;
    product = __builtin_mips5900_vmul(15, (Vec)self->value, (Vec)withY(factors, zero), product);
    u128 flat = withY((u128)product, zero);
    self->value = flat;
    self->end = flat;
    self->start = flat;
}

void PointTween_start(PointTween *self, u128 end, TweenCurve curve, f32 duration)
{
    VectorTween_start(&self->flat, end, curve, duration);
    f32 zero = 0.0f;
    f32 time;
    s32 height;
    /* matching device: the time and the height are taken in this order. */
    asm("min.s %0,%2,%3\n\tsll %1,%4,0" : "=&f"(time), "=&r"(height)
        : "f"(zero), "f"(duration), "r"(__builtin_mips5900_prot3w((VecWords)end)), "f"(self->height.value));
    self->height.time = zero;
    asm("" : "+r"(curve));
    self->height.curve = curve;
    self->height.duration = duration;
    self->height.start = self->height.value;
    *(s32 *)&self->height.end = height;
    /* matching device: the time is stored last. */
    asm("" : "+f"(time) : : "memory");
    self->height.time = time;
}

/*
 * Angles, in radians
 */

/* The angle between -pi and pi. */
static inline f32 whole(f32 x)
{
    /* matching device: the number of turns is cut off inside of the floating-point unit. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(x));
    return x;
}
static inline f32 withoutTurns(f32 angle)
{
    return angle - whole(angle / 6.2831855f) * 6.2831855f;
}
static inline f32 withoutTurnsInOrder(f32 angle)
{
    f32 turns = whole(angle / 6.2831855f);
    /* matching device: the two constants are loaded in the order in which they are used. */
    asm volatile("" : : : "memory");
    return angle - turns * 6.2831855f;
}
static inline __attribute__((always_inline)) f32 wrapAngle(f32 angle)
{
    if (angle < 0.0f)
        return withoutTurns(angle - 3.1415927f) + 3.1415927f;
    return withoutTurns(angle + 3.1415927f) - 3.1415927f;
}

/* The shorter way from one angle to another, -pi to pi. */
f32 angleDifference(f32 from, f32 to)
{
    f32 a = wrapAngle(from);
    f32 b = wrapAngle(to);
    f32 way = b - a;
    if (way >= 0.0f) {
        if (way > 3.1415927f)
            way -= 6.2831855f;
    } else if (way < -3.1415927f) {
        way += 6.2831855f;
    }
    return way;
}

/* How long a turn to `to` takes with a speed in radians per second. */
f32 AngleTween_getDuration(AngleTween *self, f32 to, f32 speed)
{
    f32 duration = 1.0f;
    if (speed != 0.0f)
        duration = __builtin_fabsf(angleDifference(self->value, to)) / speed;
    return duration;
}

/* Begins to turn. Without a curve it turns evenly. */
void AngleTween_start(AngleTween *self, TweenCurve curve, f32 to, f32 speed)
{
    TweenCurve used = easeLinear;
    if (curve)
        used = curve;
    f32 duration = AngleTween_getDuration(self, to, speed);
    f32 now = self->value;
    f32 time = beginning(duration);
    self->curve = used;
    self->end = to;
    self->time = time;
    self->duration = duration;
    self->start = now;
}

f32 AngleTween_getValueAt(AngleTween *self, f32 time)
{
    TweenCurve curve = self->curve;
    if (!curve)
        return self->value;
    f32 part = Tween_getPart((Tween *)self, time);
    f32 way;
    if (self->way == ANGLE_SHORTER)
        way = angleDifference(self->start, self->end);
    else
        way = self->end - self->start;
    f32 angle = self->start + way * curve(part);
    if (angle < 0.0f)
        return withoutTurnsInOrder(angle - 3.1415927f) + 3.1415927f;
    return withoutTurnsInOrder(angle + 3.1415927f) - 3.1415927f;
}

f32 AngleTween_update(AngleTween *self)
{
    self->time = least(self->time + game_pictureTime, self->duration);
    f32 before = self->value;
    self->value = AngleTween_getValueAt(self, self->time);
    return self->value - before;
}

/* Turns at once by `speed` (radians per second) for one frame, but not out of the limits. Returns the angle. */
f32 AngleTween_turn(AngleTween *self, f32 speed, f32 lowest, f32 highest)
{
    f32 angle = least(most(wrapAngle(self->value + speed / game_pictureRate), lowest), highest);
    self->value = angle;
    self->end = angle;
    self->start = angle;
    self->duration = 0.0f;
    self->time = 0.0f;
    return angle;
}

}

/* Matrices of the turns around the three axes, and all of them together. The movies place their camera with it. */
struct TurnMatrix {
    struct Row {
        u128 v;
        Row() {}
        Row(u128 value) { v = value; }
    };
    Row rows[4];

    TurnMatrix();
};

struct Turns {
    AngleTween y, x, z;
};

extern "C" {
TurnMatrix *Matrix_multiply(TurnMatrix *product, const TurnMatrix *a, const TurnMatrix *b);
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
TurnMatrix AngleTween_getMatrix(Turns *self);
}

static inline TurnMatrix aroundY(f32 angle)
{
    TurnMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), z = simd_Vector_make(s, 0.0f, c, 0.0f),
         position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.rows[0].v = x;
    m.rows[1].v = y;
    m.rows[2].v = z;
    m.rows[3].v = position;
    return TurnMatrix(m);
}

static inline TurnMatrix aroundZ(f32 angle)
{
    TurnMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f), z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f),
         position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.rows[0].v = x;
    m.rows[1].v = y;
    m.rows[2].v = z;
    m.rows[3].v = position;
    return TurnMatrix(m);
}

static inline TurnMatrix aroundX(f32 angle)
{
    TurnMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f), z = simd_Vector_make(0.0f, -s, c, 0.0f),
         position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.rows[0].v = x;
    m.rows[1].v = y;
    m.rows[2].v = z;
    m.rows[3].v = position;
    return TurnMatrix(m);
}

static inline TurnMatrix operator*(const TurnMatrix &a, const TurnMatrix &b)
{
    TurnMatrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

TurnMatrix AngleTween_getMatrix(Turns *self)
{
    return aroundY(self->y.value) * aroundX(self->x.value) * aroundZ(self->z.value);
}

/*
 * The face
 */

extern "C" {
extern const char *D_00697180[];    /* the names of the pictures: 0 is the one in the model, the others take its place */
u8 Model_replaceTextureIn(void *model, const simd::Octaword *from, const simd::Octaword *to, const LongName *part, s32);
}

/* From now on he makes this face; PlayerFace_update shows it. 1 is the one that blinks. */
extern "C" void PlayerFace_setMood(PlayerFace *self, s32 mood)
{
    self->wantedMood = mood;
    if (mood == 1) {
        self->blinkFrames = mood;
        self->blinkStep = 0;
    }
}

/* The number between 0 and 11, as a vector register holds it. */
static inline VecWords knownMood(s32 mood)
{
    VecWords most, least;
    s32 low;
    /* matching device: limits without a jump. */
    asm("pmaxw %0,%1,%2" : "=r"(most) : "r"(mood), "r"(0));
    asm("sll %0,%1,0" : "=r"(low) : "r"(most));
    asm("pminw %0,%1,%2" : "=r"(least) : "r"(low), "r"(11));
    return least;
}
static inline s32 lowWord(VecWords v)
{
    s32 low;
    asm("sll %0,%1,0" : "=r"(low) : "r"(v));
    return low;
}

/* Changes the pictures of the eyes and the mouth when another face is wanted. */
extern "C" void PlayerFace_update(PlayerFace *self)
{
    /* for each mood: eyes, mouth */
    const u8 pictures[12][2] = {
        { 0, 0 }, { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 3 }, { 2, 2 }, { 1, 1 }, { 4, 4 }, { 5, 5 }, { 6, 6 }, { 7, 7 }, { 8, 8 }
    };
    if (self->wantedMood >= 0 && self->mood != self->wantedMood) {
        self->mood = self->wantedMood;
        VecWords mood = knownMood(self->wantedMood);
        s32 character = player_getCharacter();
        s32 costume = player_getCostume();
        simd::Octaword base = playerFile_make("pl", character, costume, D_00697180[0]);
        simd::Octaword eyes = playerFile_make("pl", character, costume, D_00697180[pictures[lowWord(mood)][0]]);
        simd::Octaword mouth = playerFile_make("pl", character, costume, D_00697180[pictures[lowWord(mood)][1]]);
        LongName mouthPart = { "sortOff__pl_*_mouth" };
        LongName facePart = { "sortOff__pl_*_face1" };
        s32 letter = *(const s8 *)playerFile_getCharacter(character);
        mouthPart.text[12] = letter;
        facePart.text[12] = letter;
        Model_replaceTextureIn(self->model, &base, &eyes, &facePart, 0);
        Model_replaceTextureIn(self->model, &base, &mouth, &mouthPart, 0);
    }
}

/*
 * Called in each frame: as long as he makes a normal face, his eyes stay open for 200 to 300
 * frames, then they shut and open again in five steps (moods 2 to 6). */
extern "C" void PlayerFace_blink(PlayerFace *self)
{
    /* frames of each step: at least, and by chance so many more */
    u8 frames[6][2] = { { 200, 100 }, { 2, 2 }, { 1, 1 }, { 2, 3 }, { 1, 1 }, { 2, 4 } };
    if ((u32)self->mood < 7 && self->wantedMood < 7) {
        if (--self->blinkFrames <= 0) {
            self->blinkStep = (self->blinkStep + 1) % 6;
            s32 least = frames[self->blinkStep][0];
            f32 part = randomUpTo(1.0f);
            self->blinkFrames = least + (s32)(part * (frames[self->blinkStep][1] + 1));
        }
        self->wantedMood = self->blinkStep + 1;
    }
}
