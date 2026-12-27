/*
 * Which items an enemy or a box leaves behind, and a test for it that was left in the game. The header explains the table.
 */
#include "game/game/drop_item.h"
#include "game/entity.h"
#include "game/game/chip_items.h"
#include "game/game/player_status.h"
#include "game/game/vector_math.h"
#include "game/screen/pad_input.h"

typedef simd::Octaword Name;

struct DebugMenu;
struct DropTables;                  /* the open file "dropitemprof.exdb" */

/* What a debug menu calls when it is closed. */
struct DropTestClosed {
    const void **methods;
    s32 unknown_04;
};

/* An item of a debug menu. Its table: clone, choose, two more, update in every frame, getValue (the text beside it), two more, destructors. */
struct DropTestItem {
    const void **methods;
    const char *text;
};

extern "C" {
extern u8 gameRandom[];             /* the random numbers */
extern s32 pads_states;              /* the buttons that are held at the first controller */

/* ChipKind, or -1 for nothing */
extern s32 dropFirstKinds[DROP_SETS];
extern s32 dropSecondKinds[DROP_SETS];
extern s32 dropEnergyKinds[DROP_ENERGY_CHOICES];
extern s32 dropBiscuitKinds[DROP_BISCUIT_CHOICES];

extern DropTally dropTally;
extern bool dropTestMenuOpen;
extern char dropTestText[64];

s32 snprintf(char *, u32, const char *, ...);
Name Octaword_fromText(const char *);
s32 Random_int(void *random, s32 low, s32 high);     /* low to high - 1 */
void _ZdlPv(void *);
void *_Znwj(u32);
Entity *getPlayer();
s32 stage_isSnakeGame();                /* 1: this is an area of Mesal Gear Solid */
s32 gameMode_isTimeAttack();                /* 1: time attack */
s32 player_hasAnyCostume();                /* 1: the player has a costume */

void *ExdbDropItemProfile_getTypeName();              /* the kind of file */
DropTables *configPool_findTable(const char *file, void *kind);
DropTable *ExdbDropItemProfile_findRow(DropTables *, const Name *name);
DropTable *ExdbDropItemProfile_getRow(DropTables *, s32 number);

/* debug menus */
void _ZN14DebugMenuItemsC1Ev(DebugMenu *) throw();                                /* constructor */
void DebugMenuItems_destruct(DebugMenu *) throw();                                /* destructor */
void DebugMenuItems_add(DebugMenu *, const struct MenuItem &) throw();       /* adds a copy of an item */
void *debugMenu_get() throw();                                          /* the window for them */
void DebugMenu_push(void *window, s32 x, s32 y, s32 width, s32 height, DebugMenu *) throw(); /* shows a menu in it */
void DebugMenu_onWindowClose(void *window, const struct MenuClosed &) throw();    /* what to call when it is closed */
void DebugMenu_setTitle(void *window, const char *title) throw();

extern const void *DebugMenuAction_vtable[];    /* the table of the base class of DropTestClosed */
extern const void *DebugMenuItem_vtable[];    /* the table of the base class of the items */
extern const void *D_006BA018[];    /* the table of a class between the two */
extern const void *DropTestClosed_vtable[];
extern const void *DropTestRoll_vtable[];
extern const void *DropTestReset_vtable[];

/* this file */
s32 findRange(const s32 *widths, s32 count, s32 value);
s32 pickByWeight(const s32 *weights, s32 count);
void dropItems_unusedEmpty();
void dropTest_unusedEmptyFirst();
void dropTest_unusedEmptySecond();
void dropTest_openMenu();
void dropTest_closeMenu();
u8 dropTest_isMenuOpen();
void dropTest_initStatics(s32 init, s32 priority);
void dropTest_runInitStatics();
void DropTestClosed_delete(DropTestClosed *self);
void DropTestClosed_destruct(DropTestClosed *self);
DropTestClosed *DropTestClosed_clone(const DropTestClosed *);
void DropTestClosed_run(DropTestClosed *);
void DropTally_construct(DropTally *self);
void DropTestRoll_delete(DropTestItem *self);
void DropTestRoll_destruct(DropTestItem *self);
DropTestItem *DropTestRoll_clone(const DropTestItem *self);
char *DropTestRoll_getValue(DropTestItem *);
void DropTestRoll_choose(DropTestItem *);
void DropTestRoll_update(DropTestItem *);
void DropTestReset_delete(DropTestItem *self);
void DropTestReset_destruct(DropTestItem *self);
DropTestItem *DropTestReset_clone(const DropTestItem *self);
void DropTestReset_choose(DropTestItem *);
void DropTestReset_update(DropTestItem *);
}

