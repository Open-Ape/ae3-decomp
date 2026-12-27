/*
 * The state of the game: what the player has, the options, the tables of named values, and what has to be kept and given back
 * around a stage. include/game/game/play_status.h explains the parts and the course of a game.
 */
#include "game/game/play_status.h"
#include "game/game/world_info.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;

void *operator new[](__SIZE_TYPE__) throw();

/* Packs a block of memory with zlib (original file gz_deflate). */
struct GZDeflator {
    char *data;
    s32 size;

    inline GZDeflator(const void *source, u32 size, s32 level);
    inline ~GZDeflator();
};

extern "C" {
void Octaword_fromText(Name *out, const char *text);
s32 snprintf(char *target, u32 size, const char *format, ...);
s32 sprintf(char *target, const char *format, ...);
s32 atexit(void (*function)(void));
void *_Znwj(u32);
void _ZdlPv(void *);
void _ZdaPv(void *);

/* Memory with the names of its owner and of the function, for the messages of the debug version. */
void *MemoryManager_allocate(u32 size, const char *owner, const char *function) throw();
void MemoryManager_free(void *) throw();
void GZDeflator_construct(GZDeflator *self, const void *source, u32 size, s32 level) throw();
void GZDeflator_destruct(GZDeflator *self) throw();
void gzinf_unpack(const void *source, u32 size, void *target, u32 targetSize) throw(); /* unpacks */

s32 simd_matchesPattern(s128 value, s128 pattern);        /* whether a half of a name has the letters of the pattern */

/* ValueTable::getName with the place for the name written out: the name is made where it stays. */
void ValueTable_getNameTo(Name *out, ValueTable *self, const Name &key) asm("Variables_getText");

extern StageBackups stageBackups;
extern s8 stageBackupsReady;
extern AreaValuesList areaValuesList;
extern s8 areaValuesListReady;
extern ValueTable globalValues, gameValues, stageValues;
extern s8 globalValuesReady, gameValuesReady, stageValuesReady;
extern u8 language_isEuropean;                               /* not 0: a new player begins without subtitles */

void PlayerStatus_construct(PlayerStatus *self);
void OptionsKeeper_restore(OptionsKeeper *self);

/* The functions of the classes in play_status.h that the original had inside them; at the end of this file. */
void fill_AreaValues(AreaValues **first, AreaValues **last, AreaValues *const &value);
void fill_PossessState(PossessState *first, PossessState *last, const PossessState &value);
void fill_s32(s32 *first, s32 *last, const s32 &value);
void fill_flags(u8 *first, u8 *last, const u8 &value);
void LoadoutBackup_construct(LoadoutBackup *self, s32 mode, PlayerStatus *status, const Name *area) throw();
void LoadoutBackup_saveEquipment(LoadoutBackup *self, PlayerStatus *status);
void LoadoutBackup_restoreEquipment(const LoadoutBackup *self, PlayerStatus *status);
void LoadoutBackup_restoreCaptures(const LoadoutBackup *self, PlayerStatus *status);
void GameOptions_construct(GameOptions *self, ValueTable *values);
void AreaValues_destruct(AreaValues *self);
void AreaValuesList_select(AreaValuesList *self, const Name *area);
void gameValues_keepForFilm(ValueTable *values);
Name *findSuccessfulFilm(Name *out, ValueTable *values);
void PlayerStatus_equipForTutorial(PlayerStatus *self, const Name *area);
}

/* A name for a table of values, made from a text where it is used. */
struct Key : Name {
    Key(const char *text) { Octaword_fromText(this, text); }
};

/* A name that the program holds ready with all its 32 letters. */
union NameConstant {
    char text[32];
    Name name;
};

/* matching device: the larger and the smaller of two numbers with the packed instructions; the compiler has no form of its
 * own for them. The result is the lowest of four words, which sll x,x,0 takes out. */
