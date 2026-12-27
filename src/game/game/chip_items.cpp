/*
 * The small items that lie in a stage, their manager, and the signs that float up where one was taken. The header says how they
 * work.
 */
#include "game/game/chip_items.h"
#include "game/entity/parts.h"
#include "game/game/line_hit.h"
#include "game/game/play_status.h"
#include "game/game/player_status.h"
#include "game/game/vector_math.h"
#include "game/screen/sprite_layer.h"
#include "name_compare.h"

typedef simd::Octaword Name;

/* Names as constants: a long one of 32 letters and a short one of 16. */
union NameConstant {
    char text[32];
    Name name;
};
union ShortNameConstant {
    char text[16];
    u128 name;
};
#define CONSTANT(text) (*({ static const NameConstant constant = {text}; &constant.name; }))
#define SHORT_CONSTANT(text) (*({ static const ShortNameConstant constant = {text}; &constant.name; }))

enum {
    SIGN_LAYER = 20,                /* the sprite layer of the signs */
    DROPPED_MAX = 32,               /* so many dropped items at the same time */
    SIGN_FRAMES = 64
};

static const f32 DROPPED_SECONDS = 7.0f;
static const f32 COMBO_SECONDS = 2.0f;

/* One color of the shine. */
struct ShineKey {
    simd::Vector color;
    s32 frames;                     /* -1: the last one */
};

/* What this file knows of a model. */
struct ItemModel {
    u8 unknown_00[0x20];
    u64 flags;                      /* 0x20 */
    u8 unknown_28[8];
    u8 visible;                     /* 0x30 */
};

struct Place {
    u128 row[4];
};

/* A place in the stage that carries a name: "item" or "after_generate" for the items. */
struct Placeholder {
    simd::Octaword name;            /* here also the key of the area value that tells that it was taken */
    simd::Vector position;          /* 0x20 */
    u8 unknown_30[0x54 - 0x30];
    s32 enabled;                    /* 0x54 */
    s32 unknown_58;
    const simd::Octaword *text;     /* 0x5C: the kind, for example "chip5" */
};

/* matching device: a vector that is handed back in a register, though as a class. */
struct Quad { u128 quad; };

/* PlaceholderTable_visit shows it each placeholder of a list. */
struct PlaceholderVisitor {
    virtual void visit(Placeholder *placeholder) = 0;
    virtual ~PlaceholderVisitor() {}
};

/* Makes an item for each placeholder that is meant for one. */
struct ChipPlacer : PlaceholderVisitor {
    bool fromStart;                 /* the placeholders "item"; otherwise "after_generate" */

    ChipPlacer(bool fromStart) : fromStart(fromStart) {}
    virtual void visit(Placeholder *placeholder);
};

struct CameraContext;
struct Camera;
struct DrawState { u8 unknown_00[0x28]; CameraContext *context; };
struct View { s32 unknown_00, camera; };

/* The energy for the costumes, as the display knows it. */
struct CostumeGauge { u8 unknown_00[8]; f32 value, limit; };

/* What FoundObjects_constructInSphere finds. */
struct NearShape { Entity *object; s32 shape; };
struct NearShapes { NearShape *shapes; s32 count; };

extern "C" {
extern u8 gameRandom[];             /* the random numbers */
extern f32 game_pictureTime;              /* seconds per frame */
extern s32 D_0064991C;              /* 0: the energy for costumes is not shown */
extern DrawState *renderContexts;
extern View *D_0064943C;
extern s32 pictureHeight;              /* lines of the picture */

extern u8 chipTimeRuns;
extern s32 chipTickPhase;           /* 0 or 1 in turn, so that not all items blink at the same time */
extern s32 chipNumberTexture, energySignTexture;
extern f32 chipModelHeights[CHIP_KIND_COUNT];
extern ShineKey chipShine[4];

void *MemoryManager_allocate(u32 size, const char *name, const char *function) throw();
void MemoryManager_free(void *memory) throw();
simd::Octaword Octaword_fromText(const char *) throw();
s32 Random_int(void *random, s32 low, s32 high);     /* low to high - 1 */
f32 Random_float(void *random, f32 low, f32 high);
s128 randomDirectionInSpace();               /* a random direction, 1 long */

void profiler_beginSection(const char *name, u32 color);        /* measures the time, together with the next one */
void profiler_endSection(const char *name);
void SoundLimiter_construct(void *) throw(); /* the constructor of SoundQueue */
void SoundLimiter_update(SoundQueue *);   /* once per frame */
void SoundLimiter_play(SoundQueue *, const simd::Octaword &sound);
s32 sound_play(const simd::Octaword &sound);         /* plays a sound */
void effects_playAt(s32 *handle, const simd::Octaword &effect, u128 position);

void PlaceholderTable_visit(void *placeholders, PlaceholderVisitor *visitor);
void ZoneTracker_setScene(void *cellSearch, void *group) throw();
s32 ZoneTracker_update(void *cellSearch, u128 position);     /* the part of the area in which the position is */

/* models */
void *getSceneManager() throw();
void *SceneManager_find(void *, const simd::Octaword *) throw();
ItemModel *Scene_createModel(void *group, const simd::Octaword &name, const struct Placement &place, s32);
void Scene_deleteModel(void *group, ItemModel *model) throw();
void Model_setLevelRange(ItemModel *model, s32, f32, f32);
void Model_setMatrix(ItemModel *model, const Place *place);
void boss_ColorFlash_start(ModelShine *, const ShineKey *keys, f32, f32);   /* begins */
void boss_ColorFlash_update(ModelShine *);   /* one frame on */
void boss_ColorFlash_stop(ModelShine *) throw();       /* ends */
void boss_ColorFlash_apply(ModelShine *);   /* colors the model */

/* shapes, ground, camera */
void FoundObjects_constructInSphere(NearShapes *, u128 position, f32 radius, void *, u8);
void EntityHitList_destruct(NearShapes *);   /* the destructor */
void collision_addSphere(s32, u128 position, f32 radius, Entity *object, s32 shape);
bool shadow_getPlaceBelow(u128 position, void *place, f32 *opacity, f32 depth);     /* where a shadow falls */
void shadow_addAt(const Place *place, f32 size, f32 opacity);             /* draws it there */
void shadow_addBelow(u128 position, s32, f32 size, f32 depth);                /* searches and draws */
s32 SceneCamera_isVisible(View *, u128 sphere, f32 *distance);  /* is it in the picture? */
CostumeGauge *statusValues_get();
s32 pauseMenu_isOpen();
s32 costumeMenu_isOpen();
s32 RenderContext_setCamera(CameraContext *, s32);
Camera *RenderContext_getCamera(CameraContext *);
const struct FloatMatrix *I3dPreparedCamera_getWorldToView(Camera *);
const struct FloatMatrix *I3dPreparedCamera_getViewToClip(Camera *);
const struct FloatMatrix *I3dPreparedCamera_getClipToScreen(Camera *);

/* matrices */
void Matrix_construct(void *);         /* the constructor */
void *Matrix_multiply(void *result, const void *a, const void *b);
Place *Matrix_fromQuaternion(Place *, u128 quaternion);
Place *matrix_setScaling(Place *, u128 scale);
u128 simd_withW(u128 v, f32 w);
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);

