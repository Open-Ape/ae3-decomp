/*
 * Four things for the scripts and the objects of the stages:
 *
 *   the shadow below a trap, and the flags with a name (trap_functions.h), with the script functions for them,
 *   the travel station with Akie (travel_station.h),
 *   the launchers of screens (screen_launcher.h).
 *
 * Two large functions of TravelDemoManagerEntity and stationTalk_choose stand in files beside this one.
 */
#include "game/scripts/trap_functions.h"
#include "game/entity/parts.h"
#include "game/models/puppet.h"
#include "game/scripts/names.h"
#include "game/scripts/picture_file.h"
#include "game/scripts/screen_launcher.h"
#include "game/scripts/script_function.h"
#include "game/scripts/travel_station.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "screen_layout.h"

struct Matrix {
    simd::Vector rows[4];

    Matrix();
};

/* A map from names to numbers or texts. */
struct NameTable;

/* The numbers of a costume: 2 when the player has it. */
extern "C" {
extern f32 game_pictureTime;                  /* seconds of this field */
extern s32 game_tvSystem;                  /* 1: 50 fields in a second */
extern s32 D_00649938, D_00649948;      /* the ninja costume and the one of get_costume_possess: 2 if the player has it */
extern s32 D_006499AC;
extern void *D_006981A8;
extern void *stagePlaceholders;
extern const TravelItemRow travelDemo_items[35];
extern const TravelGadgetModel travelDemo_gadgetModels[6];
extern const char *const stationComment_texts[14][2];     /* name and text */

u32 strlen(const char *text);
char *strncpy(char *to, const char *from, u32 size);
char *strcpy(char *to, const char *from);
s32 strcmp(const char *a, const char *b);
s32 strncmp(const char *a, const char *b, u32 size);
s32 atoi(const char *text);

simd::Octaword Octaword_fromText(const char *text);
Entity *entities_find(const simd::Octaword &name);
void Entity_kill(Entity *entity);
Entity *getPlayer();
void EntityHandle_assign(EntityHandle *handle, Entity *entity);
s32 EntityHandle_isValid(const EntityHandle *handle);
Entity *EntityHandle_get(const EntityHandle *handle);
void entities_setRunningKinds(s32 mask);
void entities_clearRunsAlways();
void EntityKinds_constructFromFour(s32 *mask, s32 a, s32 b, s32 c, s32 d);
void MessagePipe_send(void *pipe, const simd::Octaword &message);

/* --- tables of the game (*.exdb) and tables of names --- */
void *Exdbtrap_slut_getTypeName();
void *configPool_findTable(const char *file, void *folder);
const TrapShadowRow *Exdbtrap_slut_findRow(void *table, simd::Octaword name);
NameTable *getGameValues();             /* of the whole game */
NameTable *getStageValues();             /* of the stage */
NameTable *getAreaValues();             /* of the area */
s32 Variables_getNumber(NameTable *table, const simd::Octaword &name);
void Variables_setNumber(NameTable *table, const simd::Octaword &name, s32 value);
simd::Octaword Variables_getText(NameTable *table, const simd::Octaword &name);
s32 gameProgress_isSurvival();                    /* survival mode */

/* --- texts on the screen --- */
/* (group, name of the text, style): makes a label and gives its number */
LabelHandle text_create(const char *group, const char *text, const simd::Octaword &style);
s32 SHandle_isAlive(LabelHandle label) throw();            /* whether there is such a label */
void *SHandle_h2p(LabelHandle label) throw();         /* the label with this number */
void CTask_kill(void *label) throw();                /* deletes it */
void TextLabel_setListener(void *label, const simd::Octaword &style);
void TextLabel_setCanSkip(void *label, s32 on);
void TextLabel_resetColorAfterText(void *label);
s32 TextLabel_hasEnded(void *label);                         /* the player has read it */
void SoundConfig_fadeForPhone(void *queue);

/* --- pictures of a screen --- */
void LayoutSet_draw(PictureList *pictures);
void LayoutSet_clear(PictureList *pictures);
void LayoutSet_update(PictureList *pictures);

/* --- models and characters --- */
void Model_setMatrix(Model *model, const Matrix *place);
void *getMotionTable();                                  /* all motions of the faces */
s32 MotionTable_find(void *motions, const simd::Octaword &name);

/* the same as Puppet_... in game/models/puppet.h */
Matrix *Puppet_getMatrix(Puppet *puppet);
s32 Puppet_findNode(Puppet *puppet, const simd::Octaword *node, s32 unused);
Matrix *Puppet_getNodeMatrices(Puppet *puppet);
void Puppet_applyMotions(Puppet *puppet);
s32 Puppet_setMotion(Puppet *puppet, const simd::Octaword *motion, u8 force, u32 layer, f32 time);
f32 Puppet_getMotionLength(Puppet *puppet, s32 motion, s32 layer);
void Puppet_preDraw(Puppet *puppet);
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
Matrix *Matrix_invert(Matrix *out, const Matrix *matrix);       /* the inverse matrix */

/* --- screens --- */
/* A question: group and name of its text, what gets the number of the answer. */
LauncherScreen *QueryScreen_create(const char *group, const char *text, void (*answer)(s32), s32 first);
LauncherScreen *ShopScreen_create(s32 shop);
LauncherScreen *MonkeyBook_create();
LauncherScreen *GalleryLauncher_create(s32 gallery);
LauncherScreen *memoryCard_createInStage();
LauncherScreen *warpGate_createScreen();
void pads_stopVibration(void *event);
void guide_hide();
void *PlaceholderTable_find(void *places, const simd::Octaword &name);  /* a place of the stage by its name */
Matrix Placeholder_getMatrix(void *place);
s32 sound_play(const simd::Octaword &sound);

/* What the questions call with the number of the answer. */
void stationQuery_openFortune(s32 answer);
void stationQuery_openCinema(s32 answer);
void tutorialQuery_leave(s32 answer);

/* --- shadows --- */
void shadow_addUnderLine(u128 a, u128 b, Entity *owner, s32 arg3, f32 power, f32 radius, f32 blend);
void shadow_addBelow(u128 center, Entity *owner, f32 radius, f32 power);
}