static inline s32 maximum(s32 a, s32 b)
{
    s32 result;
    asm("pmaxw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(result) : "r"(result));
    return result;
}

static inline s32 clamp(s32 value, s32 limit)
{
    s32 result;
    value = maximum(value, 0);
    asm("pminw %0,%1,%2" : "=r"(result) : "r"(value), "0"(limit));
    asm("sll %0,%1,0" : "=r"(result) : "r"(result));
    return result;
}

static inline f32 clamp(f32 value, f32 limit)
{
    asm("max.s %0,%1,%2" : "=f"(value) : "f"(value), "f"(0.0f));
    asm("min.s %0,%1,%2" : "=f"(value) : "f"(value), "f"(limit));
    return value;
}

static inline s32 bitsOf(f32 value)
{
    union {
        f32 value;
        s32 bits;
    } both;
    both.value = value;
    return both.bits;
}

/* The fields of PlayerStatus from costume to buttons are a struct of their own in the original: some functions add its place
 * (0x0C) to the address first. */
struct Equipment {
    s32 costume;
    f32 costumeTime, costumeEnergy, costumeEnergyMax;
    s32 costumes[COSTUME_COUNT];
    s32 gadgets[GADGET_COUNT];
    s32 buttons[GADGET_BUTTON_COUNT];
};

static inline Equipment *equipmentOf(PlayerStatus *status)
{
    return (Equipment *)&status->costume;
}

/* matching device: the address that lies some bytes behind a struct, made before a field is read or written: for lists that
 * are gone through with the first element. The two are added in the order in which they are written. */
template <class T>
static inline T *shift(T *object, s32 bytes)
{
    T *shifted = (T *)((u8 *)object + bytes);
    asm("" : "+r"(shifted));
    return shifted;
}

template <class T>
static inline T *shift(s32 bytes, T *object)
{
    T *shifted = (T *)((u32)bytes + (u32)object);
    asm("" : "+r"(shifted));
    return shifted;
}

/* The bits of a float field, for the tables of values. */
#define BITS(field) (*(s32 *)&(field))

/* The same number four times. */
static inline u128 splat(f32 number)
{
    m2c_ee_v4si pair = (m2c_ee_v4si)m2c_ee_ppacw_bits(number, number);
    return (u128)__builtin_mips5900_ppacw(pair, pair);
}

/* Only the lowest bit of a flag goes into a table. */
static inline s32 lowBit(s32 flag)
{
    return (u32)flag & 1;
}

static inline void setFlag(ValueTable *values, const Name &key, s32 on)
{
    /* matching device: the table and the value go into their registers before the key. */
    register ValueTable *table asm("a0") = values;
    register s32 value asm("a2") = on;
    asm("" : "+r"(table), "+r"(value) : : "a1");
    table->setNumber(key, value);
}

/* Puts the first eleven options into a table; the place on the screen and the brightness follow in each function. key is a
 * name of the caller to work with. matching device: a macro and names that are used again, because each function has
 * exactly two names on its stack. */
#define STORE_FIRST_OPTIONS(values, options, key) \
    do { \
        Octaword_fromText(&key, "ruby_flag"); \
        (values)->setNumber(key, lowBit((options).ruby)); \
        Octaword_fromText(&key, "subtitle_flag"); \
        (values)->setNumber(key, lowBit((options).subtitles)); \
        Octaword_fromText(&key, "vibration_flag"); \
        (values)->setNumber(key, lowBit((options).vibration)); \
        Octaword_fromText(&key, "quick_costume_flag"); \
        (values)->setNumber(key, lowBit((options).quickCostume)); \
        Octaword_fromText(&key, "quick_mecha_flag"); \
        (values)->setNumber(key, lowBit((options).quickGadget)); \
        Octaword_fromText(&key, "sound_output_method"); \
        (values)->setName(key, (options).soundOutput); \
        Octaword_fromText(&key, "bgm_volume"); \
        (values)->setNumber(key, (options).musicVolume); \
        Octaword_fromText(&key, "se_volume"); \
        (values)->setNumber(key, (options).effectsVolume); \
        Octaword_fromText(&key, "listen_point"); \
        (values)->setName(key, (options).listenPoint); \
        Octaword_fromText(&key, "reverse_vaxis_flag"); \
        (values)->setNumber(key, lowBit((options).reverseVertical)); \
        Octaword_fromText(&key, "wide_screen_flag"); \
        (values)->setNumber(key, lowBit((options).wideScreen)); \
    } while (0)

/* matching device: these fields are enums in the original, whose stores the compiler may move past those of numbers. */
enum Choice { CHOICE_NONE };
#define NUMBER(field) (*(Choice *)&(field))
#define POSSESS(list) ((PossessState *)(list))

/* Every entry of a list. */
template <s32 N>
static inline void fillList(s32 (&list)[N], const s32 &value)
{
    fill_s32(list, list + N, value);
}

template <s32 N>
static inline void fillList(s32 (&list)[N], const PossessState &value)
{
    fill_PossessState(POSSESS(list), POSSESS(list) + N, value);
}

template <s32 N>
static inline void fillList(u8 (&list)[N], const u8 &value)
{
    fill_flags(list, list + N, value);
}

/* The two objects below are made where they are used first. */
static inline StageBackups *getStageBackups()
{
    if (!stageBackupsReady) {
        stageBackupsReady = 1;
        stageBackups.status = 0;
        stageBackups.loadout = 0;
    }
    return &stageBackups;
}

static inline AreaValuesList *getAreaValuesList()
{
    if (!areaValuesListReady) {
        AreaValues *none = 0;
        areaValuesList.current = 0;
        fill_AreaValues(areaValuesList.areas, areaValuesList.areas + 16, none);
        areaValuesListReady = 1;
    }
    return &areaValuesList;
}

static inline void clearAreaValues(AreaValuesList *list)
{
    for (AreaValues **slot = list->areas; slot != list->areas + 16 && *slot; ++slot) {
        AreaValues *area = *slot;
        if (area) {
            AreaValues_destruct(area);
            _ZdlPv(area);
        }
        *slot = 0;
    }
    list->current = 0;
}

extern "C" {

Name *makeNumberedKey(Name *out, const char *text, s32 number)
{
    char key[32];
    snprintf(key, sizeof(key), "%s_%d", text, number);
    Octaword_fromText(out, key);
    return out;
}

void PlayerStatus_construct_base(PlayerStatus *self)
{
    self->character = 0;
    PlayerStatus_reset(self);
}

void PlayerStatus_construct(PlayerStatus *self)
{
    self->character = 0;
    PlayerStatus_reset(self);
}

s32 PlayerStatus_addLives(PlayerStatus *self, s32 change)
{
    return self->lives = clamp(self->lives + change, 99);
}

/* Things of the shop and of the stages give this. */
void PlayerStatus_raiseCostumeEnergyMax(PlayerStatus *self)
{
    /* matching device: the zero and the sum are kept in two registers of their own; clamp takes other ones. */
    f32 zero = 0.0f;
    register f32 value asm("$f2") = self->costumeEnergyMax + 100.0f;
    asm("" : "+f"(zero), "+f"(value));
    asm("max.s %0,%1,%2" : "=f"(zero) : "f"(value), "0"(zero));
    self->costumeEnergyMax = zero <? 1100.0f;
}

f32 PlayerStatus_addEnergy(PlayerStatus *self, f32 change)
{
    return self->energy = clamp(self->energy + change, 100.0f);
}

f32 PlayerStatus_addCostumeEnergy(PlayerStatus *self, f32 change)
{
    f32 energy = self->costumeEnergy + change;
    /* matching device: clamp, but the limit is read after the first half. */
    asm("max.s %0,%1,%2" : "=f"(energy) : "f"(energy), "f"(0.0f));
    f32 most = self->costumeEnergyMax;
    asm("min.s %0,%1,%2" : "=f"(energy) : "f"(energy), "f"(most));
    return self->costumeEnergy = energy;
}

/* Every hundredth chip is one more life; the caller looks after that (probably). */
s32 PlayerStatus_addChips(PlayerStatus *self, s32 change)
{
    return self->chips = clamp(self->chips + change, 9999);
}

void PlayerStatus_setPellets(PlayerStatus *self, s32 kind, s32 count)
{
    s32 result;
    s32 limit;
    /* matching device: the same steps as in clamp, but the address of the entry is made between them. */
    u8 *shifted;
    asm("pmaxw %0,%1,%2" : "=r"(count) : "r"(count), "r"(0));
    asm("addu %0,%1,%2" : "=r"(shifted) : "r"(self), "r"(kind * 4));
    limit = self->pelletsMax[kind];
    asm("sll %0,%1,0" : "=r"(count) : "r"(count), "r"(shifted), "r"(limit));
    asm("pminw %0,%1,%2" : "=r"(result) : "r"(count), "0"(limit));
    asm("sll %0,%1,0" : "=r"(result) : "r"(result));
    ((PlayerStatus *)shifted)->pellets[0] = result;
}

void PlayerStatus_setPelletsMax(PlayerStatus *self, s32 kind, s32 count)
{
    self->pelletsMax[kind] = count;
}

void PlayerStatus_setChips(PlayerStatus *self, s32 count)
{
    /* chipsMost = maximum(chipsMost, count); chips = clamp(count, 9999);
     * matching device: the steps of both are mixed, and each result takes the register of a value that is not needed again. */
    s32 most = self->chipsMost;
    s32 chips = 0;
    s32 limit = 9999;
    asm("pmaxw %0,%1,%2" : "=r"(chips) : "r"(count), "0"(chips));
    asm("pmaxw %0,%1,%2" : "=r"(count) : "r"(most), "0"(count));
    asm("sll %0,%1,0" : "=r"(chips) : "0"(chips));
    asm("sll %0,%1,0" : "=r"(most) : "r"(count));
    asm("pminw %0,%1,%2" : "=r"(limit) : "r"(chips), "0"(limit));
    asm("sll %0,%1,0" : "=r"(limit) : "0"(limit));
    self->chipsMost = most;
    self->chips = limit;
}

/* The boy or girl stays: a new game asks for it before. */
void PlayerStatus_reset(PlayerStatus *self)
{
    self->lives = 3;
    self->energy = 100.0f;

    NUMBER(self->costume) = (Choice)0;
    self->costumeTime = 0;
    self->costumeEnergy = 100.0f;
    self->costumeEnergyMax = 100.0f;
    fillList(self->costumes, POSSESS_NOT_YET);
    fillList(self->gadgets, POSSESS_NOT_YET);
    POSSESS(self->costumes)[0] = POSSESS_OWNED;
    POSSESS(self->gadgets)[2] = POSSESS_OWNED;
    NUMBER(self->buttons[1]) = (Choice)2;
    NUMBER(self->buttons[3]) = (Choice)0;
    NUMBER(self->buttons[2]) = (Choice)0;
    NUMBER(self->buttons[0]) = (Choice)0;

    NUMBER(self->currentButton) = (Choice)1;
    NUMBER(self->pellet) = (Choice)0;
    fillList(self->pellets, 0);
    fillList(self->pelletsMax, 9);

    self->car = 0;
    fillList(self->cars, POSSESS_NOT_YET);
    POSSESS(self->cars)[0] = POSSESS_OWNED;
    self->dance = 0;
    fillList(self->dances, POSSESS_NOT_YET);
    POSSESS(self->dances)[0] = POSSESS_OWNED;

    self->chips = self->chipsMost = 0;
    fillList(self->captured, 0);
    fillList(self->shopItems, 0);
    self->shopItems[229] = 1;
}

s32 PlayerStatus_hasCostume(const PlayerStatus *self)
{
    /* matching device: a loop with goto; an ordinary one would count with a pointer. */
    s32 i = 1;
next:
    const PlayerStatus *shifted = (const PlayerStatus *)((const u8 *)self + i * 4);
    i++;
    if (shifted->costumes[0] == POSSESS_OWNED)
        return 1;
    if (i < COSTUME_COUNT)
        goto next;
    return 0;
}

/* Goes the way through a table of values: a save knows each value by its name. */
s32 PlayerStatus_write(PlayerStatus *self, void *target)
{
    ValueTable table;
    ValueTable *values = &table;
    Name key;
    /* matching device: keeps the address of the table in a register all the time. */
    asm("" : "+r"(values) : "r"(self));
    values->construct();
    Octaword_fromText(&key, "player_type");
    values->setNumber(key, self->character);
    Octaword_fromText(&key, "player_left");
    values->setNumber(key, self->lives);
    Octaword_fromText(&key, "player_life");
    values->setNumber(key, BITS(self->energy));
    Octaword_fromText(&key, "player_costume");
    values->setNumber(key, self->costume);
    Octaword_fromText(&key, "player_energy");
    values->setNumber(key, BITS(self->costumeEnergy));
    Octaword_fromText(&key, "player_energy_capacity");
    values->setNumber(key, BITS(self->costumeEnergyMax));
    Octaword_fromText(&key, "costume_timer");
    values->setNumber(key, BITS(self->costumeTime));
    Equipment *equipment;
    for (s32 i = 0; i < COSTUME_COUNT; ++i) {
        makeNumberedKey(&key, "costume_possess", i);
        equipment = equipmentOf(self);
        values->setNumber(key, shift(i * 4, equipment)->costumes[0]);
    }
    for (s32 i = 0; i < GADGET_COUNT; ++i) {
        makeNumberedKey(&key, "gmecha_possess", i);
        values->setNumber(key, self->gadgets[i]);
    }
    for (s32 i = 0; i < GADGET_BUTTON_COUNT; ++i) {
        makeNumberedKey(&key, "gmecha_assign", i);
        values->setNumber(key, equipment->buttons[i]);
    }
    Octaword_fromText(&key, "gmecha_currentkey");
    values->setNumber(key, self->currentButton);
    Octaword_fromText(&key, "ammo_type");
    values->setNumber(key, self->pellet);
    for (s32 i = 0; i < PELLET_KIND_COUNT; ++i) {
        makeNumberedKey(&key, "ammo_count", i);
        values->setNumber(key, self->pellets[i]);
    }
    for (s32 i = 0; i < PELLET_KIND_COUNT; ++i) {
        makeNumberedKey(&key, "ammo_max", i);
        values->setNumber(key, self->pelletsMax[i]);
    }
    Octaword_fromText(&key, "rccar_type");
    values->setNumber(key, self->car);
    for (s32 i = 0; i < RC_CAR_COUNT; ++i) {
        makeNumberedKey(&key, "rccar_poss", i);
        values->setNumber(key, self->cars[i]);
    }
    Octaword_fromText(&key, "dance_type");
    values->setNumber(key, self->dance);
    for (s32 i = 0; i < DANCE_COUNT; ++i) {
        makeNumberedKey(&key, "dance_poss", i);
        values->setNumber(key, shift(self, i * 4)->dances[0]);
    }
    Octaword_fromText(&key, "chip_count");
    values->setNumber(key, self->chips);
    Octaword_fromText(&key, "max_chip_count");
    values->setNumber(key, self->chipsMost);
    for (s32 i = 0; i < MONKEY_COUNT; ++i) {
        makeNumberedKey(&key, "capture_flag", i);
        values->setNumber(key, lowBit(shift(self, i)->captured[0]));
    }
    for (s32 i = 0; i < SHOP_ITEM_COUNT; ++i) {
        makeNumberedKey(&key, "shop_item", i);
        values->setNumber(key, lowBit(shift(self, i)->shopItems[0]));
    }
    s32 bytes = values->write(target);
    values->destruct();
    return bytes;
}

/* The reverse of PlayerStatus_write. The normal clothes are always there, whatever the save says. */
s32 PlayerStatus_read(PlayerStatus *self, const void *source)
{
    ValueTable table;
    ValueTable *values = &table;
    Name key;
    /* matching device: keeps the address of the table in a register all the time. */
    asm("" : "+r"(values));
    values->construct();
    s32 bytes = values->read(source);
    if (bytes >= 0) {
        Octaword_fromText(&key, "player_type");
        self->character = values->getNumber(key);
        Octaword_fromText(&key, "player_left");
        self->lives = values->getNumber(key);
        Octaword_fromText(&key, "player_life");
        BITS(self->energy) = values->getNumber(key);
        Octaword_fromText(&key, "player_costume");
        self->costume = values->getNumber(key);
        Octaword_fromText(&key, "player_energy");
        BITS(self->costumeEnergy) = values->getNumber(key);
        Octaword_fromText(&key, "player_energy_capacity");
        BITS(self->costumeEnergyMax) = values->getNumber(key);
        Octaword_fromText(&key, "costume_timer");
        BITS(self->costumeTime) = values->getNumber(key);
        Equipment *equipment;
        for (s32 i = 0; i < COSTUME_COUNT; ++i) {
            makeNumberedKey(&key, "costume_possess", i);
            equipment = equipmentOf(self);
            shift(i * 4, equipment)->costumes[0] = values->getNumber(key);
        }
        self->costumes[0] = POSSESS_OWNED;
        for (s32 i = 0; i < GADGET_COUNT; ++i) {
            makeNumberedKey(&key, "gmecha_possess", i);
            self->gadgets[i] = values->getNumber(key);
        }
        for (s32 i = 0; i < GADGET_BUTTON_COUNT; ++i) {
            makeNumberedKey(&key, "gmecha_assign", i);
            equipment->buttons[i] = values->getNumber(key);
        }
        Octaword_fromText(&key, "gmecha_currentkey");
        self->currentButton = values->getNumber(key);
        Octaword_fromText(&key, "ammo_type");
        self->pellet = values->getNumber(key);
        /* matching device: the lists behind the pellets are reached from the second field on. */
        PlayerStatus *fromLives;
        for (s32 i = 0; i < PELLET_KIND_COUNT; ++i) {
            makeNumberedKey(&key, "ammo_count", i);
            fromLives = (PlayerStatus *)&self->lives;
            shift(i * 4, fromLives)->pellets[-1] = values->getNumber(key);
        }
        for (s32 i = 0; i < PELLET_KIND_COUNT; ++i) {
            makeNumberedKey(&key, "ammo_max", i);
            self->pelletsMax[i] = values->getNumber(key);
        }
        Octaword_fromText(&key, "rccar_type");
        self->car = values->getNumber(key);
        for (s32 i = 0; i < RC_CAR_COUNT; ++i) {
            makeNumberedKey(&key, "rccar_poss", i);
            self->cars[i] = values->getNumber(key);
        }
        Octaword_fromText(&key, "dance_type");
        self->dance = values->getNumber(key);
        for (s32 i = 0; i < DANCE_COUNT; ++i) {
            makeNumberedKey(&key, "dance_poss", i);
            fromLives->dances[i - 1] = values->getNumber(key);
        }
        Octaword_fromText(&key, "chip_count");
        self->chips = values->getNumber(key);
        Octaword_fromText(&key, "max_chip_count");
        self->chipsMost = values->getNumber(key);
        for (s32 i = 0; i < MONKEY_COUNT; ++i) {
            makeNumberedKey(&key, "capture_flag", i);
            shift(i, self)->captured[0] = values->getNumber(key);
        }
        for (s32 i = 0; i < SHOP_ITEM_COUNT; ++i) {
            makeNumberedKey(&key, "shop_item", i);
            shift(i, self)->shopItems[0] = values->getNumber(key);
        }
    }
    values->destruct();
    return bytes;
}

void playStatus_init()
{
    playStatus_setDefaultOptions();
}

/* At the start of the program, and when the player wants the options as they were. */
void playStatus_setDefaultOptions()
{
    Name key, second;
    ValueTable *values = getGameValues();
    Octaword_fromText(&key, "ruby_flag");
    setFlag(values, key, 1);
    Octaword_fromText(&key, "subtitle_flag");
#ifdef VERSION_SCPS_15096
    setFlag(values, key, 1);
#else
    /* matching device: the flag is turned around as a whole word. */
    u32 withoutSubtitles = language_isEuropean;
    asm("" : "+r"(withoutSubtitles));
    values->setNumber(key, (withoutSubtitles ^ 1) & 1);
#endif
    Octaword_fromText(&key, "vibration_flag");
    setFlag(values, key, 1);
    Octaword_fromText(&key, "quick_costume_flag");
    setFlag(values, key, 0);
    Octaword_fromText(&key, "quick_mecha_flag");
    values->setNumber(key, 1);
    Octaword_fromText(&key, "sound_output_method");
    Octaword_fromText(&second, "stereo");
    values->setName(key, second);
    Octaword_fromText(&second, "bgm_volume");
    values->setNumber(second, bitsOf(0.7f));
    Octaword_fromText(&second, "se_volume");
    values->setNumber(second, bitsOf(0.7f));
    Octaword_fromText(&second, "listen_point");
    Octaword_fromText(&key, "camera");
    values->setName(second, key);
    Octaword_fromText(&second, "reverse_vaxis_flag");
    setFlag(values, second, 0);
    Octaword_fromText(&second, "wide_screen_flag");
    setFlag(values, second, 0);
    Octaword_fromText(&second, "screen_displace");
    key.lo = splat(0.0f);
    key.hi = 0;
    values->setName(second, key);
    Octaword_fromText(&second, "screen_brightness");
    values->setNumber(second, bitsOf(1.0f));
}

/* Everything as in a new game, except the options and getGlobalValues. Also before a saved game or a demonstration is
 * loaded. "zero" is the progress before the first stage. */
void playStatus_resetGame()
{
    GameOptions options;
    Name key, second;
    ValueTable *values = getGameValues();
    PlayerStatus_reset(&playerStatus);
    GameOptions_construct(&options, values);
    values->clear();
    STORE_FIRST_OPTIONS(values, options, key);
    Octaword_fromText(&key, "screen_displace");
    second.hi = 0;
    second.lo = options.screenOffset;
    values->setName(key, second);
    Octaword_fromText(&second, "screen_brightness");
    s32 brightness = options.brightness;
    values->setNumber(second, brightness);
    getStageValues()->clear();
    clearAreaValues(getAreaValuesList());

    Octaword_fromText(&second, "stage_progress");
    static const NameConstant zero = {"zero"};
    key = zero.name;
    values->setName(second, key);
    Octaword_fromText(&second, "quick_costume_type");
    values->setNumber(second, 1);
    ValueTable *global = getGlobalValues();
    Octaword_fromText(&second, "game_initialized");
    global->setNumber(second, 1);
}

/* A stage in the usual mode keeps no loadout. */
static inline LoadoutBackup *createLoadoutBackup(s32 mode, PlayerStatus *status, const Name *area)
{
    if (mode == GAME_MODE_NORMAL)
        return 0;
    LoadoutBackup *backup = (LoadoutBackup *)operator new(sizeof(LoadoutBackup));
    LoadoutBackup_construct(backup, mode, status, area);
    return backup;
}

/* The player comes into a stage through this area (not through a door from one area to the next: that is
 * playStatus_enterArea). A change of clothes ends and its energy is given back; for the tutorials, the time attack and the
 * films the player gets other equipment. */
void playStatus_beginStage(const Name *area, s32 mode)
{
    StageBackups *backups = getStageBackups();
    PlayerStatus *status = &playerStatus;
    getStageValues()->clear();
    ValueTable *values = getStageValues();
    values->setNumber(Key("game_mode"), mode);
    clearAreaValues(getAreaValuesList());
    playStatus_enterArea(area);

    if (status->costumeTime != 0.0f)
        PlayerStatus_addCostumeEnergy(status, 100.0f);
    status->costumeTime = 0.0f;
    status->costume = 0;

    values = getStageValues();
    values->setNumber(Key("drop_net_monkey"), -1);
    values = getStageValues();
    values->setNumber(Key("drop_clb_monkey"), -1);
    values = getStageValues();
    values->setNumber(Key("pl_parry_interval"), 2);

    delete backups->status;
    backups->status = new PlayStatusBackup;
    LoadoutBackup *&loadout = backups->loadout;
    loadout = createLoadoutBackup(mode, status, area);
    if (mode == GAME_MODE_FILM)
        gameValues_keepForFilm(getGameValues());
}

/* playStatus_endStage is in src/game/game/play_status/playStatus_endStage.cpp. */

/* The player gives up a stage and begins it again: everything is as when they came in, except the options. */
void playStatus_restoreStageStart()
{
    GameOptions options;
    Name key, value;
    GameOptions_construct(&options, getGameValues());
    getStageBackups()->status->_restore(false);
    ValueTable *values = getGameValues();
    STORE_FIRST_OPTIONS(values, options, key);
    Octaword_fromText(&key, "screen_displace");
    value.hi = 0;
    value.lo = options.screenOffset;
    values->setName(key, value);
    Octaword_fromText(&value, "screen_brightness");
    values->setNumber(value, options.brightness);
}

/* The player comes into an area: from now on getAreaValues is the table of this area. "enter_<area>" stays in the save, so
 * that the game knows where the player has been. */
void playStatus_enterArea(const Name *area)
{
    char text[32];
    Name key;
    sprintf(text, "enter_%s", (const char *)area);
    ValueTable *values = getGameValues();
    Octaword_fromText(&key, text);
    values->setNumber(key, 1);
    /* matching device: getAreaValuesList with two stores the other way round. */
    if (!areaValuesListReady) {
        AreaValues *none;
        areaValuesList.current = 0;
        none = 0;
        fill_AreaValues(areaValuesList.areas, areaValuesList.areas + 16, none);
        areaValuesListReady = 1;
    }
    AreaValuesList_select(&areaValuesList, area);
}

void playStatus_destructGlobalValues();
void playStatus_destructGameValues();
void playStatus_destructStageValues();

ValueTable *getGlobalValues()
{
    if (!globalValuesReady) {
        globalValues.construct();
        globalValuesReady = 1;
        atexit(playStatus_destructGlobalValues);
    }
    return &globalValues;
}

ValueTable *getGameValues()
{
    if (!gameValuesReady) {
        gameValues.construct();
        gameValuesReady = 1;
        atexit(playStatus_destructGameValues);
    }
    return &gameValues;
}

ValueTable *getStageValues()
{
    if (!stageValuesReady) {
        stageValues.construct();
        stageValuesReady = 1;
        atexit(playStatus_destructStageValues);
    }
    return &stageValues;
}

/* 0 before the first area. */
ValueTable *getAreaValues()
{
    return &getAreaValuesList()->current->values;
}

}

inline GZDeflator::GZDeflator(const void *source, u32 size, s32 level) { GZDeflator_construct(this, source, size, level); }
inline GZDeflator::~GZDeflator() { GZDeflator_destruct(this); }

enum { WORK_BYTES = 0x10000 };      /* room for all that is saved, before it is packed */

PlayStatusBackup::PlayStatusBackup()
{
    ValueTable *values = getGameValues();
    char *work = (char *)MemoryManager_allocate(WORK_BYTES, "PlayStatusBackup", "PlayStatusBackup::PlayStatusBackup()");
    s32 used = values->write(work);
    used += PlayerStatus_write(&playerStatus, work + used);
    GZDeflator packed(work, used, 6);
    MemoryManager_free(work);
    size = packed.size;
    data = new char[size];
    __builtin_memcpy(data, packed.data, size);
}

PlayStatusBackup::~PlayStatusBackup() { delete[] data; }

void PlayStatusBackup::_restore(bool valuesOnly)
{
    PlayerStatus *status = &playerStatus;
    ValueTable *values = getGameValues();
    char *work = (char *)MemoryManager_allocate(WORK_BYTES, "PlayStatusBackup", "void PlayStatusBackup::_restore(bool)");
    gzinf_unpack(data, size, work, WORK_BYTES);
    values->clear();
    s32 used = values->read(work);
    if (!valuesOnly) {
        PlayerStatus_reset(status);
        PlayerStatus_read(status, work + used);
    }
    MemoryManager_free(work);
}

extern "C" {

void OptionsKeeper_construct_base(OptionsKeeper *self)
{
    GameOptions *options = (GameOptions *)operator new(sizeof(GameOptions));
    GameOptions_construct(options, getGameValues());
    self->options = options;
}

void OptionsKeeper_construct(OptionsKeeper *self)
{
    GameOptions *options = (GameOptions *)operator new(sizeof(GameOptions));
    GameOptions_construct(options, getGameValues());
    self->options = options;
}

void OptionsKeeper_destruct_base(OptionsKeeper *self)
{
    delete self->options;
}

void OptionsKeeper_destruct(OptionsKeeper *self)
{
    delete self->options;
}

void OptionsKeeper_restore(OptionsKeeper *self)
{
    Name key, value;
    const GameOptions &options = *self->options;
    ValueTable *values = getGameValues();
    STORE_FIRST_OPTIONS(values, options, key);
    Octaword_fromText(&key, "screen_displace");
    value.lo = options.screenOffset;
    value.hi = 0;
    values->setName(key, value);
    Octaword_fromText(&value, "screen_brightness");
    values->setNumber(value, options.brightness);
}

/* The initialiser of this file, as the compiler makes it: makes the only PlayerStatus before main. */
void playStatus_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0)
        PlayerStatus_construct(&playerStatus);
}