/* this file */
void chipItems_initStatics(s32 init, s32 priority);
void chipItems_runInitStatics();
void ChipItem_begin(ChipItem *self, const simd::Octaword *takenKey, u128 position, s32 kind);
void ChipItem_throw(ChipItem *self, s32 how, s128 position, s128 direction, s32 kind, s32 dropper, f32 untouchable);
void ChipItem_showCombo(ChipItem *self, s32 combo, s32 unused, f32 seconds);
void ChipItem_makeModel(ChipItem *self, u32 kind);
void ChipItem_enterShape(ChipItem *self, Entity *manager, s32 number);
void ChipItem_draw(ChipItem *self);
void ChipItem_drag(ChipItem *self);
s32 ChipItem_update(ChipItem *self);
void ChipItem_updateShaking(ChipItem *self, GeniePart *genie);
s32 ChipItem_take(ChipItem *self, Entity *taker);
void ChipItem_upgrade(ChipItem *self);
void ChipItem_fly(ChipItem *self);

ChipItem *ChipItemManager_getFree(ChipItemManagerEntity *self);
void ChipItemManager_drop(ChipItemManagerEntity *self, s32 how, u128 position, u128 direction, s32 kind, s32 count, s32 dropper,
                          f32 untouchable);
s32 ChipItemManager_getKind(ChipItemManagerEntity *self, Entity *manager, u32 number);
struct Quad ChipItemManager_getPosition(ChipItemManagerEntity *self, u32 number);
void ChipItemManager_restartTimes(ChipItemManagerEntity *self);
s32 ChipItemManager_countDropped(ChipItemManagerEntity *self);
void ChipItemManager_updateChipCombo(ChipItemManagerEntity *self);
void ChipItemManager_updateEnergyCombo(ChipItemManagerEntity *self);
void ChipItemManager_countChip(ChipItemManagerEntity *self);
void ChipItemManager_countEnergy(ChipItemManagerEntity *self);

void ChipSigns_update(ChipSigns *self);
void ChipSigns_draw(ChipSigns *self);
void ChipSign_draw(ChipSign *self);
void drawChipNumber(ChipSign *, f32 x, f32 y, f32 moveX, f32 moveY, f32 width, f32 height, f32 red, f32 shade, s32 column, s32 row);
void drawEnergySign(ChipSign *, f32 x, f32 y, f32 moveX, f32 moveY, f32 width, f32 height, f32 red, f32 shade, s32 lower);
}

/* ----------------------------------------------------------------------------------------------------------- small helpers */

static inline bool isChip(s32 kind) { return (u32)kind < CHIP_100; }
static inline bool isEnergy(s32 kind) { return (u32)(kind - CHIP_ENERGY) < 2; }

static inline Name toName(const char *text) { return Octaword_fromText(text); }

/* The item with this place in the list of used ones. */
static inline ChipItem &usedChip(ChipItemManagerEntity *self, s32 i) { return self->chips[self->used[i]]; }

static inline void removeModel(ChipItem *chip)
{
    if (chip->model)
        Scene_deleteModel(chip->group, chip->model);
}