/* ---------------------------------------------------------------------------------------------------------------- by chance */

/* The ranges begin at 0 and follow each other. Hands back the number of the one with the value, -1 for a value behind the last. */
s32 findRange(const s32 *widths, s32 count, s32 value)
{
    s32 end = 0;
    for (s32 i = 0; i < count; i++) {
        end += widths[i];
        if (end > value)
            return i;
    }
    return -1;
}

/* A number from 0 on, each as often as its weight says. */
s32 pickByWeight(const s32 *weights, s32 count)
{
    s32 total = 0;
    for (s32 i = 0; i < count; i++)
        total += weights[i];
    s32 value = Random_int(gameRandom, 0, total);
    total = 0;
    for (s32 i = 0; i < count; i++) {
        total += weights[i];
        if (value < total)
            return i;
    }
    return -1;
}

/* Does nothing and is never called; probably left over from the development. */
/* Nobody calls it. */
void dropItems_unusedEmpty()
{
}

/* ----------------------------------------------------------------------------------------------------------------- the drop */

/* From one point to another, 1 long. */
static inline Vec directionTo(Vec to, Vec from)
{
    Vec d = __builtin_mips5900_vsub(15, to, from, to);
    Vec n;
    n = __builtin_mips5900_vmul(15, d, d, n);
    n = __builtin_mips5900_vaddbc(11, n, n, 2, n);
    n = __builtin_mips5900_vaddbc(15, n, n, 4, n);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, n, 1));
    d = __builtin_mips5900_vmulf(15, d, inverse, d);
    return d;
}

