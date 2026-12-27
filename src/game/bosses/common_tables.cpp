/*
 * What all bosses share, part 1: events that stop the game for a demo, and the tables from which the bosses take damage,
 * the next attack, limits of energy and distances. The header has the structs and the list of the parts.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"

extern "C" {
extern const u128 D_006B9850;               /* "player" */
extern f32 game_pictureTime;                      /* seconds per frame */
extern void *D_006A3318;                    /* the display of the energy */
extern void *gadgetButtons_instance;                    /* the display of the gadget buttons */
extern const void *boss_DemoEvent_vtable[], *boss_FlagEvent_vtable[];
extern boss_FlagEvent boss_flagEvent;
extern u8 boss_flagEventRuns;
extern bool boss_cutinShown;                /* boss_Cutin_create */
extern s32 playerStatus;                      /* the first word of the settings: which of the two heroes plays */
extern s64 D_006A2F28;                      /* counts the blows */
extern u8 gameRandom[];                     /* the random numbers */

simd::Octaword Octaword_fromText(const char *text) throw();
s32 Random_int(void *random, s32 low, s32 high); /* a number from low to high - 1 */

void stageCommand_beginModelEvent(ModelEvent *event);      /* the request beginModelEvent */
void EntityKinds_constructFromEight(s32 *mask, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h); /* a mask of kinds of objects */
void entities_setRunningKinds(s32 mask);
void entities_clearRunsAlways(void);
void StatusEnergy_fadeTo(void *display, f32 value, f32 rate); /* shows (1) or hides (0) the energy display */
void GadgetButtons_fadeTo(void *display, f32 value, f32 rate); /* the same for the gadget buttons, at most 0.4 with a costume */
s32 GadgetButtons_getReelState(void *display); /* the menu for gadgets that is open, or 0 (probably) */
void GadgetButtons_closeReel(void *display, s32 mode); /* closes it (probably) */
void screenFade_showBars(s32 instant);            /* bars at the top and the bottom of the picture come, as in a film */
void screenFade_hideBars(void);                   /* they go again */

/* exdb files: opening one, and rows by number or name */
void *configPool_findTable(const char *file, void *type); /* opens a file; type makes the table */
void *Exdbboss_attack_damage_getTypeName(void); /* the type of the damage table */
void *Exdbboss_float_tbl_getTypeName(void); /* the type of tables of numbers */
void *Exdbboss_int_tbl_getTypeName(void); /* the type of the mode table */
boss_DamageRow *Exdbboss_attack_damage_findRow(boss_DamageTable *table, const simd::Octaword *name);
boss_ModeRow *Exdbboss_int_tbl_getRow(boss_ModeTable *table, s32 row);
boss_ModeRow *Exdbboss_int_tbl_findRow(boss_ModeTable *table, const simd::Octaword *name);
boss_FloatRow *Exdbboss_float_tbl_getRow(boss_FloatTable *table, s32 row);
boss_FloatRow *Exdbboss_float_tbl_findRow(boss_FloatTable *table, const simd::Octaword *name);

/* points of a model */
void *Model_getMarks(void *model) throw(); /* the points of the model */
s32 LocatorSet_getMatrixByName(void *points, const simd::Octaword *name, void *out) throw(); /* the matrix of one; false if there is none */
}

/* The part of the player that puts it somewhere and holds it. */
struct PlayerControl {
    virtual s32 getState();                             /* 0x00 */
    virtual void unknown_04();
    virtual void place(s32 hold, const WorldMatrix *place); /* 0x08: hold 1 stops the player there, 0 lets it go */
};

struct Player {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual PlayerControl *query(u128 part);            /* 0x08 */
};

extern "C" Player *getPlayer(void);

boss_DemoEvent::boss_DemoEvent() : ModelEvent(boss_DemoEvent_vtable)
{
    Matrix_construct(&place);
    runs = false;
    hasPlace = false;
    IdentityMatrix identity = identityMatrix();
    (VuWords &)place.row[0] = identity.x;
    (VuWords &)place.row[1] = identity.y;
    (VuWords &)place.row[2] = identity.z;
    (VuWords &)place.row[3] = identity.w;
    keepsPlayer = false;
    runs = false;
}