/* The faces of the characters. */
struct NpcFaceAnimManager {
    enum NpcType { NPC_AKIE = 0 };
    static void set(NpcType npc, Puppet *puppet, s32 motion, f32 time, s32 channel);
};


typedef float Floats __attribute__((vector_size(16)));

/* The low pair is packed first here, unlike in m2c_ee_vec4_bits. */
static inline u128 vectorOf(f32 x, f32 y, f32 z, f32 w)
{
    m2c_ee_v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline bool isSame(const simd::Octaword &a, const simd::Octaword &b)
{
    return sameNameAsm2(a.lo, b.lo) && sameNameAsm2(a.hi, b.hi);
}

/* ---- The shadow of a trap ---- */

inline bool TrapShadowRow::isShape(const simd::Octaword &name) const 
{
    return sameNameAsm2(shape.lo, name.lo) && sameNameAsm2(shape.hi, name.hi);
}

static inline Floats operator*(const Matrix &m, u128 p)
{
    Floats v = (Floats)p;
    Floats r = v;
    r = __builtin_mips5900_vmulbc(15, m.rows[0], v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.rows[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.rows[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.rows[3], v, 8, r);
}

static inline u128 add(Floats a, u128 b)
{
    Floats r = (Floats)b;
    return (u128)__builtin_mips5900_vadd(15, a, (Floats)b, r);
}

/* The vector with another w. */
static inline u128 withW(u128 v, f32 w)
{
    m2c_ee_v4si t;
    /* matching device: packs a float without a conversion. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    typedef long long Halves __attribute__((vector_size(16)));
    return (u128)__builtin_mips5900_pcpyld((Halves)t, (Halves)v);
}

void TrapShadow::draw(const Matrix &place, Entity *owner)
{
    const TrapShadowRow *row = search->row;
    if (!row)
        return;
    if (row->isShape(Octaword_fromText("長方形"))) {
        Floats a = place * vectorOf(row->x[1], row->y[1], row->z[1], 1.0f);
        Floats b = place * vectorOf(row->x[0], row->y[0], row->z[0], 1.0f);
        u128 lift = vectorOf(0.0f, row->lift, 0.0f, 0.0f);
        shadow_addUnderLine(withW(add(a, lift), 1.0f), withW(add(b, lift), 1.0f), owner, 0, row->power, row->radius, row->blend);
    } else if (row->isShape(Octaword_fromText("円"))) {
        Floats a = place * vectorOf(row->x[1], row->y[1], row->z[1], 1.0f);
        u128 lift = vectorOf(0.0f, row->lift, 0.0f, 0.0f);
        shadow_addBelow(withW(add(a, lift), 1.0f), owner, row->radius, row->power);
    }
}

inline TrapShadow::Search::Search(TrapShadow *shadow) : shadow(shadow)
{
    table = configPool_findTable("trap_slut.exdb", Exdbtrap_slut_getTypeName());
    row = Exdbtrap_slut_findRow(table, this->shadow->name);
}

TrapShadow::TrapShadow(const simd::Octaword &name) : name(name) { search = new Search(this); }

TrapShadow::~TrapShadow() throw() { delete search; }

/* The groups of texts that Akie and the questions use; the first one is also the name of the style of her labels. */
#define TALK_GROUP "c_demo"
#define AREA_GROUP "area"

/* ---- Flags ---- */

/* Knows which table of names its flags are in. */
struct FlagTable {
    s32 isGame;

    FlagTable(s32 isGame) : isGame(isGame) {}
    NameTable *getTable();
    u8 get(const char *name)
    {
        NameTable *table = getTable();
        simd::Octaword key = Octaword_fromText(name);
        return Variables_getNumber(table, key);
    }
    void set(const char *name, const u8 &value)
    {
        NameTable *table = getTable();
        simd::Octaword key = Octaword_fromText(name);
        s32 number = value;
        Variables_setNumber(table, key, number & 1);
    }
};

struct Flags {
    FlagTable *stage, *game;

    Flags() { game = new FlagTable(1); stage = new FlagTable(0); }
    ~Flags()
    {
        if (stage)
            delete stage;
        if (game)
            delete game;
    }
};

extern "C" Flags *flags_tables;

extern "C" {

void flags_create()
{
    if (flags_tables) {
        delete flags_tables;
        flags_tables = 0;
    }
    flags_tables = new Flags;
}

u8 flags_getInStage(const char *name) { return flags_tables->stage->get(name); }

void flags_setInStage(const char *name, s32 value)
{
    u8 on = value;
    flags_tables->stage->get(name);
    /* matching device: the flag is stored before the table is looked up. */
    u8 stored[4];
    stored[0] = on;
    flags_tables->stage->set(name, stored[0]);
}

u8 flags_getInGame(const char *name) { return flags_tables->game->get(name); }
void flags_setInGame(const char *name, s32 value)
{
    u8 stored[4];
    stored[0] = value;
    flags_tables->game->set(name, stored[0]);
}

}

inline NameTable *FlagTable::getTable()
{
    /* matching device: the number is loaded into the register of the object. */
    register s32 ofGame asm("a0") = isGame;
    if (ofGame == 0)
        return getStageValues();
    return getGameValues();
}

/* ---- The functions of the scripts ---- */

#define SCRIPT_FUNCTION(Class, name) \
    struct Class : ScriptFunction { \
        Class() : ScriptFunction(name) {} \
        virtual s32 call(lua_State *state); \
    }

SCRIPT_FUNCTION(SetGameFlag, "gw_set_flag");
SCRIPT_FUNCTION(GetGameFlag, "gw_get_flag");
SCRIPT_FUNCTION(GetGameString, "gw_get_string");
SCRIPT_FUNCTION(SetStageFlag, "lw_set_flag");
SCRIPT_FUNCTION(GetStageFlag, "lw_get_flag");
SCRIPT_FUNCTION(SetAreaFlag, "area_set_flag");
SCRIPT_FUNCTION(GetAreaFlag, "area_get_flag");
SCRIPT_FUNCTION(GetCostumePossess, "get_costume_possess");
SCRIPT_FUNCTION(GetCostumePossessNinja, "get_costume_possess_ninja");
SCRIPT_FUNCTION(GetStageNumber, "stage_var_get_int");
SCRIPT_FUNCTION(IsSurvivalMode, "is_survival_mode");

extern "C" void flags_registerScriptFunctions()
{
    ScriptFunction_register(new SetGameFlag);
    ScriptFunction_register(new GetGameFlag);
    ScriptFunction_register(new GetGameString);
    ScriptFunction_register(new SetStageFlag);
    ScriptFunction_register(new GetStageFlag);
    ScriptFunction_register(new SetAreaFlag);
    ScriptFunction_register(new GetAreaFlag);
    ScriptFunction_register(new GetCostumePossess);
    ScriptFunction_register(new GetCostumePossessNinja);
    ScriptFunction_register(new GetStageNumber);
    ScriptFunction_register(new IsSurvivalMode);
}

/* gw_set_flag(name) */
inline s32 SetGameFlag::call(lua_State *state)
{
    flags_setInGame(lua_tostring(state, 1), true);
    return 0;
}

/* gw_get_flag(name) */
inline s32 GetGameFlag::call(lua_State *state)
{
    lua_pushboolean(state, flags_getInGame(lua_tostring(state, 1)));
    return 1;
}

/* gw_get_string(name) */
inline s32 GetGameString::call(lua_State *state)
{
    simd::Octaword name = Octaword_fromText(lua_tostring(state, 1));
    NameTable *table = getGameValues();
    simd::Octaword text = Variables_getText(table, name);
    lua_pushstring(state, (const char *)&text);
    return 1;
}

/* stage_var_get_int(name) */
inline s32 GetStageNumber::call(lua_State *state)
{
    simd::Octaword name = Octaword_fromText(lua_tostring(state, 1));
    lua_pushnumber(state, Variables_getNumber(getStageValues(), name));
    return 1;
}

/* lw_set_flag(name [, value]) */
inline s32 SetStageFlag::call(lua_State *state)
{
    const char *name = lua_tostring(state, 1);
    bool value = true;
    if (lua_type(state, 2) == LUA_TBOOLEAN)
        value = lua_toboolean(state, 2);
    flags_setInStage(name, value);
    return 0;
}

/* lw_get_flag(name) */
inline s32 GetStageFlag::call(lua_State *state)
{
    lua_pushboolean(state, flags_getInStage(lua_tostring(state, 1)));
    return 1;
}

static inline void setNumber(NameTable *table, const simd::Octaword &name, const bool &value)
{
    s32 number = value;
    Variables_setNumber(table, name, number & 1);
}

/* area_set_flag(name [, value]) */
inline s32 SetAreaFlag::call(lua_State *state)
{
    const char *name = lua_tostring(state, 1);
    bool value = true;
    if (lua_type(state, 2) == LUA_TBOOLEAN)
        value = lua_toboolean(state, 2);
    setNumber(getAreaValues(), Octaword_fromText(name), value);
    return 0;
}

/* area_get_flag(name) */
inline s32 GetAreaFlag::call(lua_State *state)
{
    lua_pushboolean(state, (u8)Variables_getNumber(getAreaValues(), Octaword_fromText(lua_tostring(state, 1))));
    return 1;
}

/* is_survival_mode() */
inline s32 IsSurvivalMode::call(lua_State *state)
{
    lua_pushboolean(state, gameProgress_isSurvival());
    return 1;
}

/* get_costume_possess() */
inline s32 GetCostumePossess::call(lua_State *state)
{
    lua_pushboolean(state, D_00649948 == 2);
    return 1;
}

/* get_costume_possess_ninja() */
inline s32 GetCostumePossessNinja::call(lua_State *state)
{
    lua_pushboolean(state, D_00649938 == 2);
    return 1;
}

/* ---- Akie shows an item (TravelDemoManagerEntity) ---- */

/* The words of a command in a text: "akie%mot%name". */
struct WordList {
    char text[0x100];
    char word[0x40];
    s32 length;                 /* 0x140 */
    s32 position;

    WordList(const char *text);
    const char *next();
};

WordList::WordList(const char *text)
{
    length = strlen(text);
    strncpy(this->text, text, sizeof(this->text));
    word[0] = 0;
    position = 0;
}

/* The next word, or 0 at the end. */
const char *WordList::next()
{
    WordList *self = this;
    const char *result = 0;
    if (self->position < self->length) {
        char *to = self->word;
        s32 at;
        char c;
        do {
            at = self->position;
            /* matching device: keeps the letter in a register while the position is counted on. */
            register u8 letter asm("t6") = *(u8 *)&self->text[at];
            at++;
            self->position = at;
            *to = letter;
            /* matching device: the next letter is read after this one is written. */
            asm("" : "+r"(self) : "m"(*to));
            c = self->text[at];
            to++;
        } while (c != '%' && c);
        s32 end = at + 1;
        /* matching device: the order of the two stores, and no early use of the word as the result. */
        asm("sb $0,%0" : "=m"(*to) : "r"(end));
        self->position = end;
        asm volatile("" : : "r"(result));
        result = self->word;
    }
    return result;
}

static inline u128 point(f32 x, f32 y, f32 z, f32 w)
{
    return m2c_ee_vec4_bits(x, y, z, w);
}

TravelDemoManagerEntity::~TravelDemoManagerEntity() throw()
{
    if ((u8)SHandle_isAlive(comment))
        CTask_kill(SHandle_h2p(comment));
    if (dialog) {
        delete dialog;
        dialog = 0;
    }
    tags_removeHandler(&tag);
}

extern "C" {

TravelDemoManagerEntity *TravelDemoManagerEntity_create(const simd::Octaword &name, const TravelDemoOrder &order)
{
    return new TravelDemoManagerEntity(name, order);
}

const TravelItemRow *travelDemo_findItem(const TravelItem *item)
{
    u32 i = 0;
    do {
        s32 type = item->type;
        const TravelItemRow *row = &travelDemo_items[i];
        if (type == TRAVEL_BY_NAME) {
            if (strcmp(row->text, ((const TravelDemoOrder *)item)->text) == 0)
                return row;
        } else if (row->type == type && row->number == item->number) {
            return row;
        }
    } while (++i < 35);
    return 0;
}

const TravelGadgetModel *travelDemo_findGadgetModel(const TravelItem *item)
{
    const TravelGadgetModel *row = 0;
    if (item->type == TRAVEL_GADGET) {
        u32 i = 0;
        do {
            row = &travelDemo_gadgetModels[i++];
            if (item->number == row->number)
                return row;
        } while (i < 6);
        row = 0;
    }
    return row;
}

}

inline void *TravelDemoManagerEntity::query(u128 name)
{
    if (nameDifference(name, NAME16("stationDemoIF")))
        return 0;
    return &part;
}

/* The model is in Akie's hand. */
inline void TravelDemoManagerEntity::interact()
{
    if (order.item.type == TRAVEL_IN_HAND && model) {
        Entity *akie = entities_find(Octaword_fromText("StationAkie"));
        if (akie) {
            Matrix hand;
            s32 found = akie->getMatrix(NAME16("loc_handR"), &hand);
            if ((u8)found)
                Model_setMatrix(model, &hand);
        }
    }
}

inline u8 TravelDemoPart::isDone() { return owner->closing; }
inline s32 TravelDemoPart::answer() { return owner->answer; }
inline void TravelDemoPart::end() { Entity_kill(owner); }
inline void TravelDemoPart::start() { owner->active = true; }

inline s32 AkieTagHandler::run(const char *text)
{
    Entity *akie = entities_find(Octaword_fromText("StationAkie"));
    if (!akie)
        return 1;
    StationCharPart *character = (StationCharPart *)akie->query(NAME16("stationCharIf"));
    WordList words(text);
    if (strcmp(words.next(), "akie") != 0)
        return 1;
    while (const char *word = words.next()) {
        if (strcmp(word, "mot") == 0) {
            word = words.next();
            character->play(word);
        } else if (strcmp(word, "loop_mot") == 0) {
            word = words.next();
            character->setNext(word);
        } else if (strcmp(word, "text_wait") == 0) {
            s32 wait = atoi(words.next());
            s32 scaled = wait * 50;
            if (game_tvSystem == 1)
                wait = scaled / 60;
            owner->wait = wait;
        }
    }
    return 1;
}

/* ---- Launchers of screens ---- */

static inline simd::Octaword emptyOctaword()
{
    simd::Octaword name;
    name.lo = 0;
    name.hi = 0;
    return name;
}

/* The same as isSame. */
static inline bool isFeature(const simd::Octaword &feature, const simd::Octaword &name)
{
    return sameName(feature.lo, name.lo) && sameName(feature.hi, name.hi);
}

extern "C" {

Entity *ScreenLauncherEntity_create(const simd::Octaword &name, const simd::Octaword &triggerName,
                                    const simd::Octaword &feature, const simd::Octaword &leaveTag)
{
    simd::Octaword fortune = NAME32("fortune");
    if (isSame(feature, fortune))
        return new ScreenLauncherEntity(name, triggerName, QueryScreen_create(AREA_GROUP, "query_fortune", stationQuery_openFortune, 0), "approach_fortune", leaveTag);
    simd::Octaword cinema = NAME32("cinema");
    if (isFeature(feature, cinema))
        return new ScreenLauncherEntity(name, triggerName, QueryScreen_create(AREA_GROUP, "query_cinema", stationQuery_openCinema, 0), "approach_cinema", leaveTag);
    simd::Octaword shopSuper = NAME32("shop_super");
    if (isFeature(feature, shopSuper))
        return new ScreenLauncherEntity(name, triggerName, ShopScreen_create(0), 0, leaveTag);
    simd::Octaword shopHobby = NAME32("shop_hobby");
    if (isFeature(feature, shopHobby))
        return new ScreenLauncherEntity(name, triggerName, ShopScreen_create(1), 0, leaveTag);
    simd::Octaword shopBook = NAME32("shop_book");
    if (isFeature(feature, shopBook))
        return new ScreenLauncherEntity(name, triggerName, ShopScreen_create(2), 0, leaveTag);
    simd::Octaword shopRecord = NAME32("shop_record");
    if (isFeature(feature, shopRecord))
        return new ScreenLauncherEntity(name, triggerName, ShopScreen_create(3), 0, leaveTag);
    simd::Octaword monkeybook = NAME32("monkeybook");
    if (isFeature(feature, monkeybook))
        return new ScreenLauncherEntity(name, triggerName, MonkeyBook_create(), 0, leaveTag);
    simd::Octaword galleryLibrary = NAME32("gallery_library");
    if (isFeature(feature, galleryLibrary))
        return new ScreenLauncherEntity(name, triggerName, GalleryLauncher_create(0), 0, leaveTag);
    simd::Octaword galleryTheater = NAME32("gallery_theater");
    if (isFeature(feature, galleryTheater))
        return new ScreenLauncherEntity(name, triggerName, GalleryLauncher_create(1), 0, leaveTag);
    simd::Octaword galleryMinigame = NAME32("gallery_minigame");
    if (isFeature(feature, galleryMinigame))
        return new ScreenLauncherEntity(name, triggerName, GalleryLauncher_create(2), 0, leaveTag);
    simd::Octaword tutorial = NAME32("tutorial");
    if (isFeature(feature, tutorial))
        return new ScreenLauncherEntity(name, triggerName, GalleryLauncher_create(3), 0, leaveTag);
    simd::Octaword memorycard = NAME32("memorycard");
    if (isFeature(feature, memorycard))
        return new ScreenLauncherEntity(name, triggerName, memoryCard_createInStage(), "approach_saveload", leaveTag);
    simd::Octaword npcAkie = NAME32("npc_akie");
    if (isFeature(feature, npcAkie))
        return new StationAkieEntity(Octaword_fromText("StationAkie"));
    simd::Octaword approachShopping = NAME32("approach_shopping");
    if (isFeature(feature, approachShopping)) {
        if (stationComment_isNew("approach_shopping"))
            return new ScreenLauncherEntity(name, triggerName, 0, "approach_shopping", leaveTag);
    }
    return 0;
}

Entity *warpGateLauncher_create(const simd::Octaword &name, const simd::Octaword &triggerName,
                                const simd::Octaword &leaveTag)
{
    return new ScreenLauncherEntity(name, triggerName, warpGate_createScreen(), 0, leaveTag);
}

Entity *tutorialExit_create(const simd::Octaword &name, const simd::Octaword &triggerName)
{
    return new ScreenLauncherEntity(name, triggerName, QueryScreen_create("monitor", "comment_QUERY_EXIT_TUTORIAL", tutorialQuery_leave, 1), 0, emptyOctaword());
}

}

/* ---- What Akie says when the player comes to a shop for the first time ---- */


StationComment::StationComment() : label(0) { reset(); }

StationComment::StationComment(const char *name) : label(0)
{
    reset();
    strcpy(this->name, name);
    /* matching device: the first name is not used. */
    simd::Octaword styles[2];
    const char *text = findText();
    new (&styles[1]) simd::Octaword(Octaword_fromText(TALK_GROUP));
    label = text_create(AREA_GROUP, text, styles[1]);
    void *shown = SHandle_h2p(label);
    new (&styles[1]) simd::Octaword(Octaword_fromText(TALK_GROUP));
    TextLabel_setListener(shown, styles[1]);
    TextLabel_setCanSkip(SHandle_h2p(label), 1);
    PLACE_LABEL(SHandle_h2p(label), (u128 &)place);
#ifndef VERSION_SCPS_15096
    TextLabel_resetColorAfterText(SHandle_h2p(label));
#endif
}

/* Takes the pictures of ui_travel.pck out of the memory again. */
void StationComment::freePictures()
{
    void *files = fileReader();
    PictureFile file(FileReader_load(files, "/etc/travel/ui_travel.pck.sz", FileReader_getDefaultAllocator(files), 0));
    PackageReader_removeResources(&file);
    LayoutSet_clear(&pictures);
    spriteLayers_delete(0x19);
    FileReader_free(files, "/etc/travel/ui_travel.pck");
}

StationComment::~StationComment() throw()
{
    freePictures();
    if ((u8)SHandle_isAlive(label))
        CTask_kill(SHandle_h2p(label));
}

void StationComment::reset()
{
    (u128 &)place = point(42.0f, 300.0f, 1.0f, 1.0f);
    loadPictures();
    waitingCount = 0;
    closing = false;
    done = false;
    wait = 0;
}

void StationComment::add(const char *group, const char *text)
{
    if (!(u8)SHandle_isAlive(label)) {
        /* matching device: the first name is not used. */
        simd::Octaword styles[2];
        new (&styles[1]) simd::Octaword(Octaword_fromText(TALK_GROUP));
        label = text_create(group, text, styles[1]);
        void *shown = SHandle_h2p(label);
        new (&styles[1]) simd::Octaword(Octaword_fromText(TALK_GROUP));
        TextLabel_setListener(shown, styles[1]);
        PLACE_LABEL(SHandle_h2p(label), m2c_ee_vec4_bits(42, 300, 1, 1));
        TextLabel_setCanSkip(SHandle_h2p(label), 1);
#ifndef VERSION_SCPS_15096
        TextLabel_resetColorAfterText(SHandle_h2p(label));
#endif
    } else {
        strncpy(waiting[waitingCount].group, group, 32);
        strncpy(waiting[waitingCount].text, text, 32);
        waitingCount++;
    }
}

void StationComment::update()
{
    if (closing) {
        if (wait-- < 0)
            done = true;
    } else if (!done) {
        LayoutSet_update(&pictures);
        LayoutSet_draw(&pictures);
        SoundConfig_fadeForPhone(D_006981A8);
        if (TextLabel_hasEnded(SHandle_h2p(label))) {
            if (waitingCount > 0) {
                CTask_kill(SHandle_h2p(label));
                waitingCount--;
                /* matching device: the first name is not used. */
                simd::Octaword styles[2];
                new (&styles[1]) simd::Octaword(Octaword_fromText(TALK_GROUP));
                const Text &next = waiting[waitingCount];
                label = text_create(next.group, next.text, styles[1]);
                void *shown = SHandle_h2p(label);
                new (&styles[1]) simd::Octaword(Octaword_fromText(TALK_GROUP));
                TextLabel_setListener(shown, styles[1]);
                PLACE_LABEL(SHandle_h2p(label), (u128 &)place);
                TextLabel_setCanSkip(SHandle_h2p(label), 1);
#ifndef VERSION_SCPS_15096
                TextLabel_resetColorAfterText(SHandle_h2p(label));
#endif
            } else {
                CTask_kill(SHandle_h2p(label));
                LayoutSet_clear(&pictures);
                closing = true;
                wait = 10;
            }
        }
    }
}

/* The text for the name, for example "c_s08" for "approach_shopping". */
inline const char *StationComment::findText()
{
    for (u32 i = 0; i < 14; i++) {
        if (strcmp(stationComment_texts[i][0], name) == 0)
            return *(stationComment_texts[i] + 1);
    }
    return 0;
}

StationCommentSlot::StationCommentSlot() throw() { comment = 0; }
StationCommentSlot::~StationCommentSlot() throw() { delete comment; }

extern "C" s32 stationComment_isNew(const char *name)
{
    NameTable *table = getGameValues();
    simd::Octaword key = Octaword_fromText(name);
    s32 known = (u8)Variables_getNumber(table, key);
    return known ^ 1;
}

void StationCommentSlot::start(const char *name)
{
    delete comment;
    comment = new StationComment(name);
    NameTable *table = getGameValues();
    simd::Octaword key = Octaword_fromText(name);
    /* matching device: the value goes into its register before the other arguments. */
    register s32 on asm("a2") = true;
    asm("" : "+r"(table));
    Variables_setNumber(table, key, on);
}

bool StationCommentSlot::startIfNew(const char *name)
{
    if (stationComment_isNew(name)) {
        start(name);
        return true;
    }
    return false;
}

void StationCommentSlot::update()
{
    if (comment) {
        comment->update();
        if (comment->done) {
            delete comment;
            comment = 0;
        }
    }
}

void StationCommentSlot::add(const char *group, const char *text)
{
    if (!comment)
        comment = new StationComment;
    comment->add(group, text);
}

bool StationCommentSlot::isRunning() { return comment != 0; }

/* ---- Answers of the questions, and Akie's face ---- */

extern "C" {

void npcFace_setForMotion(s32 npc, Puppet *puppet, s32 channel)
{
    NpcFaceAnimManager::set((NpcFaceAnimManager::NpcType)npc, puppet, puppet->layers[0].playing.motion, puppet->layers[0].playing.time, channel);
}

void npcFace_setByName(s32 npc, Puppet *puppet, const char *motion, s32 channel, f32 time)
{
    void *motions = getMotionTable();
    NpcFaceAnimManager::set((NpcFaceAnimManager::NpcType)npc, puppet, MotionTable_find(motions, Octaword_fromText(motion)), time, channel);
}

void stationQuery_openFortune(s32 answer)
{
    if (answer == 0) {
        simd::Octaword screen = NAME32("fortune");
        stageCommand_breakGame(screen);
    }
}

void stationQuery_openCinema(s32 answer)
{
    if (answer == 0) {
        simd::Octaword screen = NAME32("cinema");
        stageCommand_breakGame(screen);
    }
}

void tutorialQuery_leave(s32 answer)
{
    if (answer == 1)
        stageCommand_clearStage(false);
}

}

/* ---- The talk ---- */

static inline PlayerPart *playerPart() { return (PlayerPart *)getPlayer()->query(NAME16("player")); }

inline void StationTalk::start()
{
    s32 kinds;
    EntityKinds_constructFromFour(&kinds, ENTITY_SYSTEM, ENTITY_GIMMICK, 0, 0);
    entities_setRunningKinds(kinds);
    playerPart()->hold(true, 0);
    StationDemoPart *part = (StationDemoPart *)demo->query(NAME16("stationDemoIF"));
    if (part)
        part->start();
}

inline s32 StationTalk::update()
{
    s32 goesOn = 1;
    StationDemoPart *part = (StationDemoPart *)demo->query(NAME16("stationDemoIF"));
    if (part)
        goesOn = part->isDone() == 0;
    if (goesOn)
        return 1;
    entities_setRunningKinds(-1);
    playerPart()->hold(false, 0);
    return 0;
}

/* ---- The launchers' own functions ---- */

inline bool ScreenLauncherEvent::hasComment() const
{
    s32 empty = emptyName(comment.lo) && emptyName(comment.hi);
    return empty ^ 1;
}

inline bool ScreenLauncherEvent::isComment(const simd::Octaword &name) const
{
    return sameNameAsm2(comment.lo, name.lo) && sameNameAsm2(comment.hi, name.hi);
}

inline bool ScreenLauncherEntity::hasLeaveTag() const
{
    s32 empty = emptyName(leaveTag.lo) && emptyName(leaveTag.hi);
    return empty ^ 1;
}

inline void ScreenLauncherTrigger::set(s32 on)
{
    /* matching device: only the low byte is stored, without a test. */
    (u8 &)next = on;
}

inline void *ScreenLauncherEntity::query(u128 name)
{
    if (nameDifference(name, NAME16("Trigger")))
        return 0;
    return &trigger;
}

inline void ScreenLauncherEntity::preDraw()
{
    trigger.on = trigger.next;
    if (event.screen) {
        event.screen->isOpen = event.screen->wantsOpen;
        event.screen->preDraw();
    }
    if (!EntityHandle_isValid(&triggerEntity))
        EntityHandle_assign(&triggerEntity, entities_find(triggerName));
}

inline void ScreenLauncherEntity::update()
{
    if (event.screen)
        event.screen->update();
    Trigger *own = &trigger;
    own->set(event.screen ? (u8)event.screen->wantsOpen : 0);
    if (EntityHandle_isValid(&triggerEntity)) {
        TriggerPart *entered = (TriggerPart *)EntityHandle_get(&triggerEntity)->query(NAME16("Trigger"));
        if (entered->on) {
            if (!started) {
                playerPart()->hold(true, 0);
                stageCommand_beginModelEvent(&event);
                started = true;
            }
        } else {
            started = false;
        }
    }
}

inline void ScreenLauncherEvent::start()
{
    pads_stopVibration(this);
    opened = false;
    skipped = false;
    withSound = false;
    frames = 0;
    s32 kinds;
    EntityKinds_constructFromFour(&kinds, ENTITY_SYSTEM, ENTITY_PLAYER, ENTITY_GIMMICK, 0);
    entities_setRunningKinds(kinds);
    playerPart()->hold(true, 0);
    if (hasComment()) {
        slot.startIfNew((const char *)&comment);
        if (isComment(Octaword_fromText("approach_cinema"))) {
            NameTable *table = getGameValues();
            s32 seen = (u8)Variables_getNumber(table, Octaword_fromText("theater_flag"));
            if (seen ^ 1) {
                slot.add(AREA_GROUP, "c_u09");
                skipped = true;
                withSound = true;
            }
        } else if (isComment(Octaword_fromText("approach_shopping"))) {
            skipped = true;
        }
    }
}

inline s32 ScreenLauncherEvent::update()
{
    guide_hide();
    frames++;
    if (slot.isRunning()) {
        slot.update();
        return 1;
    }
    if (!opened && !skipped) {
        screen->wantsOpen = true;
        opened = true;
        return 1;
    }
    if (!skipped && screen->wantsOpen) {
        playerPart()->hold(true, 0);
        guide_hide();
        return 1;
    }
    if (frames < 2)
        return 1;
    entities_setRunningKinds(-1);
    entities_clearRunsAlways();
    playerPart()->hold(false, 0);
    requestCameraSwitch();
    if (owner->hasLeaveTag()) {
        void *tag = PlaceholderTable_find(stagePlaceholders, owner->leaveTag);
        if (tag) {
            Matrix place = Placeholder_getMatrix(tag);
            Matrix base;
            getPlayer()->getMatrix(NAME16("base"), &base);
            Matrix back;
            Matrix *inverse = Matrix_invert(&back, &base);
            Matrix change;
            Matrix_multiply(&change, &place, inverse);
            ((MainPlayerPart *)getPlayer()->query(NAME16("main_player")))->push(&change, -1);
        }
    }
    if (withSound)
        sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
    return 0;
}

/* The camera of the station goes back to its place behind the player. */
inline void ScreenLauncherEvent::requestCameraSwitch()
{
    simd::Octaword name = NAME32("station_camera_00");
    Entity *camera = entities_find(name);
    if (camera) {
        void *pipe = camera->query(NAME16("MessagePipe"));
        if (pipe) {
            simd::Octaword message = NAME32("reqSwitchCam");
            MessagePipe_send(pipe, message);
        }
    }
}

/* ---- Akie ---- */

inline StationAkieEntity::~StationAkieEntity() throw() { delete puppet; }

inline void *StationAkieEntity::query(u128 name)
{
    if (nameDifference(name, NAME16("stationCharIf")))
        return 0;
    return &part;
}

inline bool StationAkieEntity::getMatrix(u128 point, Matrix *out)
{
    if (sameName(point, NAME16("loc_handR"))) {
        simd::Octaword name;
        name.lo = point;
        name.hi = 0;
        s32 node = Puppet_findNode(puppet, &name, 0);
        if (node >= 0) {
            Matrix *body = Puppet_getMatrix(puppet);
            Matrix *nodes = Puppet_getNodeMatrices(puppet);
            Matrix place;
            Matrix_multiply(&place, body, &nodes[node]);
            *out = place;
            return true;
        }
    }
    return false;
}

inline void StationAkieEntity::preDraw()
{
    frames++;
    Puppet_preDraw(puppet);
}

inline void StationAkiePart::play(const char *motion)
{
    f32 start = 0.0f;
    Puppet *puppet = owner->puppet;
    simd::Octaword name = Octaword_fromText(motion);
    if (Puppet_setMotion(puppet, &name, 0, 0, start))
        Puppet_applyMotions(puppet);
    Puppet_getMotionLength(puppet, 0, 0);
    owner->talkTime = start;
    owner->puppet->layers[0].loops = false;
}

inline void StationAkiePart::setNext(const char *motion) { owner->nextMotion = Octaword_fromText(motion); }
inline void StationAkiePart::keepStill() { owner->still = true; }
inline void StationAkiePart::lookAtPlayer() { owner->still = false; }
