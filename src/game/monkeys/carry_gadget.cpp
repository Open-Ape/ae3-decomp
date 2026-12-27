/*
 * The gadgets that the player can lose, the net and the club: whether one lies on the ground, and which monkey has it (carry_gadget.h).
 * The game remembers the number of that monkey under the names "drop_net_monkey" and "drop_clb_monkey", also after the player has left the
 * stage. And the list of the monkeys of the present stage.
 *
 * One function stands in carry_gadget/ because it matches only with -fno-gcse. The two functions that build the objects D_00696CA0 (net)
 * and D_00696CD0 (club) at the start of the program are made by the compiler. They stay in sources of their own in src/m2c until
 * these objects are defined here.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/entity/parts.h"
#include "game/monkeys/carry_gadget.h"
#include "game/player/gadget_kind.h"
#include "game/player/settings.h"

using namespace simd;

/* A list of numbers by name, as the scripts of the stages use them. */
struct NumberTable;

/* One line of the file that says which monkeys are in which stage (0x68: the number of its list). */
struct StageRecord {
    u8 pad00[0x68];
    s32 list;
};

extern "C" {
NumberTable *getStageValues();                               /* the numbers of this game */
NumberTable *getGameValues();                               /* the settings of the mini game Mesal Gear */
s32 Variables_getNumber(NumberTable *table, const Octaword &name);        /* reads a number */
void Variables_setNumber(NumberTable *table, const Octaword *name, s32 number);  /* writes it */

const Octaword *stage_getAreaName();                            /* the name of the present stage */
StageRecord *findArea(const Octaword *stage);
s32 secondsToFrames(f32 seconds);                             /* how many frames that is */
extern s32 D_00696D00;                                      /* frames until the monkeys may take a gadget */
extern bool D_00696D04;                                     /* Mesal Gear is played at its higher difficulty (memory_getSightDistance) */
void MonkeyGadget_destruct(monkey::Gadget *self);                   /* the destructor of a gadget */
void MonkeyGadget_construct(monkey::Gadget *self, s32 kind);         /* its constructor */
}

namespace monkey {

inline Gadget::Gadget(s32 kind) { MonkeyGadget_construct(this, kind); }

/* The list of the present stage. */
static inline StageMonkeys &getStageMonkeys()
{
    static StageMonkeys monkeys;
    return monkeys;
}

static inline bool isSameHalf(u128 a, u128 b)
{
    Words equal = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halfwords packed = __builtin_mips5900_ppach((Halfwords)(s128)0, (Halfwords)equal);
    s128 wide = (s128)packed;
    u64 low = wide;
    u64 different = ~low;
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(different));
    return result;
}

static inline bool isSameName(const Octaword &a, const Octaword &b) { return isSameHalf(a.lo, b.lo) && isSameHalf(a.hi, b.hi); }
static inline bool isOtherName(const Octaword &a, const Octaword &b) { return !isSameName(a, b); }

static inline void startWait(DroppedGadget &gadget)
{
    gadget.waits = true;
    gadget.known = false;
}

/* "main_player": what the player can do with the gadgets. */
static const KeyText MAIN_PLAYER = {"main_player"};

extern "C" {

void stageMonkeys_load()
{
    StageMonkeys &monkeys = getStageMonkeys();
    StageRecord *record = findArea(stage_getAreaName());
    monkeys.set(new MonkeyList(record->list));

    NumberTable *settings = getGameValues();
    D_00696D04 = Variables_getNumber(settings, NAME("mgs_diff")) != 0;
    D_00696D04 = D_00696D04 && isOtherName(*stage_getAreaName(), Octaword_fromText("mgs5_c"));

    startWait(D_00696CA0);
    startWait(D_00696CD0);
    D_00696D00 = secondsToFrames(2.0f);
}

void stageMonkeys_free()
{
    getStageMonkeys().clear();
}

void droppedGadgets_forget()
{
    D_00696CA0.known = false;
    D_00696CD0.known = false;
}

void droppedGadgets_countDown()
{
    s32 left = D_00696D00 - 1;
    if (D_00696D00 != 0) {
        D_00696D00 = left;
        if (left == 0) {
            D_00696CA0.waits = false;
            D_00696CD0.waits = false;
        }
    }
}

bool monkey_isFree(s32 index)
{
    if (stage_isSnakeGame())
        return 1;
    return getStageMonkeys().isFree(index);
}

s32 droppedGadget_exists()
{
    s32 exists = 0;
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies != 0 || (droppedGadget_lookUp(&D_00696CD0), D_00696CD0.lies != 0))
        exists = 1;
    return exists;
}