extern "C" {

/* The demo is over: the next call of isRunning wakes the game up. */
void boss_DemoEvent_end(boss_DemoEvent *self)
{
    self->runs = false;
}

/* Called right after the constructor. */
void boss_DemoEvent_reset(boss_DemoEvent *self)
{
    self->runs = false;
}

/* Where the player stands during the demo and after it. */
void boss_DemoEvent_setPlace(boss_DemoEvent *self, WorldMatrix place)
{
    self->hasPlace = true;
    self->place = place;
}

void boss_DemoEvent_keepPlayer(boss_DemoEvent *self)
{
    self->keepsPlayer = true;
}

/* Stops everything but cameras, the player, the stage, the bosses and items, holds the player, hides the displays
 * and puts bars at the top and the bottom of the picture. */
void boss_DemoEvent_begin(boss_DemoEvent *self)
{
    s32 mask;
    self->runs = true;
    s32 *kinds = &mask;
    EntityKinds_constructFromEight(kinds, ENTITY_PLAYER, ENTITY_SYSTEM, ENTITY_GIMMICK, ENTITY_BOSS, ENTITY_ITEM, 0, 0, 0);
    entities_setRunningKinds(mask);
    if (self->hasPlace)
        getPlayer()->query(D_006B9850)->place(1, &self->place);
    else
        getPlayer()->query(D_006B9850)->place(1, 0);
    StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.08f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.08f);
    screenFade_showBars(0);
    if (GadgetButtons_getReelState(gadgetButtons_instance))
        GadgetButtons_closeReel(gadgetButtons_instance, 0);
}

static inline s32 isOver(const u8 *runs) { return *runs == 0; }

/* Asked in every frame. When the demo is over it lets everything run again, shows the displays and releases the player. */
s32 boss_DemoEvent_isRunning(boss_DemoEvent *self)
{
    s32 result = 1;
    if (isOver((const u8 *)&self->runs)) {
        entities_setRunningKinds(-1);
        entities_clearRunsAlways();
        StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.08f);
        GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.08f);
        screenFade_hideBars();
        if (!self->keepsPlayer)
            getPlayer()->query(D_006B9850)->place(0, 0);
        result = 0;
    }
    return result;
}

void boss_FlagEvent_construct_base(boss_FlagEvent *self)
{
    self->vtable = boss_FlagEvent_vtable;
    boss_flagEventRuns = 0;
}

void boss_FlagEvent_construct(boss_FlagEvent *self)
{
    self->vtable = boss_FlagEvent_vtable;
    boss_flagEventRuns = 0;
}

/* Stops the game without holding the player, until boss_endFlagEvent: when a boss is beaten. */
void boss_beginFlagEvent(void)
{
    stageCommand_beginModelEvent((ModelEvent *)&boss_flagEvent);
}

void boss_endFlagEvent(void)
{
    boss_flagEventRuns = 0;
}

void boss_FlagEvent_begin(void)
{
    boss_flagEventRuns = 1;
}

u8 boss_FlagEvent_isRunning(void)
{
    return boss_flagEventRuns;
}

/* Opens the four tables. The manager of a fight calls it before it creates the boss. */
void boss_loadTables(void)
{
    boss_damageTable = (boss_DamageTable *)configPool_findTable("boss_attack_damage.exdb", Exdbboss_attack_damage_getTypeName());
    boss_modeTable = (boss_ModeTable *)configPool_findTable("boss_mode_select.exdb", Exdbboss_int_tbl_getTypeName());
    boss_hpTable = (boss_FloatTable *)configPool_findTable("boss_hpTbl.exdb", Exdbboss_float_tbl_getTypeName());
    boss_distanceTable = (boss_FloatTable *)configPool_findTable("boss_distance.exdb", Exdbboss_float_tbl_getTypeName());
    boss_cutinShown = false;
}

/* The files themselves stay loaded: they belong to the cache of the game. */
void boss_forgetTables(void)
{
    boss_damageTable = 0;
    boss_modeTable = 0;
    boss_hpTable = 0;
    boss_distanceTable = 0;
}

union PointMatrixRow {
    VuWords v;
    VuDoublewords d;
};

struct PointMatrix {
    PointMatrixRow row[4];

    PointMatrix() { Matrix_construct(this); }

    void makeIdentity()
    {
        VuDoublewords zero = (VuDoublewords)(__int128_t)0;
        VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
        VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
        VuWords x = __builtin_mips5900_prot3w((VuWords)y);
        /* matching device: keep the third row in t4 while both copies are stored. */
        register VuWords z asm("t4") = __builtin_mips5900_prot3w(x);
        /* matching device: finish the rotation before storing the local rows. */
        asm("" : "+r"(z));
        row[3].v = (VuWords)w;
        row[0].d = (VuDoublewords)x;
        row[2].d = (VuDoublewords)z;
        row[1].d = y;
    }
};