static inline s128 makeDirection(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: as makeVector, with the first half first. */
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s32 countOf(s32 amount, s32 most)
{
    s32 count;
    if (amount == DROP_ALL)
        count = most;
    else
        count = Random_int(gameRandom, 0, most) + 1;
    return count;
}

/* matching device: the counters by row and column, behind a pointer that is not the start of the tally. */
struct TallyRows {
    s32 unknown_00[4];
    s32 energy[DROP_ENERGY_RANGES][DROP_ENERGY_CHOICES];
    s32 biscuits[DROP_BISCUIT_RANGES][DROP_BISCUIT_CHOICES];

    void addEnergy(s32 row, s32 choice) { energy[row][choice]++; }
    void addBiscuit(s32 row, s32 choice) { biscuits[row][choice]++; }
};
struct TallyParts {
    s32 sets[1];
    TallyRows rows;
};

void dropItems(const simd::Vector *position, s32 amount, s32 table, DropTally *tally)
{
    if (stage_isSnakeGame())
        return;
    PlayerStatus *status = &playerStatus;
    if ((u32)amount < 2) {
        /* matching device: one variable holds the open file and later the set. */
        s32 set = (s32)configPool_findTable("dropitemprof.exdb", ExdbDropItemProfile_getTypeName());
        char text[32];
        snprintf(text, 32, gameMode_isTimeAttack() ? "timeattack_0" : "table_%d", table);
        Name name = Octaword_fromText(text);
        DropTable *drop = ExdbDropItemProfile_findRow((DropTables *)set, &name);
        if (!drop)
            drop = ExdbDropItemProfile_getRow((DropTables *)set, 0);

        /* They fly away from the player. */
        s128 direction = makeDirection(0.0f, 0.0f, 1.0f, 1.0f);
        Entity *player = getPlayer();
        if (player) {
            Vec away = directionTo(*(Vec *)position, player->position);
            direction = (s128)away;
        }

        set = pickByWeight(drop->setWeight, DROP_SETS);
        if (tally) {
            tally->sets[set]++;
        } else {
            s32 *first = drop->firstCount;
            s32 *second = drop->secondCount;
            if (first[set])
                chipItems_drop(DROP_AROUND, *(u128 *)position, direction, dropFirstKinds[set], countOf(amount, first[set]), 0, 0.0f);
            if (second[set])
                chipItems_drop(DROP_AROUND, *(u128 *)position, direction, dropSecondKinds[set], countOf(amount, second[set]), 0, 0.0f);
        }

        if (player_hasAnyCostume()) {
            s32 range = findRange(drop->energyWidth, DROP_ENERGY_RANGES,
                                  (s32)status->costumeEnergy * 5 / (s32)status->costumeEnergyMax);
            if (range >= 0) {
                s32 choice = pickByWeight(drop->energyWeight[range], DROP_ENERGY_CHOICES);
                if (tally) {
                    ((TallyParts *)tally)->rows.addEnergy(range, choice);
                } else if (dropEnergyKinds[choice] >= 0) {
                    s32 more = dropEnergyKinds[choice] == CHIP_ENERGY ? pickByWeight(drop->energyCountWeight, 10) : 0;
                    chipItems_drop(DROP_AROUND, *(u128 *)position, direction, dropEnergyKinds[choice], more + 1, 0, 0.0f);
                }
            }
        }

        s32 range = findRange(drop->biscuitWidth, DROP_BISCUIT_RANGES, (s32)status->energy - 1);
        if (range >= 0) {
            s32 choice = pickByWeight(drop->biscuitWeight[range], DROP_BISCUIT_CHOICES);
            if (tally)
                ((TallyParts *)tally)->rows.addBiscuit(range, choice);
            else if (dropBiscuitKinds[choice] >= 0) {
                s32 *counts = drop->biscuitCount;
                chipItems_drop(DROP_AROUND, *(u128 *)position, direction, dropBiscuitKinds[choice], counts[choice], 0, 0.0f);
            }
        }
    }
}

/* ------------------------------------------------------------------------------------------------------------ the test menu */

struct DebugMenu {
    void *items;

    DebugMenu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenu() { DebugMenuItems_destruct(this); }
};

/* The same as DropTestItem and DropTestClosed, with constructors. */
struct MenuItem {
    const void **methods;
    const char *text;

    MenuItem(const void **table, const char *label) : methods(table), text(label) {}
};

struct MenuLabel : MenuItem {
    MenuLabel(const char *label) : MenuItem(DebugMenuItem_vtable, label) {}
    ~MenuLabel() { methods = DebugMenuItem_vtable; }
};

struct RollItem : MenuLabel {
    RollItem() : MenuLabel("アイテム放出") { methods = DropTestRoll_vtable; }      /* "drop items" */
};

struct ResetItem : MenuLabel {
    ResetItem() : MenuLabel("リセット") { methods = DropTestReset_vtable; }         /* "reset" */
};

struct MenuClosed {
    const void **methods;
    s32 unknown_04;

    MenuClosed() : methods(DropTestClosed_vtable) {}
    ~MenuClosed() { methods = DebugMenuAction_vtable; }
};

/* A menu that rolls without dropping anything, to see whether the table is right. Nobody calls it in the finished game, and nothing shows
 * the result. */
void dropTest_openMenu()
{
    DebugMenu menu;
    DebugMenuItems_add(&menu, RollItem());
    DebugMenuItems_add(&menu, ResetItem());
    DebugMenu_push(debugMenu_get(), 24, 48, 220, 200, &menu);
    DebugMenu_onWindowClose(debugMenu_get(), MenuClosed());
    DebugMenu_setTitle(debugMenu_get(), "アイテム放出検証");     /* "check of the dropped items" */
    dropTestMenuOpen = true;
}

/* Two empty functions of the test menu, perhaps for drawing the result. */
void dropTest_unusedEmptyFirst()
{
}

/* Does nothing and is never called; probably a part of the test menu that was taken out. */
void dropTest_unusedEmptySecond()
{
}

void dropTest_closeMenu()
{
    dropTestMenuOpen = false;
}

u8 dropTest_isMenuOpen()
{
    return *(u8 *)&dropTestMenuOpen;
}

/* What the compiler makes for the object dropTally. */
void dropTest_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0)
        DropTally_construct(&dropTally);
}

