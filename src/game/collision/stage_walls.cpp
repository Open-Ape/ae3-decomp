/*
 * The walls and floors of the stage: the searches in them, the detector that holds them, what a wall is made of, and the debug
 * menu that colors the walls. include/game/collision/stage_walls.h explains the classes.
 */
#include "game/collision/stage_walls.h"

/* A bit for each three-byte character of a list that a text contains. */
struct CharacterFlags {
    s32 count;
    s32 *characters;
};

extern "C" {
extern u8 preference_hideAll;                   /* not 0: nothing is drawn for debugging for the moment */
extern u8 preference_show_wall;                   /* a switch of the debug menu: the walls are drawn */
extern char stageWalls_timesText[];
extern bool wallDebugMenuIsOpen;

s64 GetTimerSystemTime();
int sprintf(char *to, const char *format, ...);
char *strcpy(char *to, const char *from);
void MemoryManager_free(void *memory);
void _ZdlPv(void *);

/* marks of the profiler */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);

void *configPool_findTable(const char *file, s32 stage);   /* a table by its file name */
s32 ExdbWallAttr_getTypeName();                    /* the present stage */
s32 ExdbWallAttr_getRowCount(void *table);         /* number of rows of the table */
const WallAttribute *ExdbWallAttr_getRow(void *table, s32 row);

void LetterFlags_construct(CharacterFlags *self, const char *characters);
void LetterFlags_destruct(CharacterFlags *self);
s32 LetterFlags_parse(CharacterFlags *self, const char *text);
void atexit(void (*function)());     /* atexit */

extern s8 wallHitCharacters_made, wallContactCharacters_made;
extern CharacterFlags wallHitCharacters, wallContactCharacters;
void wallHitCharacters_destruct();
void wallContactCharacters_destruct();

/* The drawing of a wall in red: all that let this user pass, or all with this attribute. */
void terrainWires_markFlag(s32 user);
void terrainWires_markAttribute(s32 attribute);
}

/* --- The searches: constructors of their results --- */

static inline void beginTime()
{
    lineHitProfile.start = GetTimerSystemTime();
}

static inline void endTime()
{
    lineHitProfile.total += GetTimerSystemTime() - lineHitProfile.start;
    lineHitProfile.samples++;
    if (lineHitProfile.samples == 100) {
        lineHitProfile.average = lineHitProfile.total / 100;
        lineHitProfile.total = 0;
        lineHitProfile.samples = 0;
    }
    lineHitProfile.searches++;
}

WallHit::WallHit(u128 start, u128 end, f32 radius, void *ignore, s32 user, u8 twoSided)
{
    if (radius <= 0.0f) {
        beginTime();
        found = CollisionDetector_castLine(collisionWorld, start, end, &point, &normal, &object, &shape, &attribute, 1 << user, ignore,
                                           twoSided);
        endTime();
    } else {
        found = CollisionDetector_castSphere(collisionWorld, start, end, radius, &point, &normal, &object, &shape, &attribute,
                                             1 << user, ignore, twoSided);
    }
}

WallHit::WallHit(u128 start, u128 end, void *ignore, s32 user, u8 twoSided)
{
    beginTime();
    found = CollisionDetector_castLine(collisionWorld, start, end, &point, &normal, &object, &shape, &attribute, 1 << user, ignore,
                                       twoSided);
    endTime();
}

WallHit::WallHit(u128 start, u128 end, void *ignore, s32 user, u8 twoSided, f32 radius)
{
    found = CollisionDetector_castSphere(collisionWorld, start, end, radius, &point, &normal, &object, &shape, &attribute, 1 << user,
                                         ignore, twoSided);
}

WallContacts::WallContacts(u128 center, void *ignore, s32 user, u8 twoSided, f32 radius)
{
    entries = 0;
    count = 0;
    CollisionDetector_findTriangles(collisionWorld, center, radius, (FoundTriangles *)this, 1 << user, ignore, twoSided);
}

WallTriangle::WallTriangle(u128 start, u128 end, void *ignore, s32 user, u8 twoSided)
{
    FoundTriangles result;
    result.entries = 0;
    result.count = 0;
    CollisionDetector_findTriangleOnLine(collisionWorld, start, end, &result, user, ignore, twoSided);
    if (result.count == 1) {
        for (s32 i = 0; i < 3; i++)
            corner[i] = result.entries->corner[i];
        normal = result.entries->normal;
        found = true;
    } else {
        found = false;
    }
    if (result.entries)
        delete[] result.entries;
}