/* The matrix of a named point of a model in the world. Without such a point it changes nothing. */
WorldMatrix boss_getPointMatrix(void *model, const char *point)
{
    PointMatrix found;
    WorldMatrix result;
    void *points = Model_getMarks(model);
    simd::Octaword name = Octaword_fromText(point);
    if (LocatorSet_getMatrixByName(points, &name, &found)) {
        (VuDoublewords &)result.row[0] = found.row[0].d;
        (VuDoublewords &)result.row[1] = found.row[1].d;
        (VuDoublewords &)result.row[2] = found.row[2].d;
        (VuWords &)result.row[3] = found.row[3].v;
        return result;
    }

    PointMatrix none;
    none.makeIdentity();
    (VuDoublewords &)result.row[1] = none.row[1].d;
    /* matching device: order the two axis stores. */
    *(volatile VuDoublewords *)&result.row[2] = none.row[2].d;
    *(volatile VuDoublewords *)&result.row[0] = none.row[0].d;
    (VuWords &)result.row[3] = none.row[3].v;
    return result;
}

s32 boss_getHero(void)
{
    return playerStatus;
}

/* The models of the flying vehicles, one for each hero. */
const char *boss_heroVehicles[] = { "vhc_fts_pl_g", "vhc_fts_pl_b" };

/* The model of the flying vehicle that belongs to the hero. */
const char *boss_getHeroVehicle(void)
{
    return boss_heroVehicles[playerStatus];
}

/* The number of the column drawn by the weights of the row; -1 if all are 0. */
s32 boss_ModeRow_pick(boss_ModeRow *self)
{
    /* matching device: the size as a variable, which makes an array of variable length. */
    s32 n = 10;
    s32 weights[n];
    for (s32 i = 0; i < 10; i++)
        weights[i] = boss_readInt(self->weight, i);
    return boss_pickWeighted(weights, 10);
}


/* Draws the next attack from a row of boss_mode_select. What the numbers mean is up to each boss. */
s32 boss_pickMode(s32 row)
{
    return boss_ModeRow_pick(Exdbboss_int_tbl_getRow(boss_modeTable, row));
}

s32 boss_pickModeByName(const char *row)
{
    simd::Octaword name = Octaword_fromText(row);
    return boss_ModeRow_pick(Exdbboss_int_tbl_findRow(boss_modeTable, &name));
}

/* The row that stands offset rows below the named one: one row for each distance, for example. */
s32 boss_pickModeByNameOffset(const char *row, s32 offset)
{
    simd::Octaword name = Octaword_fromText(row);
    return boss_ModeRow_pick(Exdbboss_int_tbl_findRow(boss_modeTable, &name) + offset);
}

/* A hit with the power of the row, without a kind, as a new blow. Nobody calls it. */
Hit boss_makeHitFromRow(const boss_DamageRow *row)
{
    Hit hit;
    s64 serial = D_006A2F28++;
    (u128 &)hit.direction = 0;
    (u128 &)hit.position = 0;
    hit.power = row->power;
    hit.kind = 0;
    hit.serial = serial;
    return hit;
}

/* The hit of an attack with the kind and the power that boss_attack_damage gives for its name. */
Hit boss_makeHit(const char *attack, u128 direction, u128 position, s64 serial)
{
    simd::Octaword name = Octaword_fromText(attack);
    boss_DamageRow *row = Exdbboss_attack_damage_findRow(boss_damageTable, &name);
    Hit hit;
    f32 power = row->power;
    u128 kind = row->kind;
    (u128 &)hit.direction = direction;
    (u128 &)hit.position = position;
    hit.serial = serial;
    hit.power = power;
    hit.kind = kind;
    return hit;

}

f32 boss_readFloat(const f32 *values, s32 index)
{
    return values[index];
}

s32 boss_readInt(const s32 *values, s32 index)
{
    return values[index];
}

simd::Octaword boss_readName(const simd::Octaword *names, s32 index)
{
    return names[index];
}

void boss_readFloats(f32 *out, const f32 *values, s32 count)
{
    for (s32 i = 0; i < count; i++)
        out[i] = boss_readFloat(values, i);
}

void boss_readInts(s32 *out, const s32 *values, s32 count)
{
    for (s32 i = 0; i < count; i++)
        out[i] = boss_readInt(values, i);
}

/* Draws a number from 1 to the sum of the weights and returns the index of the weight that covers it. A weight of 0 is
 * never drawn; -1 if all are 0. */
s32 boss_pickWeighted(const s32 *weights, s32 count)
{
    s32 sum = 0;
    for (s32 j = 0; j < count; j++)
        sum += weights[j];
    s32 left = Random_int(gameRandom, 0, sum) + 1;
    for (s32 i = 0; i < count; i++) {
        left -= weights[i];
        if (left <= 0)
            return i;
    }
    return -1;
}