static inline void endChip(ChipItem *chip)
{
    removeModel(chip);
    chip->model = 0;
    chip->shine.model = 0;
    boss_ColorFlash_stop(&chip->shine);
    chip->used = false;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec multiply(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }

static inline Vec yAxis()
{
    /* matching device: v starts unset; both VU0 instructions together write every lane. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    /* matching device: min.s */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    /* matching device: max.s */
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 absolute(f32 x)
{
    f32 r;
    /* matching device: abs.s as an asm, which shortens the path of the scheduler to what follows. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: the same calculations as in vector_math.h, but with 128-bit integers: the compiler then takes other registers. */
static inline s128 sum(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 difference(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 multiplied(s128 a, s128 b) { return (s128)__builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 scaled(s128 v, f32 s) { return (s128)__builtin_mips5900_vmulf(15, (Vec)v, s, (Vec)v); }
static inline f32 yOf(s128 v) { return getY((Vec)v); }


static inline Vec sumOfParts(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 product(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    d = sumOfParts(d);
    return getX(d);
}

static inline s128 normalized(s128 v)
{
    Vec d = sumOfParts((Vec)multiplied(v, v));
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return (s128)__builtin_mips5900_vmulf(15, (Vec)v, inverse, (Vec)v);
}

/* ------------------------------------------------------------------------------------------------- what other files call */

struct KindText { const char *text; s32 kind; };

s32 chipKind_fromText(const simd::Octaword *text)
{
    KindText texts[] = {
        { "chip1", CHIP_1 }, { "chip5", CHIP_5 }, { "chip10", CHIP_10 }, { "chip100", CHIP_100 },
        { "life", CHIP_LIFE }, { "life_full", CHIP_LIFE_FULL }, { "ammo_bomb", CHIP_AMMO_BOMB },
        { "ammo_homing", CHIP_AMMO_HOMING }, { "1up", CHIP_1UP }, { "energy", CHIP_ENERGY },
        { "energy_full", CHIP_ENERGY_FULL }, { 0, 0 }
    };
    const KindText *entry = texts;
    if (entry->text) {
        /* matching device: start the cursor after the check for an empty table. */
        asm("" : "+r"(entry));
        do {
            Name name = Octaword_fromText(entry->text);
            /* matching device: compare the low half in t7. */
            register u128 low asm("t7") = text->lo;
            s32 same = sameName(low, name.lo) && sameName(text->hi, name.hi);
            if ((u8)same)
                return entry->kind;
            ++entry;
        } while (entry->text);
    }
    return CHIP_1;
}

void chipItems_drop(s32 how, u128 position, u128 direction, s32 kind, s32 count, s32 dropper, f32 untouchable)
{
    ChipItemManager_drop(chipItemManager, how, position, direction, kind, count, dropper, untouchable);
}

s32 chipItems_getKind(Entity *manager, u32 number)
{
    return ChipItemManager_getKind(chipItemManager, manager, number);
}

u128 chipItems_getPosition(u32 number)
{
    u128 position = ChipItemManager_getPosition(chipItemManager, number).quad;
    /* matching device: something after the call, so that it does not become a jump. */
    asm volatile("");
    return position;
}

/* Puts one item that stays. Nobody calls it. */
void chipItems_put(u128 position, s32 kind)
{
    Name noKey;
    noKey.lo = 0;
    noKey.hi = 0;
    ChipItem *chip = ChipItemManager_getFree(chipItemManager);
    if (chip) {
        ChipItem_begin(chip, &noKey, position, kind);
        Vec up = yAxis();
        chip->timeLeft = 0.0f;
        chip->dropped = false;
        chip->flies = false;
        chip->unknown_12A = false;
        chip->velocity = (u128)0;
        chip->up = up;
        /* matching device: a volatile read loads the zero back from the field. */
        chip->turn = Random_float(gameRandom, *(volatile f32 *)&chip->timeLeft, 1.0f);
        chip->turnSpeed = Random_float(gameRandom, 0.5f, 1.0f);
    }
}

void createChipItemManager()
{
    new ChipItemManagerEntity;
}

void chipItems_placeItems(void *placeholders)
{
    ChipPlacer placer(true);
    PlaceholderTable_visit(placeholders, &placer);
}

void chipItems_placeGenerated(void *placeholders)
{
    ChipPlacer placer(false);
    PlaceholderTable_visit(placeholders, &placer);
}

void chipItems_removeAll()
{
    ChipItemManagerEntity *manager = chipItemManager;
    for (s32 i = 0; i < manager->usedCount; i++)
        endChip(&usedChip(manager, i));
    manager->usedCount = 0;
}

static inline void queueSound(ChipItemManagerEntity *manager, const char *sound)
{
    SoundLimiter_play(&manager->sounds, Octaword_fromText(sound));
}

void chipItems_playSound(const char *sound)
{
    queueSound(chipItemManager, sound);
}

void chipItems_setTimeRuns(s32 runs)
{
    chipTimeRuns = runs;
    if (chipItemManager)
        ChipItemManager_restartTimes(chipItemManager);
}

/* What the compiler makes for the table chipShine: it is filled when the program starts. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

static inline u128 makeColor(f32 red, f32 green, f32 blue, f32 alpha)
{
    u128 xy = m2c_ee_ppacw_bits(green, red);
    u128 zw = m2c_ee_ppacw_bits(alpha, blue);
    return m2c_ee_ppacw(zw, xy);
}

struct ShineColor {
    u128 quad;
    ShineColor() {}
    ShineColor(f32 red, f32 green, f32 blue, f32 alpha) { quad = makeColor(red, green, blue, alpha); }
};
struct ShineStart { ShineColor color; s32 frames; };

void chipItems_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        /* matching device: one expression, so that every entry keeps its own temporary. */
        new (&chipShine[0]) ShineStart((ShineStart){ ShineColor(0.5f, 0.3f, 0.5f, 0.5f), 2 }),
        new (&chipShine[1]) ShineStart((ShineStart){ ShineColor(1.0f, 1.0f, 1.0f, 1.0f), 4 }),
        new (&chipShine[2]) ShineStart((ShineStart){ ShineColor(1.0f, 1.0f, 1.0f, 0.5f), 9 }),
        new (&chipShine[3]) ShineStart((ShineStart){ ShineColor(1.0f, 1.0f, 1.0f, 0.0f), -1 });
    }
}

void chipItems_runInitStatics()
{
    chipItems_initStatics(1, 0xFFFF);
}

/* ---------------------------------------------------------------------------------------------------- the beginning of an item */

void ChipItem_begin(ChipItem *self, const simd::Octaword *takenKey, u128 position, s32 kind)
{
    self->firstKind = self->kind = kind;
    self->takenKey = *takenKey;
    self->used = true;
    self->delay = Random_int(gameRandom, 0, 8);
    self->life = 12;
    self->vanishFrames = 0;
    self->position = position;
    ChipItem_makeModel(self, kind);

    s32 offset = Random_int(gameRandom, 0, 8);
    f32 zero = 0.0f;
    f32 one = 1.0f;
    self->shaking = SHAKING_NONE;
    self->hasShadowPlace = false;
    self->visible = false;
    self->ticks = offset * 30 + chipTickPhase;
    chipTickPhase ^= 1;
    self->radius = 5.0f;
    /* matching device: keep the height in f0. */
    register f32 height asm("$f0") = chipModelHeights[kind];
    self->height = height;
    s128 scale = m2c_ee_vec4_bits(one, one, one, zero);
    self->opacity = one;
    /* matching device: split the uses of one, so its load is scheduled before the load of zero. */
    asm("" : "+f"(one) : "r"(scale));
    self->shadowSize = 3.0f;
    self->shade = one;
    self->scale = (u128)scale;
    self->comboTime = zero;
    self->jump = zero;
    self->jumpSpeed = zero;
    self->gravity = zero;
    self->shadowSearched = false;
    self->animates = false;
    self->animationFrame = 0;
    self->animationTime = zero;
    self->extraTurnSpeed = zero;
    self->untouchable = zero;
}

/* ------------------------------------------------------------------------------------------------------------ the manager */

inline SoundQueue::SoundQueue() { SoundLimiter_construct(this); }

static inline void clearChip(ChipItem &chip, void *group)
{
    chip.used = false;
    chip.group = group;
    ZoneTracker_setScene(chip.cellSearch, group);
}

/* The class is in a nameless namespace in the original. */
#define CONSTRUCTOR_NAME "<unnamed>::ChipItemManagerEntity::ChipItemManagerEntity()"

inline ChipItemManagerEntity::ChipItemManagerEntity()
    : Entity("ChipItemManager", sizeof(ChipItemManagerEntity), Octaword_fromText("ChipItemManager"), ENTITY_ITEM), chipCombo(0),
      chipComboTime(0), chipCount(0), energyCombo(0), energyComboTime(0), energyCount(0), usedCount(0)
{
    chipItemManager = this;
    Name name;
    name = CONSTANT("default");
    group = SceneManager_find(getSceneManager(), &name);
    /* The names of the memory: "items" and "care of the items". */
    chips = (ChipItem *)MemoryManager_allocate(CHIPS * sizeof(ChipItem), "アイテム", CONSTRUCTOR_NAME);
    used = (s16 *)MemoryManager_allocate(CHIPS * sizeof(s16), "アイテム管理", CONSTRUCTOR_NAME);
    for (s32 i = 0; i < CHIPS; i++)
        clearChip(chips[i], group);
    chipTimeRuns = true;
}

ChipItem *ChipItemManager_getFree(ChipItemManagerEntity *self)
{
    if (self->usedCount < ChipItemManagerEntity::CHIPS) {
        for (s32 i = 0; i < ChipItemManagerEntity::CHIPS; i++) {
            ChipItem *chip = &self->chips[i];
            if (!chip->used) {
                self->used[self->usedCount++] = i;
                return chip;
            }
        }
    }
    return 0;
}

void ChipItemManager_drop(ChipItemManagerEntity *self, s32 how, u128 position, u128 direction, s32 kind, s32 count, s32 dropper,
                          f32 untouchable)
{
    for (s32 i = 0; i < count; i++) {
        if (ChipItemManager_countDropped(self) >= DROPPED_MAX)
            break;
        ChipItem *chip = ChipItemManager_getFree(self);
        if (!chip)
            break;
        ChipItem_throw(chip, how, position, direction, kind, dropper, untouchable);
        if (self->chipCombo)
            ChipItem_showCombo(chip, self->chipCombo, 0, self->chipComboTime);
    }
}

s32 ChipItemManager_getKind(ChipItemManagerEntity *self, Entity *manager, u32 number)
{
    s32 kind = -1;
    if (manager == self && number < ChipItemManagerEntity::CHIPS) {
        ChipItem *chip = &((ChipItemManagerEntity *)manager)->chips[number];
        if (chip->used)
            kind = chip->kind;
    }
    return kind;
}

static inline u128 makeZero()
{
    s128 zw = m2c_ee_ppacw_bits(0, 0);
    s128 xy = m2c_ee_ppacw_bits(0, 0);
    u128 result;
    /* matching device: separate the zero pair and the packed vector. */
    asm("ppacw %0,%1,%2" : "=&r"(result) : "r"(zw), "r"(xy));
    return result;
}

Quad ChipItemManager_getPosition(ChipItemManagerEntity *self, u32 number)
{
    Quad result;
    /* matching device: keep the zero vector separate from the result. */
    register u128 zero asm("t5") = makeZero();
    asm("" : "+r"(zero));
    result.quad = zero;
    if (number < ChipItemManagerEntity::CHIPS) {
        ChipItem *chip = &self->chips[number];
        if (chip->used)
            result = *(Quad *)&chip->position;
    }
    return result;
}

void ChipItemManager_restartTimes(ChipItemManagerEntity *self)
{
    for (s32 i = 0; i < self->usedCount; i++) {
        ChipItem &chip = usedChip(self, i);
        if (chip.timeLeft != 0.0f)
            chip.timeLeft = DROPPED_SECONDS;
    }
}

/* ------------------------------------------------------------------------------------------- items of the placeholders */

static inline s128 zeroBytes(s128 v)
{
    s128 r;
    /* matching device: compare each byte directly with the zero register. */
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* Whether the name starts with the pattern: only the letters that the pattern has are compared. */
static inline s32 beginsWith(s128 name, s128 pattern)
{
    s128 mask = zeroBytes(zeroBytes(pattern));
    s128 value = (s128)__builtin_mips5900_pand((m2c_ee_v2di)name, (m2c_ee_v2di)mask);
    /* matching device: compare the words in the register of the pattern. */
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(value));
    s32 same;
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(pattern));
    return same;
}

void ChipPlacer::visit(Placeholder *placeholder)
{
    if (fromStart) {
        if (!beginsWith(placeholder->name.lo, SHORT_CONSTANT("item")))
            return;
    } else {
        if (!beginsWith(placeholder->name.lo, SHORT_CONSTANT("after_generate")))
            return;
    }
    /* These are taken only once. */
    if ((u8)getAreaValues()->getNumber(placeholder->name)) {
        s32 kind = chipKind_fromText(placeholder->text);
        if (kind == CHIP_1UP || kind == CHIP_LIFE_FULL || kind == CHIP_LIFE || kind == CHIP_100)
            return;
    }
    if (!placeholder->enabled)
        return;
    s32 kind = chipKind_fromText(placeholder->text);
    u128 position = placeholder->position;
    ChipItem *chip = ChipItemManager_getFree(chipItemManager);
    if (!chip)
        return;
    ChipItem_begin(chip, &placeholder->name, position, kind);
    chip->up = yAxis();
    chip->timeLeft = 0.0f;
    chip->dropped = false;
    chip->flies = false;
    chip->unknown_12A = false;
    chip->velocity = (u128)0;
    chip->turn = Random_float(gameRandom, 0.0f, 1.0f);
    chip->turnSpeed = Random_float(gameRandom, 0.5f, 1.0f);
}

inline ChipSigns::ChipSigns() throw()
{
    spriteLayers_create(SIGN_LAYER, 2, 64);
    chipNumberTexture = spriteLayers_addTexture(SIGN_LAYER, "ui_number");
    energySignTexture = spriteLayers_addTexture(SIGN_LAYER, "ui_cs_header");
}

/* Gives a chip the value that it has while the combo runs. */
void ChipItem_showCombo(ChipItem *self, s32 combo, s32 unused, f32 seconds)
{
    if (isChip(self->kind) && self->firstKind != CHIP_10) {
        switch (combo) {
        case 0:
            self->kind = self->firstKind;
            break;
        case 1:
            if (self->firstKind == CHIP_1)
                self->kind = CHIP_5;
            if (self->firstKind == CHIP_5)
                self->kind = CHIP_10;
            break;
        case 2:
            if (self->kind == CHIP_10)
                return;
            self->kind = CHIP_10;
            break;
        }
        removeModel(self);
        ChipItem_makeModel(self, self->kind);
        self->comboTime = seconds;
    }
}

/* ------------------------------------------------------------------------------------------------------------------ the model */

struct Placement {
    m2c_ee_v2di x, y, z;
    Vec position;
    Placement() {}
    Placement(const Placement &m) { x = m.x; y = m.y; z = m.z; position = m.position; }
};

/* matching device: the scratch matrix is a default argument, so its stack slot stays reserved
 * until the caller's expression ends. */
static inline Placement placeAt(Vec position, Placement m = Placement())
{
    Matrix_construct(&m);
    /* w starts unset; the two moves together write every lane. */
    Vec w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m2c_ee_v2di none = (m2c_ee_v2di)(s128)0;
    m2c_ee_v2di last = __builtin_mips5900_pcpyud(none, (m2c_ee_v2di)__builtin_mips5900_prot3w((m2c_ee_v4si)unit));
    m2c_ee_v2di y = __builtin_mips5900_pcpyud(last, none);
    m2c_ee_v4si x = __builtin_mips5900_prot3w((m2c_ee_v4si)y);
    m2c_ee_v4si z = __builtin_mips5900_prot3w(x);
    m.position = w;
    m.x = (m2c_ee_v2di)x;
    m.y = y;
    m.z = (m2c_ee_v2di)z;
    return Placement(m);
}

void ChipItem_makeModel(ChipItem *self, u32 kind)
{
    /* Pellets have no model. */
    const char *names[CHIP_KIND_COUNT] = {
        "itm_chip_x01", "itm_chip_x05", "itm_chip_x10", "itm_chip_x10", "itm_biscuit_normal", "itm_biscuit_large",
        0, 0, 0, "itm_1up_boy", "itm_energy_small", "itm_energy_big"
    };
    const char *name = names[kind];
    if (kind == CHIP_1UP && playerStatus.character)
        name = "itm_1up_girl";
    if (names[kind]) {
        self->shade = 1.0f;
        self->model = Scene_createModel(self->group, toName(name), placeAt(self->position), 0);
        self->model->flags = 0x100;
        Model_setLevelRange(self->model, 0, 0.0f, 1000.0f);
    } else {
        self->model = 0;
    }
    self->shine.model = self->model;
    boss_ColorFlash_stop(&self->shine);
}

/* ------------------------------------------------------------------------------------------------- the manager, every frame */

inline ChipItemManagerEntity::~ChipItemManagerEntity() throw()
{
    chipItemManager = 0;
    for (s32 i = 0; i < usedCount; i++)
        endChip(&usedChip(this, i));
    usedCount = 0;
    MemoryManager_free(used);
    MemoryManager_free(chips);
    spriteLayers_removeTextureAt(SIGN_LAYER, chipNumberTexture);
    spriteLayers_removeTextureAt(SIGN_LAYER, energySignTexture);
    spriteLayers_delete(SIGN_LAYER);
}

s32 ChipItemManager_countDropped(ChipItemManagerEntity *self)
{
    s32 count = 0;
    for (s32 i = 0; i < ChipItemManagerEntity::CHIPS; i++) {
        ChipItem *chip = &self->chips[i];
        if (chip->used && chip->dropped)
            count++;
    }
    return count;
}

void ChipItemManagerEntity::preDraw()
{
    profiler_beginSection("item update", 0x80FFFF00);
    for (s32 i = 0; i < usedCount; i++) {
        s32 number = used[i];
        ChipItem *chip = &chips[number];
        if (chip->cell)
            ChipItem_enterShape(chip, this, number);
        ChipItem_draw(chip);
    }
    ChipSigns_draw(&signs);
    SoundLimiter_update(&sounds);
    profiler_endSection("item update");
}

void ChipItemManagerEntity::interact()
{
    for (s32 i = 0; i < usedCount; i++)
        ChipItem_drag(&usedChip(this, i));
}

extern "C" Entity *getGenie();         /* the genie of the magician, or 0 */

void ChipItemManagerEntity::update()
{
    GeniePart *genie = 0;
    profiler_beginSection("item step", 0x80FFFF00);
    Entity *object = getGenie();
    if (object)
        genie = (GeniePart *)object->query(SHORT_CONSTANT("genie"));
    for (s32 i = 0; i < usedCount; i++)
        ChipItem_updateShaking(&usedChip(this, i), genie);
    for (s32 i = 0; i < usedCount;) {
        if (!ChipItem_update(&usedChip(this, i))) {
            endChip(&usedChip(this, i));
            /* The last one takes its place. */
            s32 last = usedCount - 1;
            if (i < last)
                used[i] = used[last];
            usedCount = last;
        } else {
            i++;
        }
    }
    ChipItemManager_updateChipCombo(this);
    ChipItemManager_updateEnergyCombo(this);
    ChipSigns_update(&signs);
    profiler_endSection("item step");
}

static inline void animate(ChipItem &chip)
{
    chip.animationFrame = 0;
    chip.animates = 1;
    chip.scale = simd_Vector_make(1.0f, 1.0f, 1.0f, 0.0f);
}

static inline void animateChips(ChipItemManagerEntity *self)
{
    for (s32 i = 0; i < self->usedCount; ++i) {
        ChipItem &chip = usedChip(self, i);
        if (isChip(chip.kind))
            animate(chip);
    }
}

static inline void animateEnergy(ChipItemManagerEntity *self)
{
    for (s32 i = 0; i < self->usedCount; ++i) {
        ChipItem &chip = usedChip(self, i);
        if (isEnergy(chip.kind))
            animate(chip);
    }
}

static inline void addSign(ChipItemManagerEntity *self, u128 position, s32 kind)
{
    ChipSigns *base = &self->signs;
    s32 i = ++self->signs.last & (CHIP_SIGN_COUNT - 1);
    /* matching device: step the pointer by whole signs so that the offset of the list stays in the addresses. */
    ChipSigns *slot = (ChipSigns *)((ChipSign *)base + i);
    slot->signs[0].position = position;
    slot->signs[0].kind = kind;
    slot->signs[0].framesLeft = SIGN_FRAMES;
}

/* shape is the number of the item. */
void ChipItemManagerEntity::onTouch(Entity *other, s32 otherShape, s32 shape, u128 point)
{
    ChipItem *chip = &chips[shape];
    bool aChip = isChip(chip->kind);
    bool someEnergy = isEnergy(chip->kind);
    if (ChipItem_take(chip, other))
        return;
    chip->vanishFrames = Random_int(gameRandom, 10, 17);
    chip->up = yAxis();
    chip->turnSpeed = 12.0f;
    chip->dropped = 0;
    chip->flies = 0;
    chip->velocity = simd_Vector_make(0.0f, 0.8f, 0.0f, 0.0f);
    if (aChip && other->kind == ENTITY_PLAYER) {
        ChipItemManager_countChip(this);
        animateChips(this);
        switch (chip->kind) {
        case CHIP_1:
            break;
        case CHIP_5:
            addSign(this, chip->position, chip->kind);
            break;
        case CHIP_10:
            addSign(this, chip->position, chip->kind);
            break;
        }
    }
    if (someEnergy && other->kind == ENTITY_PLAYER) {
        ChipItemManager_countEnergy(this);
        animateEnergy(this);
        if (D_0064991C) {
            CostumeGauge *gauge = statusValues_get();
            if (gauge->value <= gauge->limit || chip->kind == CHIP_ENERGY_FULL)
                addSign(this, chip->position, SIGN_ENERGY);
            else
                addSign(this, chip->position, SIGN_ENERGY_FULL);
        }
    }
}

/* ----------------------------------------------------------------------------------------------------------------- combos */

void ChipItemManager_updateChipCombo(ChipItemManagerEntity *self)
{
    s32 raised = 0;
    switch (self->chipCombo) {
    case 0:
        if (self->chipCount >= 5) {
            self->chipCombo = 1;
            raised = 1;
        }
        break;
    case 1:
        if (self->chipCount >= 10) {
            raised = 1;
            self->chipCombo = 2;
        }
        break;
    case 2:
        break;
    }

    f32 time = maximum(self->chipComboTime - game_pictureTime, 0.0f);
    self->chipComboTime = time;
    if (time <= 0.0f) {
        if (self->chipCombo)
            self->chipCombo = 0;
        self->chipCount = 0;
    }

    if (raised) {
        for (s32 i = 0; i < self->usedCount; i++) {
            ChipItem &chip = usedChip(self, i);
            if (isChip(chip.kind))
                ChipItem_upgrade(&chip);
        }
    }
}

void ChipItemManager_updateEnergyCombo(ChipItemManagerEntity *self)
{
    s32 raised = 0;
    if (self->energyCombo == 0) {
        if (self->energyCount >= 5) {
            self->energyCombo = 1;
            raised = 1;
        }
    }

    f32 time = maximum(self->energyComboTime - game_pictureTime, 0.0f);
    self->energyComboTime = time;
    if (time <= 0.0f) {
        self->energyCombo = 0;
        self->energyCount = 0;
    }

    if (raised) {
        for (s32 i = 0; i < self->usedCount; i++) {
            ChipItem &chip = usedChip(self, i);
            if (isEnergy(chip.kind))
                ChipItem_upgrade(&chip);
        }
    }
}

void ChipItemManager_countChip(ChipItemManagerEntity *self)
{
    s32 count = ++self->chipCount;
    if (count == 5 || count == 2) {
        Name name = Octaword_fromText("SysChipCombo");
        sound_play(name);
    }
    self->chipComboTime = COMBO_SECONDS;
    for (s32 i = 0; i < self->usedCount; i++) {
        ChipItem &chip = usedChip(self, i);
        if (isChip(chip.kind))
            chip.comboTime = COMBO_SECONDS;
    }
}

void ChipItemManager_countEnergy(ChipItemManagerEntity *self)
{
    s32 count = ++self->energyCount;
    if (count == 5) {
        Name name = Octaword_fromText("SysChipCombo");
        sound_play(name);
    }
    self->energyComboTime = COMBO_SECONDS;
    for (s32 i = 0; i < self->usedCount; i++) {
        ChipItem &chip = usedChip(self, i);
        if (isEnergy(chip.kind))
            chip.comboTime = COMBO_SECONDS;
    }
}

/* -------------------------------------------------------------------------------------------------- the signs, every frame */

void ChipSigns_update(ChipSigns *self)
{
    for (s32 i = 0; i < CHIP_SIGN_COUNT; i++) {
        /* matching device: the sum in this order; the offset of the list stays in the addresses, as in addSign. */
        ChipSigns *slot = (ChipSigns *)(i * sizeof(ChipSign) + (u32)self);
        if (slot->signs[0].kind >= 0) {
            if (--slot->signs[0].framesLeft == 0)
                slot->signs[0].kind = SIGN_NONE;
        }
    }
}

void ChipSigns_draw(ChipSigns *self)
{
    for (s32 i = 0; i < CHIP_SIGN_COUNT; i++) {
        if (self->signs[i].kind)
            ChipSign_draw(&self->signs[i]);
    }
}

/* --------------------------------------------------------------------------------------------------- an item, every frame */

static inline s128 axisQuaternion(s128 axis, f32 half)
{
    s128 v = scaled(axis, fastSin(half));
    return simd_withW(v, fastCos(half));
}

static inline Place quaternionMatrix(s128 q)
{
    Place m;
    Matrix_construct(&m);
    return Place(*Matrix_fromQuaternion(&m, q));
}

static inline Place scaleMatrix(s128 scale)
{
    Place m;
    Matrix_construct(&m);
    return Place(*matrix_setScaling(&m, scale));
}

static inline Place rotationMatrix(s128 axis, f32 angle)
{
    Place m;
    Matrix_construct(&m);
    m = quaternionMatrix(axisQuaternion(axis, angle * 0.5f));
    return Place(m);
}

static inline Place operator*(const Place &a, const Place &b)
{
    Place r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

void ChipItem_draw(ChipItem *self)
{
    boss_ColorFlash_apply(&self->shine);
    if (self->delay > 0 || !self->visible) {
        if (self->model && self->dropped)
            self->model->visible = 0;
        return;
    }
    if (self->vanishFrames > 0)
        self->opacity = minimum(self->vanishFrames * (1.0f / 5.0f), 1.0f);
    if (self->model) {
        /* A dropped one blinks before it vanishes, faster at the end. */
        s32 visible = 1;
        if (self->dropped) {
            if (self->timeLeft < 0.75f)
                visible = (self->ticks >> 1) & 1;
            else if (self->timeLeft < 2.0f)
                visible = (self->ticks >> 2) & 1;
        }
        self->model->visible = visible;
        Place place = rotationMatrix(self->up, self->turn * 6.2831855f) * scaleMatrix(scaled(self->scale, self->opacity));
        f32 height = self->height;
        if (self->kind != self->firstKind)
            height = chipModelHeights[self->kind];
        s128 position = simd_withW(self->position, 1.0f);
        Vec offset = (Vec)simd_Vector_make(0.0f, self->jump + height, 0.0f, 0.0f);
        ItemModel *model = self->model;
        /* matching device: load the model before the VU0 addition. */
        asm("" : "+j"(offset) : "r"(model));
        place.row[3] = (u128)__builtin_mips5900_vadd(15, (Vec)position, offset, (Vec)position);
        Model_setMatrix(model, &place);
    } else {
        chip_drawLabel(self->position, self->kind);
    }
    if (self->shadowSize > 0.0f) {
        f32 size = self->opacity * self->shade * self->shadowSize;
        if (self->shadowSearched) {
            if (self->hasShadowPlace) {
                Place place = *(Place *)self->shadowPlace;
                shadow_addAt(&place, size, self->shadowOpacity);
            }
        } else {
            shadow_addBelow(self->position, 0, size, 30.0f);
        }
    }
}

static inline Vec transform(const Place &m, Vec point)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], point, 1, (Vec)m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[1], point, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[2], point, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.row[3], point, 8, a);
}

/* A dropped item goes along with what moves under it. */
void ChipItem_drag(ChipItem *self)
{
    if (self->delay <= 0 && self->vanishFrames <= 0 && self->cell && self->dropped) {
        NearShapes near;
        FoundObjects_constructInSphere(&near, sum(*(s128 *)&self->position, makeVector(0.0f, 2.0f, 0.0f, 0.0f)), self->radius, 0, 2);
        for (s32 i = 0; i < near.count; i++) {
            Place drag;
            Matrix_construct(&drag);
            s32 dragged = near.shapes[i].object->getMatrix(SHORT_CONSTANT("drag"), (Matrix *)&drag);
            if ((u8)dragged)
                self->position = transform(drag, self->position);
        }
        EntityHitList_destruct(&near);
    }
}

/* ------------------------------------------------------------------------------------------------------- somebody takes it */

/* A visual effect that has been started. */
struct Effect {
    s32 handle;
    Effect(const Name &name, u128 position) { effects_playAt(&handle, name, position); }
} __attribute__((aligned(16)));

static inline const char *effectOf(s32 kind)
{
    const char *effects[] = {
        "fx_com_ItemGet1", "fx_com_ItemMid", "fx_com_ItemLarge", "fx_com_energyPick", "fx_com_energyLarge"
    };
    u8 ofKind[CHIP_KIND_COUNT] = { 0, 1, 2, 2, 2, 2, 0, 0, 0, 4, 3, 4 };
    return effects[ofKind[kind]];
}

static inline const char *soundOf(s32 kind)
{
    const char *sounds[] = {
        "COM2_SYS_Chip_Get", "COM2_SYS_Biscuit_Get", "COM2_SYS_PunchGardan_Get",
        "COM2_SYS_Tshirt_Get1", "COM2_SYS_1up_2", "COM3_NSYS_Henshin_Energy_Get"
    };
    u8 ofKind[CHIP_KIND_COUNT] = { 0, 0, 4, 4, 1, 4, 2, 2, 2, 3, 5, 4 };
    return sounds[ofKind[kind]];
}

static inline void playEffect(const char *name, u128 position)
{
    Effect effect(toName(name), position);
}

static inline bool isEmpty(const Name &name) { return emptyName(name.lo) && emptyName(name.hi); }

/* 0: it was taken. 1: the object does not collect items, or it was taken before. */
s32 ChipItem_take(ChipItem *self, Entity *taker)
{
    if (self->vanishFrames > 0)
        return 1;
    ItemCatcherPart *catcher = (ItemCatcherPart *)taker->query(SHORT_CONSTANT("item_chatcher"));
    if (!catcher)
        return 1;
    playEffect(effectOf(self->kind), self->position);
    chipItems_playSound(soundOf(self->kind));
    catcher->take(self->kind);
    if (!isEmpty(self->takenKey))
        getAreaValues()->setNumber(self->takenKey, 1);
    return 0;
}

/* The next better kind, if there is one. Those for the slingshot change into one another; that never happens in practice. */
void ChipItem_upgrade(ChipItem *self)
{
    if (self->vanishFrames <= 0) {
        s32 kind = self->kind;
        if (kind == CHIP_10 || kind == CHIP_100 || kind == CHIP_ENERGY_FULL || kind == CHIP_LIFE_FULL || kind == CHIP_1UP)
            return;
        ItemModel *model = self->model;
        self->kind = kind + 1;
        if (model)
            Scene_deleteModel(self->group, model);
        ChipItem_makeModel(self, self->kind);
        self->comboTime = COMBO_SECONDS;
    }
}

/* Turns the axis back towards the vertical. */
static inline void straighten(ChipItem *self, f32 keep, f32 rest)
{
    self->up = normalized(sum(scaled(self->up, keep), scaled(raw(yAxis()), rest)));
}

void ChipItem_fly(ChipItem *self)
{
    f32 seconds = game_pictureTime;
    LineHit hit;
    LineHit_construct(&hit, sum(difference(self->position, self->velocity), makeVector(0.0f, self->height, 0.0f, 0.0f)),
                      sum(self->position, self->velocity), 0, 0, 0);
    /* matching device: read without a sign. */
    if ((u8 &)hit.found) {
        self->position = hit.point;
        if (yOf(hit.normal) < 0.5f) {
            /* a wall */
            self->velocity = multiplied(self->velocity, makeVector(-0.4f, 0.3f, -0.4f, 0.0f));
            self->turnSpeed *= Random_float(gameRandom, -2.0f, 2.0f);
        } else if (yOf(self->velocity) > -0.4f) {
            /* slow enough to stay */
            self->velocity = (u128)0;
            self->flies = false;
            self->up = normalized(sum(scaled(raw(yAxis()), 0.25f), scaled(self->up, 0.75f)));
            while (absolute(self->turnSpeed) > 2.5f)
                self->turnSpeed *= 0.5f;
        } else {
            s128 velocity = self->velocity;
            self->velocity = sum(velocity, scaled(hit.normal, product(hit.normal, velocity) * -2.0f));
            f32 damping = Random_float(gameRandom, 0.3f, 0.5f);
            self->velocity = scaled(self->velocity, damping);
            self->turnSpeed *= 0.92f;
            straighten(self, 0.25f, 0.75f);
        }
    } else {
        self->velocity = setY(self->velocity, maximum(yOf(self->velocity) - seconds * 6.0f, seconds * -180.0f));
        self->turnSpeed *= 0.95f;
        self->position = sum(self->position, self->velocity);
        if (isInWater(self->position)) {
            self->turnSpeed *= 0.92f;
            straighten(self, 0.25f, 0.75f);
            self->flies = false;
        }
    }
}

/* --------------------------------------------------------------------------------------------- the picture of a sign */

struct FloatMatrix { f32 m[4][4]; } __attribute__((aligned(16)));
struct MatrixCopy { f32 m[4][4]; } __attribute__((aligned(16)));    /* matching device: a type of its own */

struct AxisRow;
struct AxisPart {
    AxisRow *const row;
    const s32 index;
    AxisPart(AxisRow *r, s32 i) : row(r), index(i) {}
    operator f32() const;
};

struct AxisRow {
    union { s128 q; Vec v; };
    AxisPart operator[](s32 i) { return AxisPart(this, i); }
};

inline AxisPart::operator f32() const
{
    s128 v;
    /* matching device: keep the three latency slots before the packed shift. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(v) : "r"(index * 4), "r"(row->q));
    return getX((Vec)v);
}

/* A matrix whose parts can be read as numbers. The two constructors are functions of the program. */
struct Matrix {
    AxisRow r[4];

    Matrix(const Matrix &m) { *this = m; }

    Matrix &operator=(const Matrix &m)
    {
        r[0].v = m.r[0].v;
        r[1].v = m.r[1].v;
        r[2].v = m.r[2].v;
        r[3].v = m.r[3].v;
        return *this;
    }

    Matrix();
    Matrix(m2c_ee_v4si, m2c_ee_v4si, m2c_ee_v4si, m2c_ee_v4si);
};

static inline const Matrix &asMatrix(const MatrixCopy &m) { return *(const Matrix *)&m; }

static inline void multiplyInto(Matrix &out, const Matrix *a, const Matrix *b)
{
    Matrix_construct(&out);
    Matrix_multiply(&out, a, b);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline f32 length(Vec v)
{
    return __builtin_sqrtf(getX(sumOfProducts(v, v)));
}

/* From the world to the screen. */
static inline s128 project(Matrix m, Vec point)
{
    /* matching device: put 1 into the high word. */
    s128 pair = m2c_ee_ppacw_bits(1.0f, (s128)point);
    Vec p = (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(pair), (s128)point);
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.r[0].q, p, 1, p);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.r[1].q, p, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.r[2].q, p, 4, a);
    Vec v = __builtin_mips5900_vmaddbc(15, a, (Vec)m.r[3].q, p, 8, a);
    v = __builtin_mips5900_vaddbc(15, v, unit, 1, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vdiv(unit, 8, v, 8));
    return (s128)__builtin_mips5900_vmulf(7, v, inv, v);
}

void ChipSign_draw(ChipSign *self)
{
    if (pauseMenu_isOpen() || costumeMenu_isOpen())
        return;
    /* matching device: keep zero in f25 across the matrix calls and lane packs. */
    register f32 zero asm("$f25") = 0.0f;
    CameraContext *context = renderContexts->context;
    RenderContext_setCamera(context, D_0064943C->camera);
    Camera *camera = RenderContext_getCamera(context);
    const FloatMatrix *a = I3dPreparedCamera_getWorldToView(camera);
    const FloatMatrix *b = I3dPreparedCamera_getViewToClip(camera);
    const FloatMatrix *c = I3dPreparedCamera_getClipToScreen(camera);
    if (!camera || !b || !a || !c)
        return;

    Matrix screen, axes;
    /* matching device: keep the copies of the camera separate from the aligned matrix operands. */
    MatrixCopy A;
    FloatMatrix aCopy = *a;
    __builtin_memcpy(&A, &aCopy, sizeof(A));
    MatrixCopy B;
    FloatMatrix bCopy = *b;
    __builtin_memcpy(&B, &bCopy, sizeof(B));
    MatrixCopy C;
    FloatMatrix cCopy = *c;
    __builtin_memcpy(&C, &cCopy, sizeof(C));

    /* matching device: share the packed zero pair between the identity and the lift. */
    f32 one = 1.0f;
    s128 zz = m2c_ee_ppacw_bits(zero, zero);
    s128 yRow = m2c_ee_ppacw_bits(one, zero);
    s128 xRow = m2c_ee_ppacw_bits(zero, one);
    Matrix identity((m2c_ee_v4si)m2c_ee_ppacw(zz, xRow), (m2c_ee_v4si)m2c_ee_ppacw(zz, yRow),
                        (m2c_ee_v4si)m2c_ee_ppacw(xRow, zz), (m2c_ee_v4si)m2c_ee_ppacw(yRow, zz));
    Matrix basis = identity * asMatrix(B) * asMatrix(A);
    /* matching device: copy the basis as a block before reusing it for projection. */
    __builtin_memcpy(&axes, &basis, sizeof(axes));
    multiplyInto(basis, &asMatrix(C), &asMatrix(B));
    Matrix product = basis * asMatrix(A);
    screen = product;

    /* It rises fast at first. */
    f32 t = 1.0f - self->framesLeft / 64.0f;
    f32 lift = 1.0f - t;
    lift *= lift;
    lift *= lift;
    lift = 1.0f - lift * lift;

    /* matching device: read each axis in row order before packing the three coordinates. */
    f32 rx = axes.r[0][0];
    f32 ry = axes.r[1][0];
    f32 rz = axes.r[2][0];
    Vec right = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, rz), m2c_ee_ppacw_bits(ry, rx));

    f32 ux = axes.r[0][1];
    f32 uy = axes.r[1][1];
    f32 uz = axes.r[2][1];
    Vec up = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, uz), m2c_ee_ppacw_bits(uy, ux));
    f32 sx = length(right);
    f32 sy = length(up);

    Vec offset = (Vec)m2c_ee_ppacw(zz, m2c_ee_ppacw_bits(lift * 7.5f, zero));
    Vec point = add(self->position, offset);
    s128 p = project(screen, point);
    f32 x = getX((Vec)p) - 1792.0f;
    f32 y = getY((Vec)p) - (2048 - pictureHeight / 2);
    f32 depth = getX((Vec)m2c_ee_prot3w(m2c_ee_pcpyud(p, 0)));
    if (depth <= 4.0f)
        return;

    f32 inv = 1.0f / depth;
    f32 width = inv * sx * 1024.0f;
    f32 height = inv * sy * 1024.0f;
    f32 spacing = height;
    if (t < 0.25f) {
        /* It grows, a little too far at first. */
        lift = t * 4.0f;
        lift += fastSin(lift * 3.1415927f) * 0.5f;
        width *= lift;
        height *= lift;
    } else if (t > 0.9f) {
        /* At the end it becomes wide and flat. */
        lift = (t - 0.9f) * 10.0f;
        lift *= lift;
        width *= lift * 3.0f + 1.0f;
        height *= 1.0f - fastSin(lift * 1.5707964f);
    }

    if (x + width < -128.0f || x - width > 640.0f ||
        y + height < -128.0f || y - height > 576.0f)
        return;

    /* It flashes when it is large. */
    f32 red, shade;
    if (self->framesLeft == 55 || self->framesLeft == 56) {
        shade = 2.0f;
        red = 1.0f;
    } else if (self->framesLeft == 54) {
        red = 0.0f;
        shade = 1.0f;
    } else if (t > 0.9f) {
        shade = (1.0f - t) * 10.0f;
        red = 1.0f;
    } else {
        red = shade = 1.0f;
    }

    if (t < 0.4f) {
        self->moveX = 0;
        self->moveY = 0;
        self->opacity = 1.0f;
    } else {
        f32 v = t - 0.4f;
        v *= v;
        self->moveX = (-300.0f - x) * v;
        self->moveY = (-300.0f - y) * v;
        self->opacity = 1.0f - v;
    }

    switch (self->kind) {
    case SIGN_CHIP_5:
        drawChipNumber(self, x, y, -spacing * 0.25f, 0, width, height, red, shade, 1, 1);
        drawChipNumber(self, x, y, spacing * 0.25f, 0, width, height, red, shade, 5, 0);
        break;
    case SIGN_CHIP_10: {
        /* matching device: set the two last numbers before the position and size. */
        register f32 firstRed asm("$f18") = red;
        register f32 firstShade asm("$f19") = shade;
        drawChipNumber(self, x, y, -spacing * 0.5f, 0, width, height, firstRed, firstShade, 1, 1);
        drawChipNumber(self, x, y, 0, 0, width, height, red, shade, 1, 0);
        drawChipNumber(self, x, y, spacing * 0.5f, 0, width, height, red, shade, 0, 0);
        break;
    }
    case 3:
        return;
    case SIGN_ENERGY_FULL:
        drawEnergySign(self, x, y, spacing * 0.25f + self->moveX, self->moveY, width * 3.0f,
                       height, red, self->opacity, 1);
        break;
    case SIGN_ENERGY:
        drawEnergySign(self, x, y, spacing * 0.25f + self->moveX, self->moveY, width * 4.0f,
                       height, red, self->opacity, 0);
        break;
    }
}