/* At the end of the program. */
void playStatus_destructGlobalValues()
{
    globalValues.destruct();
}

void playStatus_destructGameValues()
{
    gameValues.destruct();
}

void playStatus_destructStageValues()
{
    stageValues.destruct();
}

void playStatus_runInitStatics()
{
    playStatus_initStatics(1, 0xFFFF);
}

/* What the original had inside the classes. */

void fill_AreaValues(AreaValues **first, AreaValues **last, AreaValues *const &value)
{
    for (; first != last; ++first)
        *first = value;
}

void fill_PossessState(PossessState *first, PossessState *last, const PossessState &value)
{
    for (; first != last; ++first)
        *first = value;
}

void fill_s32(s32 *first, s32 *last, const s32 &value)
{
    for (; first != last; ++first)
        *first = value;
}

void fill_flags(u8 *first, u8 *last, const u8 &value)
{
    for (; first != last; ++first)
        *first = value;
}

/* The tutorials take away the equipment, the time attack and the films the chips and the caught monkeys. */
void LoadoutBackup_construct(LoadoutBackup *self, s32 mode, PlayerStatus *status, const Name *area)
{
    s32 i;

    self->captured = 0;
    i = 0;
    self->mode = mode;
    self->energy = status->energy;
    self->costumeEnergy = status->costumeEnergy;
    do {
        s32 offset = i * 4;
        PlayerStatus *shifted = (PlayerStatus *)((u8 *)status + offset);
        i++;
        ((LoadoutBackup *)((u8 *)self + offset))->pellets[0] = shifted->pellets[0];
    } while (i < PELLET_KIND_COUNT);

    s32 isTutorial = (u32)(self->mode - GAME_MODE_FIRST_TUTORIAL) < 2;
    /* matching device: the answer is kept as a byte. */
    asm("" : "+r"(isTutorial));
    if ((u8)isTutorial) {
        LoadoutBackup_saveEquipment(self, status);
        PlayerStatus_equipForTutorial(status, area);
        return;
    }

    /* matching device: the address of the copy stays in t3 through the loop. */
    register u8 *captured asm("t3") = new u8[MONKEY_COUNT];
    self->captured = captured;
    i = 0;
    self->chips = status->chips;
    do {
        u8 *entry = captured + i;
        u8 flag = ((PlayerStatus *)(i + (u32)status))->captured[0];
        i++;
        *entry = flag;
    } while (i < MONKEY_COUNT);
    for (i = 0; i < MONKEY_COUNT; ++i)
        ((PlayerStatus *)(i + (u32)status))->captured[0] = 0;
    PlayerStatus_setChips(status, 0);
    PlayerStatus_addEnergy(status, 100.0f);
    if (mode == GAME_MODE_TIME_ATTACK) {
        PlayerStatus_setPellets(status, 1, 9);
        PlayerStatus_setPellets(status, 2, 9);
    }
    PlayerStatus_addCostumeEnergy(status, status->costumeEnergyMax);
}