/* --- The detector --- */

extern "C" {

/* When a stage begins. */
void collisionWorld_create(u8 large)
{
    collisionWorld = new CollisionDetector(large ? 256 : 128);
}

/* When it ends. */
void collisionWorld_delete()
{
    CollisionDetector *walls = collisionWorld;
    if (walls) {
        CollisionDetector_destruct(walls);
        _ZdlPv(walls);
    }
    collisionWorld = 0;
}

/* The pieces of the stage and the objects that carry walls call it in every frame, in preDraw. */
void collisionWorld_add(const Matrix *place, const CollisionBody *body, void *object)
{
    CollisionDetector_addMesh(collisionWorld, place, body, object, 0);
}

void collisionWorld_clear()
{
    CollisionDetector_clear(collisionWorld);
    lineHitProfile.searches = 0;
}

/* When all are entered. The profiler shows the time for it as "wall fix". */
void stageWalls_build()
{
    profiler_beginSection("wall fix", 0x80000080);
    CollisionDetector_build(collisionWorld);
    profiler_endSection("wall fix");
}

void stageWalls_draw()
{
    s32 on = 0;
    if (preference_show_wall)
        on = preference_hideAll == 0;
    if (on & 0xFF)
        CollisionDetector_draw(collisionWorld, 0);
}

/* Average time of a search with a line, and how many there were since the last clear. Nothing calls it. */
const char *stageWalls_getTimesText()
{
    sprintf(stageWalls_timesText, "%d/%d", lineHitProfile.average, lineHitProfile.searches);
    return stageWalls_timesText;
}

/* --- What a wall is made of --- */

/* The row that the triangle names; the first row if the table of this stage has not so many. */
const WallAttribute *getWallAttribute(s32 row)
{
    void *table = configPool_findTable("wallattr.exdb", ExdbWallAttr_getTypeName());
    const WallAttribute *attribute;
    if (row < ExdbWallAttr_getRowCount(table))
        attribute = ExdbWallAttr_getRow(table, row);
    else
        attribute = ExdbWallAttr_getRow(table, 0);
    return attribute;
}

}

/* The four characters mean cliff, fall down, slippery, ninja: the bits of WallFlag in this order. */
#define WALL_FLAG_CHARACTERS "\345\264\226\345\200\222\346\273\221\345\277\215"

/* matching device: a static object of the function, written out, because the function that destroys it at the end of the program
 * has a place of its own in the list of symbols. */
extern "C" {

s32 WallHit_getFlags(const WallHit *self)
{
    if (!wallHitCharacters_made) {
        LetterFlags_construct(&wallHitCharacters, WALL_FLAG_CHARACTERS);
        wallHitCharacters_made = true;
        atexit(wallHitCharacters_destruct);
    }
    return LetterFlags_parse(&wallHitCharacters, getWallAttribute(self->attribute)->flags);
}

/* WallContacts_getFlags stands in stage_walls/WallContacts_getFlags.c. */

}

/* --- The debug menu "terrain collision": two filters that color walls red while the walls are drawn --- */

/* A line of a debug menu. The class belongs to the area debug; the menu keeps clones of the lines. */
struct DebugMenuItem {
    const char *label;                      /* 0x04 */

    DebugMenuItem(const char *text) : label(text) {}
    virtual DebugMenuItem *clone() const = 0;   /* 0x00 */
    virtual void select();                  /* 0x04 */
    virtual void decrease();                /* 0x08: the button left */
    virtual void increase();                /* 0x0C: right */
    virtual void whileMarked();             /* 0x10 */
    virtual const char *getLabel();         /* 0x14 */
    virtual const char *getValue(char *text);   /* 0x18: what stands behind the label */
    virtual bool isEnabled();               /* 0x1C */
    virtual ~DebugMenuItem() {}             /* 0x20, 0x24 */
};

/* "Pass flag": the walls that let this user pass become red. */
struct PassFlagItem : DebugMenuItem {
    s32 user;                               /* 0x08: WallUser */

    PassFlagItem(const char *text) : DebugMenuItem(text), user(0) { terrainWires_markFlag(0); }
    PassFlagItem(const PassFlagItem &other) : DebugMenuItem(other.label), user(0) { terrainWires_markFlag(0); }
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *text);
};