/* matching device: the two vectors of both objects have names of their own here, so that they are not loaded relative to the object. */
extern Vector D_00696CC0, D_00696CF0, D_00696CB0, D_00696CE0;

/* The point at which monkeys look; the origin if none lies there. */
Vector droppedGadget_getCurrentPlace()
{
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies) {
        droppedGadget_lookUp(&D_00696CA0);
        return D_00696CC0;
    }
    droppedGadget_lookUp(&D_00696CD0);
    if (D_00696CD0.lies) {
        droppedGadget_lookUp(&D_00696CD0);
        return D_00696CF0;
    }
    return vf0;
}

Vector droppedGadget_getLandingPlace()
{
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies) {
        droppedGadget_lookUp(&D_00696CA0);
        return D_00696CB0;
    }
    droppedGadget_lookUp(&D_00696CD0);
    if (D_00696CD0.lies) {
        droppedGadget_lookUp(&D_00696CD0);
        return D_00696CE0;
    }
    return vf0;
}

s32 droppedGadget_getKind()
{
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies != 0)
        return DROPPED_NET;
    droppedGadget_lookUp(&D_00696CD0);
#ifdef VERSION_SCPS_15096
    return DROPPED_CLUB;
#else
    return D_00696CD0.lies != 0 ? DROPPED_CLUB : DROPPED_NOTHING;
#endif
}

Gadget *droppedGadget_pickUp(s32 monkey)
{
    static const NameText NET_MONKEY = {"drop_net_monkey"}, CLUB_MONKEY = {"drop_clb_monkey"};
    MainPlayerPart *player = (MainPlayerPart *)getPlayer()->query(MAIN_PLAYER);
    Octaword name;
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies) {
        player->removeDropped(GADGET_NET);
        NumberTable *table = getStageValues();
        name = NET_MONKEY;
        Variables_setNumber(table, &name, monkey);
        D_00696CA0.known = false;
        return new Gadget(DROPPED_NET);
    }
    droppedGadget_lookUp(&D_00696CD0);
    if (D_00696CD0.lies) {
        player->removeDropped(GADGET_CLUB);
        NumberTable *table = getStageValues();
        name = CLUB_MONKEY;
        Variables_setNumber(table, &name, monkey);
        D_00696CD0.known = false;
        return new Gadget(DROPPED_CLUB);
    }
    return 0;
}

void MonkeyGadget_throwAway(Gadget *self, u128 from, u128 to)
{
    static const NameText NET_MONKEY = {"drop_net_monkey"}, CLUB_MONKEY = {"drop_clb_monkey"};
    MainPlayerPart *player = (MainPlayerPart *)getPlayer()->query(MAIN_PLAYER);
    Octaword name;
    s32 gadget;
    if (self->kind == DROPPED_NET) {
        gadget = GADGET_NET;
        NumberTable *table = getStageValues();
        name = NET_MONKEY;
        Variables_setNumber(table, &name, -1);
        D_00696CA0.known = false;
    } else {
        gadget = GADGET_CLUB;
        NumberTable *table = getStageValues();
        name = CLUB_MONKEY;
        Variables_setNumber(table, &name, -1);
        D_00696CD0.known = false;
    }
    player->placeDropped(gadget, from, to, true);
    MonkeyGadget_destruct(self);
    _ZdlPv(self);
}

Gadget *MonkeyGadget_create(s32 monkey)
{
    static const NameText NET_MONKEY = {"drop_net_monkey"}, CLUB_MONKEY = {"drop_clb_monkey"};
    Octaword names[2];
    NumberTable *table = getStageValues();
    names[0] = NET_MONKEY;
    if (Variables_getNumber(table, names[0]) == monkey)
        return new Gadget(DROPPED_NET);
    names[1] = CLUB_MONKEY;
    if (Variables_getNumber(table, names[1]) == monkey)
        return new Gadget(DROPPED_CLUB);
    return 0;
}

/* Asks the player once in a frame where it lies. A gadget that has fallen beside the mesh of the monkeys does not count. */
void droppedGadget_lookUp(DroppedGadget *self)
{
    if (!self->known) {
        self->lies = 0;
        self->known = true;
        if (!self->waits) {
            MainPlayerPart *player = (MainPlayerPart *)getPlayer()->query(MAIN_PLAYER);
            if (player) {
                if ((u8)player->getDropped(self->gadget, (u128 *)&self->seenAt, (u128 *)&self->position))
                    self->lies = (s32)NavGraph_findTriangle(navGraphs[0], self->position);
            }
        }
    }
}

}

}