void LoadoutBackup_saveEquipment(LoadoutBackup *self, PlayerStatus *status)
{
    Equipment *equipment;
    for (s32 i = 0; i < COSTUME_COUNT; ++i) {
        equipment = equipmentOf(status);
        self->costumes[i] = equipment->costumes[i];
    }
    for (s32 i = 0; i < GADGET_BUTTON_COUNT; ++i)
        self->buttons[i] = equipment->buttons[i];
    self->currentButton = status->currentButton;
}

void LoadoutBackup_restoreEquipment(const LoadoutBackup *self, PlayerStatus *status)
{
    Equipment *equipment;
    for (s32 i = 0; i < COSTUME_COUNT; ++i) {
        equipment = equipmentOf(status);
        equipment->costumes[i] = self->costumes[i];
    }
    for (s32 i = 0; i < GADGET_BUTTON_COUNT; ++i)
        equipment->buttons[i] = self->buttons[i];
    status->currentButton = self->currentButton;
}

void LoadoutBackup_restoreCaptures(const LoadoutBackup *self, PlayerStatus *status)
{
    PlayerStatus_setChips(status, self->chips);
    for (s32 i = 0; i < MONKEY_COUNT; ++i) {
        if (self->captured[i])
            status->captured[i] = 1;
        else
            status->captured[i] = 0;
    }
}