/* "Attribute": the walls with this row of wallattr.exdb become red. */
struct WallAttributeItem : DebugMenuItem {
    s32 row;                                /* 0x08 */

    WallAttributeItem(const char *text) : DebugMenuItem(text), row(0) { terrainWires_markAttribute(0); }
    WallAttributeItem(const WallAttributeItem &other) : DebugMenuItem(other.label), row(0) { terrainWires_markAttribute(0); }
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *text);
};

/* What a menu calls when it is closed. */
struct DebugMenuHandler {
    s32 unknown_04;

    virtual DebugMenuHandler *clone() const = 0;    /* 0x00 */
    virtual void onClose() = 0;                 /* 0x04: probably */
    virtual ~DebugMenuHandler() {}              /* 0x08, 0x0C */
};

struct WallMenuHandler : DebugMenuHandler {
    virtual DebugMenuHandler *clone() const;
    virtual void onClose();
};

struct DebugMenu;
extern "C" {
void _ZN14DebugMenuItemsC1Ev(DebugMenu *self);        /* constructor */
void DebugMenuItems_destruct(DebugMenu *self);        /* destructor */
void DebugMenuItems_add(DebugMenu *self, const DebugMenuItem &item);     /* adds a clone */
void *debugMenu_get();                      /* the one place where a debug menu is shown */
void DebugMenu_push(void *self, s32 x, s32 y, s32 width, s32 height, DebugMenu *menu);
void DebugMenu_onWindowClose(void *self, const DebugMenuHandler &handler);
void DebugMenu_setTitle(void *self, const char *title);
}

struct DebugMenu {
    void *items;

    DebugMenu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenu() { DebugMenuItems_destruct(this); }
};

extern "C" {

void openWallDebugMenu()
{
    DebugMenu menu;
    DebugMenuItems_add(&menu, PassFlagItem("\351\200\232\351\201\216\343\203\225\343\203\251\343\202\260"));
    DebugMenuItems_add(&menu, WallAttributeItem("\345\261\236\346\200\247"));
    DebugMenu_push(debugMenu_get(), 10, 24, 240, 512, &menu);
    DebugMenu_onWindowClose(debugMenu_get(), WallMenuHandler());
    DebugMenu_setTitle(debugMenu_get(), "\345\234\260\345\275\242\343\202\263\343\203\252\343\202\270\343\203\247\343\203\263");
    wallDebugMenuIsOpen = true;
}

/* The switch for drawing the walls asks it. */
bool isWallDebugMenuOpen()
{
    return wallDebugMenuIsOpen;
}

/* At the end of the program. */
void wallHitCharacters_destruct()
{
    LetterFlags_destruct(&wallHitCharacters);
}

void wallContactCharacters_destruct()
{
    LetterFlags_destruct(&wallContactCharacters);
}

}

DebugMenuHandler *WallMenuHandler::clone() const
{
    return new WallMenuHandler;
}

void WallMenuHandler::onClose()
{
    wallDebugMenuIsOpen = false;
}

/* ====== Inline functions of the file ====== */

DebugMenuItem *PassFlagItem::clone() const
{
    return new PassFlagItem(*this);
}

const char *PassFlagItem::getValue(char *text)
{
    const char *names[7] = { "object", "eyesight", "weapon", "bullet", "camera", "enemy", "vehicle" };
    return strcpy(text, names[user]);
}

void PassFlagItem::decrease()
{
    if (user > 0)
        terrainWires_markFlag(--user);
}

void PassFlagItem::increase()
{
    if (user < 6)
        terrainWires_markFlag(++user);
}

DebugMenuItem *WallAttributeItem::clone() const
{
    return new WallAttributeItem(*this);
}

const char *WallAttributeItem::getValue(char *text)
{
    sprintf(text, "%d", row);
    return text;
}

void WallAttributeItem::decrease()
{
    if (row > 0)
        terrainWires_markAttribute(--row);
}

void WallAttributeItem::increase()
{
    s32 last = 0xFFFF;
    if (row < last)
        terrainWires_markAttribute(++row);
}

extern "C" {

void NameMap_construct(void *table);    /* the constructor of a table by names */

/* Two copies of the constructor of a table by names, for world_info: the first functions of the next file, probably. */
void StageMap_construct(void *table)
{
    NameMap_construct(table);
}

void AreaMap_construct(void *table)
{
    NameMap_construct(table);
}

}