/* The limits fall from the first to the last. The result is the index of the last one that is above the value; 0 also if
 * the value is above all of them. */
s32 boss_findLevel(s32 value, const s32 *limits, s32 count)
{
    if (limits[0] < value)
        return 0;
    s32 i;
    for (i = 1; i < count; i++) {
        if (value >= limits[i])
            break;
    }
    return i - 1;
}

s32 boss_findLevelFloat(const f32 *limits, s32 count, f32 value)
{
    if (limits[0] < value)
        return 0;
    s32 i;
    for (i = 1; i < count; i++) {
        if (limits[i] <= value)
            break;
    }
    return i - 1;
}

/* The level of a value among the ten limits of a row, each multiplied with the scale of the row. */
s32 boss_FloatTable_findLevel(boss_FloatTable *table, s32 row, f32 value)
{
    f32 limits[10];
    boss_FloatRow *found = Exdbboss_float_tbl_getRow(table, row);
    for (s32 i = 0; i < 10; i++)
        limits[i] = boss_readFloat(found->value, i) * found->scale;
    return boss_findLevelFloat(limits, 10, value);
}

/* The same in a row of whole numbers. */
s32 boss_ModeTable_findLevel(s32 value, boss_ModeTable *table, s32 row)
{
    s32 limits[10];
    boss_ModeRow *found = Exdbboss_int_tbl_getRow(table, row);
    for (s32 i = 0; i < 10; i++)
        limits[i] = boss_readInt(found->weight, i);
    return boss_findLevel(value, limits, 10);
}

/* Finds the level of the value in the row limits and returns the number of the row results in the same column. */
f32 boss_FloatTable_lookUp(boss_FloatTable *table, s32 limits, s32 results, f32 value)
{
    s32 level = boss_FloatTable_findLevel(table, limits, value);
    return boss_readFloat(Exdbboss_float_tbl_getRow(table, results)->value, level);
}

s32 boss_ModeTable_lookUp(s32 value, boss_ModeTable *table, s32 limits, s32 results)
{
    s32 level = boss_ModeTable_findLevel(value, table, limits);
    return boss_readInt(Exdbboss_int_tbl_getRow(table, results)->weight, level);
}

/* matching device: packVector with the pairs in the other order. */
static inline VuWords packHighFirst(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Some rows hold a position in their first three columns. */
VuWords boss_FloatRow_getVector(const boss_FloatRow *self)
{
    return packHighFirst(self->value[0], self->value[1], self->value[2], 0.0f);
}

u128 boss_FloatTable_getVector(boss_FloatTable *table, s32 row)
{
    return (u128)boss_FloatRow_getVector(Exdbboss_float_tbl_getRow(table, row));
}

u128 boss_FloatTable_getVectorByName(boss_FloatTable *table, const char *row)
{
    simd::Octaword name = Octaword_fromText(row);
    return (u128)boss_FloatRow_getVector(Exdbboss_float_tbl_findRow(table, &name));
}

/* Fills in two unknown fields of a throw from the other four (boss_ThrowUnknown). THROW_START_AND_SPEED reads the height at
 * the beginning, which it should find, instead of the one at the end, and is wrong for a positive gravity; nobody uses it. */
void boss_Throw_solve(boss_Throw *self, s32 unknown)
{
    f32 g = self->gravity;
    f32 peak = self->peak;
    f32 start = self->start;
    f32 time = self->time;
    f32 end = self->end;

    switch (unknown) {
    case THROW_START_AND_SPEED: {
        f32 accel = -g;
        f32 rise = time - __builtin_sqrtf((peak - start) / (accel * 0.5f));
        f32 speed = accel * rise;
        self->speed = speed;
        self->start = speed * rise * -0.5f + peak;
        break;
    }
    case THROW_PEAK_AND_SPEED: {
        f32 accel = -g;
        f32 change = accel * time;
        f32 rise = (end - change * time * 0.5f - start) / change;
        f32 speed = accel * rise;
        self->speed = speed;
        self->peak = start - speed * rise * 0.5f;
        break;
    }
    case THROW_TIME_AND_SPEED: {
        f32 rise = __builtin_sqrtf((peak - start + (peak - start)) / g);
        f32 fall = __builtin_sqrtf((peak - end + (peak - end)) / g);
        self->time = rise + fall;
        /* matching device: finish the sum before the product takes over the register of rise. */
        asm("" : "+f"(rise));
        self->speed = g * rise;
        break;
    }
    }
}

}