void GameOptions_construct(GameOptions *self, ValueTable *values)
{
    Name key, second;
    Octaword_fromText(&key, "ruby_flag");
    self->ruby = values->getNumber(key);
    Octaword_fromText(&key, "subtitle_flag");
    self->subtitles = values->getNumber(key);
    Octaword_fromText(&key, "vibration_flag");
    self->vibration = values->getNumber(key);
    Octaword_fromText(&key, "quick_costume_flag");
    self->quickCostume = values->getNumber(key);
    Octaword_fromText(&key, "quick_mecha_flag");
    self->quickGadget = values->getNumber(key);
    Octaword_fromText(&second, "sound_output_method");
    ValueTable_getNameTo(&key, values, second);
    self->soundOutput = key;
    Octaword_fromText(&second, "bgm_volume");
    self->musicVolume = values->getNumber(second);
    Octaword_fromText(&second, "se_volume");
    self->effectsVolume = values->getNumber(second);
    Octaword_fromText(&key, "listen_point");
    ValueTable_getNameTo(&second, values, key);
    self->listenPoint = second;
    Octaword_fromText(&second, "reverse_vaxis_flag");
    self->reverseVertical = values->getNumber(second);
    Octaword_fromText(&second, "wide_screen_flag");
    self->wideScreen = values->getNumber(second);
    Octaword_fromText(&second, "screen_displace");
    ValueTable_getNameTo(&key, values, second);
    self->screenOffset = key.lo;
    Octaword_fromText(&second, "screen_brightness");
    self->brightness = values->getNumber(second);
}