void DropTestClosed_delete(DropTestClosed *self)
{
    self->methods = DebugMenuAction_vtable;
    _ZdlPv(self);
}

void DropTestClosed_destruct(DropTestClosed *self)
{
    self->methods = DebugMenuAction_vtable;
}

DropTestClosed *DropTestClosed_clone(const DropTestClosed *)
{
    DropTestClosed *copy = (DropTestClosed *)_Znwj(sizeof(DropTestClosed));
    copy->methods = DropTestClosed_vtable;
    return copy;
}

void DropTestClosed_run(DropTestClosed *)
{
    dropTestMenuOpen = false;
}

void dropTest_runInitStatics()
{
    dropTest_initStatics(1, 0xFFFF);
}

/* ------------------------------------------------------------------------------------------------ inside the classes in the original */

void DropTally_construct(DropTally *self)
{
    for (s32 i = 0; i < DROP_SETS; i++)
        self->sets[i] = 0;
    s32 row = 0;
    /* matching device: the number of the first counter of the row, in t2 and before the loop. */
    register s32 first asm("t2") = 0;
    asm volatile("" : : "r"(first));
    u32 rows;
    do {
        s32 choice = 0;
        s32 offset = first * sizeof(s32);
        rows = (u32)&((TallyParts *)self)->rows;
        /* matching device: with a do loop here the compiler would count down. */
    next:
        choice++;
        /* matching device: the counting stays in front of the address. */
        asm volatile("");
        ((TallyRows *)(offset + rows))->energy[0][0] = 0;
        offset += sizeof(s32);
        if (choice < DROP_ENERGY_CHOICES)
            goto next;
        row++;
        first += DROP_ENERGY_CHOICES;
    } while (row < DROP_ENERGY_RANGES);
    for (s32 i = 0; i < DROP_BISCUIT_RANGES; i++)
        for (s32 k = 0; k < DROP_BISCUIT_CHOICES; k++)
            ((TallyRows *)rows)->biscuits[i][k] = 0;
}

void DropTestRoll_delete(DropTestItem *self)
{
    self->methods = DebugMenuItem_vtable;
    _ZdlPv(self);
}

void DropTestRoll_destruct(DropTestItem *self)
{
    self->methods = DebugMenuItem_vtable;
}

DropTestItem *DropTestRoll_clone(const DropTestItem *self)
{
    DropTestItem *copy = (DropTestItem *)_Znwj(sizeof(DropTestItem));
    copy->methods = D_006BA018;
    copy->text = self->text;
    copy->methods = DropTestRoll_vtable;
    return copy;
}

char *DropTestRoll_getValue(DropTestItem *)
{
    snprintf(dropTestText, sizeof(dropTestText), "放出");      /* "drop" */
    return dropTestText;
}

void DropTestRoll_choose(DropTestItem *)
{
}

/* The circle button rolls once in each frame while it is held, the cross ten times. */
void DropTestRoll_update(DropTestItem *)
{
    if (pads_states & PAD_CIRCLE) {
        s128 nowhere = makeDirection(0.0f, 0.0f, 0.0f, 1.0f);
        dropItems((simd::Vector *)&nowhere, DROP_SOME, 0, &dropTally);
    } else if (pads_states & PAD_CROSS) {
        for (s32 i = 0; i < 10; i++) {
            s128 nowhere = makeVector(0.0f, 0.0f, 0.0f, 1.0f);
            dropItems((simd::Vector *)&nowhere, DROP_SOME, 0, &dropTally);
        }
    }
}

void DropTestReset_delete(DropTestItem *self)
{
    self->methods = DebugMenuItem_vtable;
    _ZdlPv(self);
}

void DropTestReset_destruct(DropTestItem *self)
{
    self->methods = DebugMenuItem_vtable;
}

DropTestItem *DropTestReset_clone(const DropTestItem *self)
{
    DropTestItem *copy = (DropTestItem *)_Znwj(sizeof(DropTestItem));
    copy->methods = D_006BA018;
    copy->text = self->text;
    copy->methods = DropTestReset_vtable;
    return copy;
}

void DropTestReset_choose(DropTestItem *)
{
    DropTally_construct(&dropTally);
}

void DropTestReset_update(DropTestItem *)
{
}