/* ------------------------------------------------------------------------------------------------------ the tiles of the signs */

static inline void tint(Sprite *sprite, f32 red, f32 shade)
{
    u32 others = (u8)(s32)(shade * 128.0f);
    u32 r = (u8)(s32)(red * 128.0f);
    if (!r)
        r = 1;
    u32 color = (others << 24) | (others << 16) | (others << 8) | r;
    sprite->colors[0] = color;
    sprite->colors[1] = color;
    sprite->colors[2] = color;
    sprite->colors[3] = color;
}

/* column 0 to 9 of row 0 are the digits. */
void drawChipNumber(ChipSign *, f32 x, f32 y, f32 moveX, f32 moveY, f32 width, f32 height, f32 red, f32 shade, s32 column, s32 row)
{
    if (!(s32)width || !(s32)height)
        return;
    Sprite *sprite = spriteLayers_newSprite(SIGN_LAYER);
    if (!sprite)
        return;
    Sprite_setTexture(sprite, chipNumberTexture, (s32)width, (s32)height);
    sprite->flags |= SPRITE_ONE_FRAME;
    Sprite_setPriority(sprite, 3, 1);
    sprite->x = x + moveX - width * 0.5f;
    sprite->y = y + moveY - height * 0.5f;

    tint(sprite, red, shade);

    f32 left = column * 25.4f;
    sprite->left = left * (1.0f / 256.0f);
    sprite->top = row * 0.5f;
    sprite->right = (left + 25.4f) * (1.0f / 256.0f);
    sprite->bottom = (row + 1.0f) * 0.5f;
}

void drawEnergySign(ChipSign *, f32 x, f32 y, f32 moveX, f32 moveY, f32 width, f32 height, f32 red, f32 shade, s32 lower)
{
    if (!(s32)width || !(s32)height)
        return;
    Sprite *sprite = spriteLayers_newSprite(SIGN_LAYER);
    if (!sprite)
        return;
    Sprite_setTexture(sprite, energySignTexture, (s32)width, (s32)height);
    sprite->flags |= SPRITE_ONE_FRAME;
    Sprite_setPriority(sprite, 3, 1);
    sprite->x = x + moveX - width * 0.5f;
    sprite->y = y + moveY - height * 0.5f;

    tint(sprite, red, shade);
    if (!lower) {
        f32 zero = 0.0f;
        sprite->left = zero;
        sprite->top = zero;
        sprite->right = 0.46875f;
        sprite->bottom = 0.5f;
    } else {
        sprite->left = 0;
        sprite->top = 0.5f;
        sprite->right = 0.625f;
        sprite->bottom = 1.0f;
    }
}