void AreaValues_destruct(AreaValues *self)
{
    self->values.destruct();
    /* matching device: keeps the call from becoming a jump, as for a member that the compiler destructs. */
    asm("");
}

/* Finds the table of an area or makes it, and makes it the current one. */
void AreaValuesList_select(AreaValuesList *self, const Name *area)
{
    for (AreaValues **slot = self->areas;;) {
        AreaValues *entry = *slot;
        if (!entry) {
            AreaValues *made = (AreaValues *)_Znwj(sizeof(AreaValues));
            made->values.construct();
            *slot = made;
            *(s128 *)&made->area.lo = *(const s128 *)&area->lo;
            self->current = made;
            *(s128 *)&made->area.hi = *(const s128 *)&area->hi;
            return;
        }
        /* matching device: the answer is a byte. */
        s32 same = 0 & 0xFF;
        if (sameName(entry->area.lo, area->lo))
            same = (sameName(entry->area.hi, area->hi) != 0) & 0xFF;
        ++slot;
        if ((u8)same) {
            self->current = entry;
            return;
        }
    }
}

/* A film is made in the stage: the table begins empty, so that the stage is as on the first visit. Only the options, how far
 * the game has come and the secret monkeys stay. playStatus_endStage brings back the rest. */
void gameValues_keepForFilm(ValueTable *values)
{
    GameOptions options;
    Name progress, key;
    char secretMonkeys[8][32];
    u8 found[8];
    Name value;

    GameOptions_construct(&options, values);
    Octaword_fromText(&key, "stage_progress");
    ValueTable_getNameTo(&progress, values, key);
    Octaword_fromText(&key, "quick_costume_type");
    s32 quickCostume = values->getNumber(key);
    for (s32 i = 0; i < 8; i++) {
        snprintf(secretMonkeys[i], 32, "secret_monkey_%d", i);
        Octaword_fromText(&key, secretMonkeys[i]);
        found[i] = values->getNumber(key);
    }
    values->clear();

    STORE_FIRST_OPTIONS(values, options, key);
    Octaword_fromText(&key, "screen_displace");
    value.hi = 0;
    value.lo = options.screenOffset;
    values->setName(key, value);
    Octaword_fromText(&value, "screen_brightness");
    values->setNumber(value, options.brightness);
    static const NameConstant progressKey = {"stage_progress"};
    static const NameConstant quickCostumeKey = {"quick_costume_type"};
    value = progressKey.name;
    values->setName(value, progress);
    value = quickCostumeKey.name;
    values->setNumber(value, quickCostume);
    for (s32 i = 0; i < 8; i++) {
        Octaword_fromText(&value, secretMonkeys[i]);
        values->setNumber(value, lowBit(found[i]));
    }
}

/* The name of the value "conte_<stage>" that is set, or the empty name. Within the table of a film stage only one can be:
 * that of the film which has just been made with success (conte: the plan of a film). */
Name *findSuccessfulFilm(Name *out, ValueTable *values)
{
    char text[32];
    Name key;

    for (s32 i = 0; i < worldInfo_stageCount; ++i) {
        snprintf(text, sizeof(text), "conte_%s", (const char *)&worldInfo_stages[i]);
        Octaword_fromText(&key, text);
        if ((u8)values->getNumber(key)) {
            *out = key;
            return out;
        }
    }
    out->lo = 0;
    out->hi = 0;
    return out;
}

/* matching device: each byte is compared with the zero register. */
static inline s128 zeroBytes(s128 value)
{
    s128 mask;
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(value));
    return mask;
}

/* Whether the first half of a name begins with the letters of the pattern: only bytes that are set in it are compared. */
static inline s32 beginsWith(s128 name, s128 pattern)
{
    s128 kept = (s128)__builtin_mips5900_pand((m2c_ee_v2di)name, (m2c_ee_v2di)zeroBytes(zeroBytes(pattern)));
    s128 mask;
    s32 result;
    /* matching device: as asm, the comparison leaves room for the two stores of the copy of the pattern. */
    asm("pceqw %0,%1,%2" : "=r"(mask) : "r"(kept), "r"(pattern));
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool matches(const Name &name, const Name &pattern)
{
    return beginsWith(name.lo, pattern.lo) && simd_matchesPattern(name.hi, pattern.hi);
}

/* Compares a name with a constant, which is copied to the stack for it and not read again. */
static inline bool isSame(const Name &name, const Name &constant, Name &copy)
{
    s128 lo = constant.lo, hi = constant.hi;
    /* matching device: a volatile store waits for the load of the second half. */
    *(volatile s128 *)&copy.lo = lo;
    s32 same = sameNameAsm2(name.lo, lo);
    /* matching device: the second half is stored behind the first one and the test. */
    asm("" : "+r"(hi) : "m"(copy.lo), "r"(same));
    copy.hi = hi;
    return same && sameNameAsm2(name.hi, hi);
}

/* The equipment of a tutorial, by the name of its area:
 *   tg_...   only the gadget that it is about, on the second button
 *   tb_kni   the first costume, which the player does not wear yet: no energy for it, and only the Monkey Net
 *   others   (tb_...) the player wears the costume already, with 10 seconds left */
void PlayerStatus_equipForTutorial(PlayerStatus *self, const Name *area)
{
    const AreaInfo *info = findArea(area);
    static const NameConstant gadgetTutorials = {"tg_"};
    static const NameConstant knightTutorial = {"tb_kni"};
    Name pattern = gadgetTutorials.name;
    if (matches(*area, pattern)) {
        self->buttons[3] = 0;
        self->buttons[1] = AreaInfo_getTutorialGadget(info);
        self->buttons[2] = 0;
        self->buttons[0] = 0;
    } else {
        Name copy;
        if (isSame(*area, knightTutorial.name, copy)) {
            /* matching device: a loop with goto keeps the address and the constant inside the loop. */
            s32 i = 0;
        next:
            ((PlayerStatus *)((u8 *)self + (i << 2)))->costumes[0] = POSSESS_NOT_YET;
            i++;
            if (i < COSTUME_COUNT)
                goto next;
            BITS(self->costumeEnergy) = 0;
            self->costumes[1] = POSSESS_OWNED;
            self->buttons[1] = 2;
            self->buttons[3] = 0;
            self->buttons[2] = 0;
            self->buttons[0] = 0;
        } else {
            self->costume = AreaInfo_getTutorialCostume(info);
            self->costumeTime = 10.0f;
        }
    }
    self->currentButton = 1;
    PlayerStatus_setPellets(self, 1, 9);
    PlayerStatus_setPellets(self, 2, 9);
}
}
