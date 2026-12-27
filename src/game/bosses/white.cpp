/*
 * The first boss: the mechanical dragon (boss::Dragon) with its keys, breath, fire and rocks, and the white monkey (boss::White) who
 * sits in it. The header says what the classes are; docs/game/bosses.md describes the fight.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/white.h"
#include "m2c_ee_packed.h"

/* A constant name of 32 characters. */
union NameText {
    char text[32];
    Octaword name;
} __attribute__((aligned(16)));

/* A constant key of 16 characters, for Entity::query, Entity::getMatrix and the kind of a hit. */
union KeyText {
    char text[16];
    u128 key;
} __attribute__((aligned(16)));

/* What FoundObjects_constructInSphere and FoundObjects_constructInCapsule find near a point or a line. */
struct FoundShape {
    Entity *object;
    s32 shape;
};
struct FoundShapes;
extern "C" void EntityHitList_destruct(FoundShapes *self);   /* its destructor */
struct FoundShapes {
    FoundShape *entries;
    s32 count;
    bool any;
    ~FoundShapes() { EntityHitList_destruct(this); }
};

/* What a ray through the stage meets first. */
struct RayHit {
    u128 point, normal;
    u8 pad20[0x2C - 0x20];
    bool hit;
};

/* A throw under constant gravity; boss_Throw_solve fills in two of the numbers from the others. */
struct Throw {
    f32 start;              /* height at the beginning */
    f32 end;                /* height where it lands */
    f32 time;               /* seconds */
    f32 peak;               /* greatest height */
    f32 gravity;            /* units per second squared */
    f32 speed;              /* upward, at the beginning */

    Throw() : start(0.0f), end(0.0f), time(0.0f), peak(0.0f), gravity(0.0f), speed(0.0f) {}
};

/* The part "player" of the player. */
struct PlayerPart {
    virtual s32 getState();
};

/* A running effect as EffectHandle_placement gives it out. */
struct RunningEffect {
    u8 pad00[0x30];
    u128 position;          /* 0x30 */
};

/* The flags of the game, by name. */
struct GameFlags {
    s32 isMissing(Octaword name);
    void set(Octaword name, s32 value);
};

/* A set of kinds of objects (EntityKind), as a result of a function. */
struct KindMask {
    s32 bits;
    KindMask(const KindMask &other) : bits(other.bits) {}
};

/* The matrix that changes nothing. */
struct UnitMatrix {
    u128 row[4];
    UnitMatrix() {}
    UnitMatrix(const UnitMatrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

extern "C" {
extern f32 game_pictureTime;                  /* seconds per frame */
extern s32 D_0064991C;                  /* the costume that the player has changed into, 0 for none */
extern u8 gameRandom[];                 /* the random numbers of the game */

f32 fastSin(f32 radians);
f32 fastCos(f32 radians);
s32 Random_int(void *random, s32 low, s32 high); /* a number from low to high - 1 */
f32 Random_float(void *random, f32 low, f32 high);
u128 randomDirectionInSpace();                   /* a random direction, length 1 */
Octaword Octaword_fromText(const char *text);
void constructName(Octaword *self, const char *text) __asm__("Octaword_fromText");  /* the same function; it writes its result there */

/* tables */
void **configPool_findTable(const char *file, void *type); /* opens an exdb file; type makes the table */
void *Exdbb_white_DragonParam_getTypeName();                  /* the type of b_white_DragonParam.exdb */
void *Exdbboss_int_tbl_getTypeName();                  /* the type of boss_IntTable */
void *Exdbboss_float_tbl_getTypeName();                  /* the type of boss_FloatTable */
void *ExdbMonkeyProfile_getTypeName();                  /* the type of monkeyprofile.exdb */
void *ExdbMonkeyProfile_findRow(void *table, Octaword name); /* its row with this name, or 0 */
boss_DragonParam *Exdbb_white_DragonParam_getRow(void **table, s32 row);
s32 Exdbboss_int_tbl_getRowCount(boss_IntTable *table); /* how many rows it has */
boss_IntRow *Exdbboss_int_tbl_getRow(boss_IntTable *table, s32 row);
void *findDamageReceiver(const Octaword &boss); /* how the kinds of hits work on a boss */
s32 boss_isRematch();                    /* 1 in the second round of the game (round2), in the mode survival and in game_mode 3 */
s32 boss_pickMode(s32 row);             /* draws an attack from a row of boss_mode_select.exdb */
s32 boss_getDistanceLevel(u128 a, u128 b, s32 row); /* the level of their distance in a row of boss_distance.exdb; 0 is far away */
s32 boss_FloatTable_findLevel(void **table, s32 row, f32 value); /* the level of a value in a row of limits */
f32 boss_FloatTable_lookUp(boss_FloatTable *table, s32 limits, s32 results, f32 value); /* finds the column by one row and reads the other one; 0 if there is none */
s32 boss_readInt(const s32 *values, s32 index); /* values[index] */
void boss_readInts(s32 *out, const s32 *values, s32 count); /* copies them */
s32 boss_pickWeighted(const s32 *weights, s32 count); /* draws an index by weights */
s32 boss_findLevel(s32 value, const s32 *limits, s32 count); /* the level of a value between limits */
void boss_Throw_solve(Throw *self, s32 unknown); /* works out two numbers. 0: start and speed, 1: peak and speed, 2: time and speed */

/* the flags of the game */
GameFlags *getAreaValues();
s32 Variables_getNumber(GameFlags *self, const Octaword &name); /* the value of a flag, 0 if it does not exist */
void Variables_setNumber(GameFlags *self, const Octaword &name, s32 value); /* sets it */
void stageSounds_ignoreStageName(const Octaword &name);      /* does nothing with it */

/* the player */
Entity *getPlayer();
s32 isPlayer(Entity *entity);
s32 boss_isPlayerAlive();                    /* the player is alive */
u128 boss_getPlayerPosition();                   /* the place of the player */
f32 boss_getDistanceToPlayer(Vec point);           /* the distance of a point to the player */
void boss_pushPlayerTo(u128 place);         /* moves the player to a place */
void boss_holdPlayer();                   /* stops the player ... */
void boss_releasePlayer();                   /* ... and lets it go */
void boss_beginFlagEvent();                   /* stops the game except for the bosses ... */
void boss_endFlagEvent();                   /* ... and lets it go on */
void boss_throwEnemy(const char *group, s32 count, const char *kind, const char *, f32 height); /* throws an enemy into the fight */

/* camera and picture */
void boss_switchCamera(const char *camera, f32 seconds); /* moves to a camera of the stage */
Octaword boss_getCameraName();               /* the name of the camera that is on */
void getCameraName(Octaword *out) __asm__("boss_getCameraName"); /* the same function */
void boss_resetPlayCamera(f32 seconds);        /* turns the camera of the fight back to its place */
void cameras_shake(f32 height, f32 swings, f32 seconds, f32); /* shakes the camera */
void screenFade_toWhite(f32 seconds);        /* the picture goes white */
void screenFade_fromWhite(f32 seconds);        /* the white goes away */
void screenGhost_start(f32 seconds, f32 strength); /* blurs the picture (probably) */
void boss_createCamerasWhite();                   /* creates the cameras of this fight */
void boss_debugMenu_setEffects(const char **effects, s32 count); /* the effects of the boss, for the debug menu */
void boss_debugMenu_setBossName(const char *boss);   /* its name, for the debug menu */
s32 boss_Cutin_create(const char *picture, u8 releasesPlayer, f32 delay); /* a picture slides over the screen, the game stops */

/* objects, shapes, rays */
void Entity_kill(Entity *entity);
KindMask EntityKinds_constructFromFour(s32 a, s32 b, s32 c, s32 d); /* a mask of kinds of objects */
void entities_killKinds(s32 mask);      /* removes all objects of these kinds */
void boss_bossBase_releaseModels(boss_bossBase *self); /* deletes the models */
void FoundObjects_constructInSphere(FoundShapes *out, u128 center, f32 radius, Entity *finder, s32 mask); /* the shapes near a point */
void FoundObjects_constructInCapsule(FoundShapes *out, u128 from, u128 to, f32 radius, Entity *finder, s32 mask); /* ... near a line */
void collision_addBox(s32 mask, Vec place, const UnitMatrix &turn, u128 size, Entity *owner, s32 number);
/* enters a box for this frame, as shape number of the owner. mask is what it is for, as far as this file shows: 1 to be touched, 4 to be hit, 8 for the net */
RayHit LineHit_construct(u128 from, u128 to, Entity *without, s32, s32);
RayHit LineHit_constructThick(u128 from, u128 to, Entity *without, s32, s32, f32 radius); /* the same for a ball */
void shadow_addAt(const void *place, f32 radius, f32); /* a round shadow on the ground */
void *getCollisionMeshes();                  /* what is solid in the stage */
s32 CollisionMeshes_remove(void *solids, const Octaword &name); /* takes a part of it away */
void *Model_getCollision(SceneryModel *model);
s32 ModelCollision_submit(void *shape, Entity *owner); /* enters the shapes of a scenery */
void Model_setMatrix(SceneryModel *model, const WorldMatrix &matrix); /* puts it there */
void Bullet_create(const Octaword &name, const char *kind, u128 position, u128 direction, Entity *owner);

/* models and motions */
void boss_Puppet_play(PuppetModel *model, const char *motion); /* plays a motion */
void boss_Puppet_playPair(PuppetModel *model, const char *first, const char *second); /* plays two mixed by pairWeight */
void boss_Puppet_fadeTo(PuppetModel *model, const char *motion); /* from two motions back to one */
s32 boss_Puppet_hasPlayed(PuppetModel *model, const char *motion); /* this motion is over; 0 for any */
void *boss_Puppet_getModel(PuppetModel *model); /* the skeleton */
WorldMatrix boss_getPointMatrix(void *skeleton, const char *point); /* the matrix of a point of the model */
void getPointMatrix(WorldMatrix *out, void *skeleton, const char *point) __asm__("boss_getPointMatrix"); /* the same function */
void Puppet_setRate(PuppetModel *model, s32 slot, f32 speed); /* the speed of its motion, 1 is normal */
void Puppet_addShapes(PuppetModel *model, const Octaword &shapes); /* the shapes for hits ... */
void Puppet_addCollision(PuppetModel *model, const Octaword &shapes); /* ... and for collisions (probably) */
void Puppet_setAngle(PuppetModel *model, f32 radians); /* turns it */
void Puppet_show(PuppetModel *model, s32 visible); /* shows or hides the whole model ... */
void Puppet_setContext(PuppetModel *model, s32 mode); /* the way the model is drawn (probably) */
s32 Puppet_replaceTexture(PuppetModel *model, const Octaword &texture, const Octaword &replacement); /* draws another texture */
void Model_setTextureOffset(void *skeleton, const Octaword &material, s32 texture, u128 offset); /* moves a texture on its material */
void Model_showShape(void *skeleton, const Octaword &part, s32 visible); /* ... or one part of it */

/* effects and sounds */
EffectHandle effects_playAlong(const Octaword &name, u128 position, u128 scale, u128 direction); /* starts an effect */
EffectHandle effects_playScaled(const Octaword &name, u128 position, u128 scale);
EffectHandle effects_playAt(const Octaword &name, u128 position);
void startEffect(void *out, const Octaword &name, u128 position) __asm__("effects_playAt"); /* the same function */
void startEffectAlong(void *out, const Octaword &name, u128 position, u128 scale, u128 direction) __asm__("effects_playAlong");
void startEffectScaled(EffectHandle *out, const Octaword &name, u128 position, u128 scale) __asm__("effects_playScaled");
s32 EffectHandle_isAlive(EffectHandle *self);  /* it still runs */
void EffectHandle_remove(EffectHandle *self); /* ends it at once */
RunningEffect *EffectHandle_placement(EffectHandle *self);
void playWeakPointHit(u128 position, u128 direction, f32 power, f32 size); /* fx_com_weak_hit and a short shake of the picture */
void boss_Effect_init(boss_Effect *self, boss_bossBase *owner, const char *name, s32 place, s32 flags); /* gives it its name and these two fields */
void boss_Sound_init(boss_Sound *self, boss_bossBase *owner, const char *name, s32 shared); /* the same for a sound; shared is 1 for a voice */
void boss_Attachment_setNode(boss_Attachment *self, const char *node); /* the point of the model */
void boss_Attachment_start(boss_Attachment *self); /* starts it */
void boss_Attachment_startAfter(boss_Attachment *self, f32 seconds); /* starts it after some seconds */
void boss_Attachment_stop(boss_Attachment *self); /* stops it */
void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stopsWithIt); /* these four set the field that the parameter names */
void boss_Effect_setPosition(boss_Effect *self, u128 position);
void boss_Effect_setScale(boss_Effect *self, u128 scale);
void boss_Effect_setDirection(boss_Effect *self, u128 direction);
boss_Sound *boss_pickSound(s32 silence, boss_Sound *a, boss_Sound *b, boss_Sound *c, boss_Sound *d, boss_Sound *e); /* picks one at random */

/* energy, hits */
void boss_Energy_init(boss_Energy *self, const char *name, u8 exact, f32 full);
void boss_Energy_addToDebugMenu(boss_Energy *self, Entity *owner, boss_DebugMenus *menus); /* shows it in the debug menu */
void boss_PlayerEnergy_watch(boss_PlayerEnergy *self, boss_PlayerListener *listener); /* tells the listener */
void boss_HitReaction_report(boss_HitReaction *self, boss_HitListener *listener); /* tells the listener what the hits did */
void boss_HitReaction_hit(boss_HitReaction *self, f32 power); /* counts a hit */
void boss_HitReaction_clearReports(boss_HitReaction *self); /* forgets the hits of this frame */
void boss_HitReaction_setFlinches(boss_HitReaction *self, s32 flinches); /* these two set the field that the parameter names */
void boss_HitReaction_setAddsUp(boss_HitReaction *self, s32 addsUp);
s32 boss_HitHistory_isNew(boss_HitHistory *self, const Hit *hit); /* the hit is new */
const void *colorFlash_getDamageKeys();            /* the colors of the flash after a hit */
void boss_ColorFlash_start(boss_ColorFlash *self, const void *colors, f32 strength, f32 rate); /* begins it */
void boss_ColorFlash_update(boss_ColorFlash *self); /* moves it on */
void boss_ColorFlash_apply(boss_ColorFlash *self); /* gives the model its color */

/* the keys: palettes and turning */
void boss_PaletteFade_init(boss_PaletteFade *self, void *skeleton, const char *texture, const char **palettes, s32 count);
void boss_PaletteFade_update(boss_PaletteFade *self); /* moves it on */
void Pulse_start(boss_Spin *self);    /* turns slowly, a third of a turn per second */
void Pulse_onHit(boss_Spin *self);    /* turns fast, six turns per second, for 1.5 seconds, then slowly */
void Pulse_update(boss_Spin *self);    /* moves it on */

/* stars, list of monkeys */
void boss_DizzyStars_init(boss_DizzyStars *self, Entity *owner, const char *point, const UnitMatrix &place);
void boss_DizzyStars_update(boss_DizzyStars *self); /* moves them on */
void boss_DizzyStars_show(boss_DizzyStars *self, u8 on); /* shows or hides them */
void boss_enterMonkey(Vec position, const Octaword &profile); /* where the monkey is, for the gadget that finds monkeys */
void boss_markMonkey(const Octaword &profile); /* marks the monkey as caught in the collection */
u8 boss_isMonkeyPartHidden();           /* the net cannot catch a monkey now (probably) */

/* vectors */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w); /* the four numbers as a vector */
u128 simd_Vector_with(u128 v, s32 lane, f32 number); /* v with one number changed */
f32 simd_Vector_get(u128 v, s32 lane);    /* one number of v */
u128 simd_withW(u128 v, f32 w);      /* v with another w */

/* the functions of this file that others above their place call */
void Hit_construct(Hit *self, u128 kind, u128 direction, u128 position, f32 power, s64 serial);
void boss_Dragon_beginDemo(boss_Dragon *self);
void boss_Dragon_initEffects(boss_Dragon *self);
void boss_Dragon_chooseNextState(boss_Dragon *self);
void boss_Dragon_dropRocks(boss_Dragon *self);
void boss_Dragon_shakeStage(boss_Dragon *self, s32 kind);
}

inline s32 GameFlags::isMissing(Octaword name) { return (Variables_getNumber(this, name) & 0xFF) ^ 1; }
inline void GameFlags::set(Octaword name, s32 value) { Variables_setNumber(this, name, value); }

/* matching device: volatile, so that the text is read after the table of the new object was written. */
static inline Octaword copyVolatile(const volatile NameText &name)
{
    const volatile Octaword &source = name.name;
    Octaword copy;
    copy.lo = source.lo;
    copy.hi = source.hi;
    return copy;
}

static inline const Name *asName(const Octaword &name) { return (const Name *)&name; }

/* Four numbers as a vector. */
static inline u128 vector(const f32 x, const f32 y, const f32 z, const f32 w)
{
    VuWords xy, zw;
    /* matching device: pack the bits of two floats as words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Two numbers, and two of these pairs as a vector. */
static inline VuWords pair(const f32 x, const f32 y)
{
    VuWords v;
    /* matching device: pack the bits of two floats as words. */
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    return v;
}
static inline u128 joinPairs(VuWords xy, VuWords zw) { return (u128)__builtin_mips5900_ppacw(zw, xy); }

/* As vector. matching device: the second half is packed first. */
static inline u128 vectorLateXY(const f32 x, const f32 y, const f32 z, const f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* As vector. matching device: without const the numbers go into registers of their own first. */
static inline u128 vectorLoaded(f32 x, f32 y, f32 z, f32 w)
{
    VuWords xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 zeroVector() { return vector(0.0f, 0.0f, 0.0f, 0.0f); }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline u128 addWords(u128 a, u128 b)
{
    Vec sum = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
    return (u128)sum;
}
static inline Vec subtract(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1)), d);
    return d;
}

/* A vector as one integer. */
struct VectorWords {
    u128 words;
};

/* One number of a vector, 0 for x to 3 for w. */
struct LaneOf {
    u128 *vector;
    s32 lane;

    LaneOf(u128 &v, s32 number) : vector(&v), lane(number) {}
    operator f32() const
    {
        u128 shifted;
        f32 number;
        /* matching device: shift the number down after the delay slots of the shift register, then take the low word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(*vector));
        asm("sll %0,%1,0" : "=r"(number) : "r"(shifted));
        return number;
    }
    void operator=(f32 number) const
    {
        /* matching device: as a member, so that the address is formed before the call. */
        VectorWords *target = (VectorWords *)vector;
        target->words = simd_Vector_with(target->words, lane, number);
    }
};

static inline s64 nextSerial() { return D_006A2F28++; }

/* Whether two keys of 16 characters are the same. */
static inline bool sameKey(u128 a, u128 b)
{
    VuWords mask = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    s32 same;
    /* matching device: reduce the four masks to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(mask));
    return same;
}

static inline bool sameName(const Octaword &a, const Octaword &b) { return sameKey(a.lo, b.lo) && sameKey(a.hi, b.hi); }

/* Writes the matrix that changes nothing into other and copies it. */
static inline void writeUnit(UnitMatrix &m, UnitMatrix &other)
{
    Matrix_construct(&other);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    other.row[3] = w;
    s128 y = m2c_ee_pcpyud(w, 0);
    other.row[1] = y;
    s128 x = m2c_ee_prot3w(y);
    other.row[0] = x;
    s128 z = m2c_ee_prot3w(x);
    other.row[2] = z;
    m.row[0] = other.row[0];
    m.row[1] = other.row[1];
    m.row[2] = other.row[2];
    m.row[3] = other.row[3];
}

static inline UnitMatrix unitMatrix()
{
    UnitMatrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return UnitMatrix(m);
}

static inline WorldMatrix operator*(const TranslationMatrix &a, const TranslationMatrix &b) { return multiplyMatrices(a, b); }
static inline WorldMatrix operator*(const WorldMatrix &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }
static inline WorldMatrix operator*(const TranslationMatrix &a, const ScaleMatrix &b) { return multiplyMatrices(a, b); }

/* A vector as a class with a sum, for expressions that need the order of the original. */
struct PackedVector {
    u128 words;

    PackedVector() {}
    PackedVector(u128 v) { words = v; }
    PackedVector(const f32 x, const f32 y, const f32 z, const f32 w) { words = vectorLateXY(x, y, z, w); }
    PackedVector operator+(const PackedVector &other) const
    {
        Vec sum = __builtin_mips5900_vadd(15, (Vec)words, (Vec)other.words, (Vec)words);
        return PackedVector((u128)sum);
    }
};

/* A new hit. */
struct NewHit : Hit {
    NewHit(u128 direction_, u128 position_, f32 power_, u128 kind_, s64 serial_)
    {
        (u128 &)direction = direction_;
        (u128 &)position = position_;
        power = power_;
        kind = kind_;
        serial = serial_;
    }
};

/* A hit with its vectors as integers. matching device: such a variable gets a place of its own on the stack. */
struct HitFields {
    u128 direction, position;
    f32 power;
    u128 kind;
    s64 serial;
};

/* A hit as five quadwords, for copies. */
struct HitWords {
    u128 word[5];
};

/* An object can be hit until Entity_kill. */
static inline bool isAlive(const Entity *object) { return (u32)object->state < ENTITY_DEAD; }

/* ---- What a dragon does in several states -------------------------------------------------------------------------------- */

/* Both parts of the dragon play the same motions. */
static inline void play(boss_Dragon *self, const char *motion)
{
    boss_Puppet_play(self->model, motion);
    boss_Puppet_play(self->ufo->model, motion);
}

/* The percentage of the energy that is left. */
static inline s32 getEnergyPercent(boss_Dragon *self) { return (s32)(self->energy.energy / self->energy.full * 100.0f); }

/* The number of seconds that a table gives for this energy, or 5.5. */
static inline f32 getSeconds(boss_Dragon *self, boss_FloatTable *table)
{
    f32 seconds = 5.5f;
    f32 found = boss_FloatTable_lookUp(table, 0, 1, getEnergyPercent(self));
    f32 zero = 0.0f;
    /* matching device: keep this zero apart from the one in activeStep. */
    asm("" : "+f"(zero));
    if (found != zero)
        seconds = found;
    return seconds;
}

/* The next step begins when the model has played this motion; 0 for the one that plays. */
static inline void awaitMotion(boss_bossBase *self, const char *motion)
{
    self->awaitsMotion = true;
    self->awaitedMotion = motion;
}

/* The next motion begins almost without a transition. */
static inline void endFade(boss_Dragon *self)
{
    puppetOf(self)->fadeSeconds = 0.01f;
    puppetOf(self->ufo)->fadeSeconds = 0.01f;
}

/* The sneeze: it blows the player back to the other end of the stage, and further the nearer he is. */
static inline void sneeze(boss_Dragon *self, f32 reach, f32 rate)
{
    boss_Attachment_start(&self->sneezeVoice);
    self->sneezeVoiceEnd.replaces = true;
    boss_Attachment_startAfter(&self->sneezeVoiceEnd, 0.4f);
    boss_Attachment_startAfter(&self->sneezeSound, 0.4f);
    u128 place = (u128 &)getPlayer()->position;
    f32 distance = reach - LaneOf(place, 2);
    if (distance >= 0.0f) {
        u128 velocity = vectorLateXY(0.0f, distance * 0.3333333f, distance * rate * 1.5f, 0.0f);
        boss_Drag *push = new boss_Drag(getPlayer(), 0, 1.0f);
        (u128 &)push->velocity = velocity;
    }
    boss_holdPlayer();
}

/* Opens a key. */
static inline void openKey(boss_WindUpKey *key)
{
    if (key->isOpen != true) {
        PuppetModel *model = key->model;
        ((boss_Puppet *)model)->paused = false;
        boss_Puppet_play(model, "Open");
        key->canBeHit = true;
        key->isOpen = true;
    }
}

/* A key that was hit turns fast and closes then. */
static inline void spinAndCloseKey(boss_WindUpKey *key)
{
    if (key->isOpen) {
        key->canBeHit = false;
        key->closesAfterSpin = true;
        key->isOpen = false;
        Pulse_onHit(&key->spin);
    }
}

/* Closes a key that nobody hit, when the dragon has cooled down. */
static inline void closeKey(boss_WindUpKey *key)
{
    if (key->isOpen) {
        PuppetModel *model = key->model;
        ((boss_Puppet *)model)->paused = false;
        boss_Puppet_play(model, "Close");
        key->closesAfterSpin = true;
        key->canBeHit = false;
        /* matching device: keep the order of the flags. */
        asm("" : : : "memory");
        key->isOpen = false;
    }
}

static inline void endEffect(EffectHandle *effect)
{
    if (EffectHandle_isAlive(effect))
        EffectHandle_remove(effect);
    *effect = EffectHandle();
}

static inline void removeLaser(boss_LaserWhite *laser)
{
    endEffect(&laser->effect);
    Entity_kill(laser);
}

/* matching device: a function of its own, so that the last call does not become a jump. */
static inline void **openTable(const char *file, void *type)
{
    void **table = configPool_findTable(file, type);
    return table;
}

/* ---- Before the fight ---------------------------------------------------------------------------------------------------- */

extern "C" {
/* Motions of the dragon by their names in boss_Dragon_bodyMotions. */
const char *boss_Dragon_fireMotion = "Fire";
const char *boss_Dragon_sneezeMotion = "Kushami";
const char *boss_Dragon_breathMotion = "Breth";

/* The effects of this fight, for the debug menu. */
const char *boss_Dragon_effectNames[20] = {
    "fx_bs1_DrgStoneHeating", "fx_bs1_DrgStoneTrans", "fx_bs1_DrgStoneBreak", "fx_bs1_DrgFireSt", "fx_bs1_DrgFireMzl",
    "fx_bs1_DrgFireAtari", "fx_bs1_DrgStoneHeating", "fx_bs1_DrgKushami", "fx_bs1_DrgFumi1", "fx_bs1_DrgFumi2",
    "fx_bs1_DrgDown", "fx_bs1_DrgSpark", "fx_bs1_DrgYarare", "fx_bs1_DrgExp", "fx_zak_ComExp1_m", "fx_zak_ComSmkB",
    "fx_cdmo_antenna_exp", "fx_bs1_DrgFireExp", "fx_bs1_DrgFireAtari", "fx_com_weak_hit"
};

/* While it is not 0 every rock breaks. */
u8 boss_rocksBreak = 0;
}

/* Opens the table with the limits of distances of all bosses. */
extern "C" void **boss_white_openDistanceTable(void)
{
    return openTable("boss_distance.exdb", Exdbboss_float_tbl_getTypeName());
}

extern "C" const void *boss_ManagerWhite_vtable[];
extern "C" const volatile NameText boss_white_stageText;   /* "boss_white" */
extern "C" const NameText boss_Dragon_objectName;           /* "Dragon" */

/* Creates the manager, the dragon and the cameras. The body is the constructor of the manager.
 * matching device: the constructor is written out, because it needs a volatile store of the table of virtual functions. */
extern "C" boss_ManagerWhite *boss_ManagerWhite_create(const Octaword &name)
{
    boss_ManagerWhite *self = (boss_ManagerWhite *)::operator new(sizeof(boss_ManagerWhite));
    boss_Manager_construct_base(self, &name);
    *(const void *volatile *)self = boss_ManagerWhite_vtable;
    Octaword stage = copyVolatile(boss_white_stageText);
    stageSounds_ignoreStageName(stage);
    boss_debugMenu_setBossName("boss_white");
    self->paramTable = configPool_findTable("b_white_DragonParam.exdb", Exdbb_white_DragonParam_getTypeName());
    boss_dragonParam = Exdbb_white_DragonParam_getRow(self->paramTable, boss_isRematch());
    self->dragon = new boss_Dragon(Octaword(boss_Dragon_objectName.name));
    boss_createCamerasWhite();
    boss_debugMenu_setEffects(boss_Dragon_effectNames, 20);
    boss_Dragon_beginDemo(self->dragon);
    return self;
}

/* ---- The motions of the models ------------------------------------------------------------------------------------------- */

static inline bool isNone(const char *motion) { return !motion; }

#define SET_MOTION(entry, name_, motion_, loops_) \
    (entry.name = name_, entry.motion = motion_, entry.next = 0, entry.loops = loops_)
/* A motion that leads to another one. */
#define SET_MOTION_THEN(entry, name_, motion_, next_) \
    (entry.name = name_, entry.motion = motion_, entry.next = next_, entry.loops = isNone(next_))

extern "C" {
extern boss_MotionEntry boss_Dragon_bodyMotions[27], boss_Dragon_ufoMotions[27], boss_WindUpKey_motions[2], boss_White_motions[4];
extern Octaword boss_Dragon_ufoModelName, boss_Dragon_bodyModelName, boss_Dragon_keyModelName;
extern Octaword boss_Dragon_ufoWaitName, boss_Dragon_bodyWaitName, boss_Dragon_keyMotionName;   /* not used */

/* Fills the tables of motions and the names of the models. In the original the compiler makes this from the tables. */
void boss_white_initStatics(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        boss_MotionEntry *body = boss_Dragon_bodyMotions;
        boss_MotionEntry *ufo = boss_Dragon_ufoMotions;
        boss_MotionEntry *key = boss_WindUpKey_motions;
        boss_MotionEntry *monkey = boss_White_motions;
        SET_MOTION(body[0], "Taiki", "bos_drg_taiki1_d_m", true);
        SET_MOTION_THEN(body[1], "Fire", "bos_drg_fire1_d_m", "Taiki");
        SET_MOTION_THEN(body[2], "Kushami", "bos_drg_kushami1_d_m", "Taiki");
        SET_MOTION(body[3], "Breth", "bos_drg_atack11_d_m", false);
        SET_MOTION(body[4], "Breth2L", "bos_drg_atack2L_d_m", false);
        SET_MOTION(body[5], "Breth2R", "bos_drg_atack2R_d_m", false);
        SET_MOTION(body[6], "Breth3L", "bos_drg_atack3L_d_m", true);
        SET_MOTION(body[7], "Breth3R", "bos_drg_atack3R_d_m", true);
        SET_MOTION(body[8], "Breth4L", "bos_drg_atack4L_d_m", false);
        SET_MOTION(body[9], "Breth4R", "bos_drg_atack4R_d_m", false);
        SET_MOTION(body[10], "Breth5", "bos_drg_atack5_d_m", false);
        SET_MOTION(body[11], "Overheat0", "bos_drg_atack6_d_m", true);
        SET_MOTION_THEN(body[12], "Overheat1", "bos_drg_atack7_d_m", "Overheat0");
        SET_MOTION_THEN(body[13], "Overheat2", "bos_drg_atack7_d_m", "Overheat3");
        SET_MOTION_THEN(body[14], "Overheat3", "bos_drg_atack8_d_m", "Taiki");
        SET_MOTION(body[15], "Damage0", "bos_drg_yarare1_d_m", false);
        SET_MOTION(body[16], "Damage1", "bos_drg_yarare2_d_m", false);
        SET_MOTION(body[17], "Damage2", "bos_drg_yarare3_d_m", false);
        SET_MOTION(body[18], "Damage3", "bos_drg_yarare4_d_m", false);
        SET_MOTION_THEN(body[19], "Quake", "bos_drg_fumi1_d_m", "Taiki");
        SET_MOTION_THEN(body[20], "Panchi", "bos_drg_kinkyori1_d_m", "Taiki");
        SET_MOTION(body[21], "Counter", "bos_drg_kushami2_d_m", false);
        SET_MOTION(body[22], "Down", "bos_drg_taore1_d_m", false);
        SET_MOTION_THEN(body[23], "test", "bos_drg_taiki1_d_m", "");
        SET_MOTION_THEN(body[24], "test0", "bos_drg_taiki1FO_d_m", "");
        SET_MOTION_THEN(body[25], "test1", "bos_drg_panchi1_d_m", "");
        SET_MOTION_THEN(body[26], "test2", "bos_drg_taiki1FI_d_m", "test");

        SET_MOTION(ufo[0], "Taiki", "bos_drg_taiki1_u_m", true);
        SET_MOTION_THEN(ufo[1], "Fire", "bos_drg_fire1_u_m", "Taiki");
        SET_MOTION_THEN(ufo[2], "Kushami", "bos_drg_kushami1_u_m", "Taiki");
        SET_MOTION(ufo[3], "Breth", "bos_drg_atack11_u_m", false);
        SET_MOTION(ufo[4], "Breth2L", "bos_drg_atack2L_u_m", false);
        SET_MOTION(ufo[5], "Breth2R", "bos_drg_atack2R_u_m", false);
        SET_MOTION(ufo[6], "Breth3L", "bos_drg_atack3L_u_m", true);
        SET_MOTION(ufo[7], "Breth3R", "bos_drg_atack3R_u_m", true);
        SET_MOTION(ufo[8], "Breth4L", "bos_drg_atack4L_u_m", false);
        SET_MOTION(ufo[9], "Breth4R", "bos_drg_atack4R_u_m", false);
        SET_MOTION(ufo[10], "Breth5", "bos_drg_atack5_u_m", false);
        SET_MOTION(ufo[11], "Overheat0", "bos_drg_atack6_u_m", true);
        SET_MOTION_THEN(ufo[12], "Overheat1", "bos_drg_atack7_u_m", "Overheat0");
        SET_MOTION_THEN(ufo[13], "Overheat2", "bos_drg_atack7_u_m", "Overheat3");
        SET_MOTION_THEN(ufo[14], "Overheat3", "bos_drg_atack8_u_m", "Taiki");
        SET_MOTION(ufo[15], "Damage0", "bos_drg_yarare1_u_m", false);
        SET_MOTION(ufo[16], "Damage1", "bos_drg_yarare2_u_m", false);
        SET_MOTION(ufo[17], "Damage2", "bos_drg_yarare3_u_m", false);
        SET_MOTION(ufo[18], "Damage3", "bos_drg_yarare4_u_m", false);
        SET_MOTION_THEN(ufo[19], "Quake", "bos_drg_fumi1_u_m", "Taiki");
        SET_MOTION_THEN(ufo[20], "Panchi", "bos_drg_kinkyori1_u_m", "Taiki");
        SET_MOTION(ufo[21], "Counter", "bos_drg_kushami2_u_m", false);
        SET_MOTION(ufo[22], "Down", "bos_drg_taore1_u_m", false);
        SET_MOTION_THEN(ufo[23], "test", "bos_drg_taiki1_u_m", "");
        SET_MOTION_THEN(ufo[24], "test0", "bos_drg_taiki1FO_u_m", "");
        SET_MOTION_THEN(ufo[25], "test1", "bos_drg_panchi1_u_m", "");
        SET_MOTION_THEN(ufo[26], "test2", "bos_drg_taiki1FI_u_m", "test");

        SET_MOTION(key[0], "Open", "bos_drg_zenmai1_1_m", false);
        SET_MOTION(key[1], "Close", "bos_drg_zenmai1_2_m", false);

        SET_MOTION(monkey[0], "WAIT", "bos_wht_piyori_o", true);
        SET_MOTION_THEN(monkey[1], "Damage", "bos_wht_piyodmg_o", "WAIT");
        SET_MOTION(monkey[2], "Down1", "bos_wht_down1_o", true);
        SET_MOTION_THEN(monkey[3], "Down2", "bos_wht_down2_o", "WAIT");

        constructName(&boss_Dragon_ufoModelName, "bos_drg_ufobody_m");
        constructName(&boss_Dragon_bodyModelName, "bos_drg_body_d_m");
        constructName(&boss_Dragon_keyModelName, "bos_drg_zenmai1_m");
        constructName(&boss_Dragon_ufoWaitName, "bos_drg_taiki1_u_m");
        constructName(&boss_Dragon_bodyWaitName, "bos_drg_taiki1_d_m");
        constructName(&boss_Dragon_keyMotionName, "bos_drg_zenmai1_1_m");
    }
}

/* Called when the game starts. */
void boss_white_constructStatics(void)
{
    boss_white_initStatics(1, 0xFFFF);
}
}

extern "C" {
extern const NameText boss_Dragon_initFlag = { "boss_init" };
extern const NameText boss_Dragon_initFlagAgain = { "boss_init" };
extern const NameText boss_Dragon_leftName = { "Left" };
extern const NameText boss_Dragon_rightName = { "Right" };
}

/* ---- The dragon is created ----------------------------------------------------------------------------------------------- */

inline boss_UFO::boss_UFO(u128 position, const Octaword &name) : boss_bossBase(asName(name), position, ENTITY_BOSS)
{
}

inline void *operator new(u32, void *place) { return place; }

/* matching device: memory, position and name one after the other, with an unused name for the place of the other one on the stack. */
static inline boss_UFO *createUFO()
{
    void *memory = ::operator new(sizeof(boss_UFO));
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
    Octaword unused;
    Octaword name = Octaword_fromText("UFO");
    return new (memory) boss_UFO(position, name);
}

static inline void addPart(boss_PartList &parts, boss_Part *part)
{
    boss_Part **slots = parts.part;
    s32 number = parts.count;
    slots[number] = part;
    parts.count = number + 1;
}

/* An exdb file that is opened. */
struct IntTableFile {
    boss_IntTable *table;
    IntTableFile(const char *file) { boss_IntTable_open(&table, file); }
};

struct FloatTableFile {
    boss_FloatTable *table;
    FloatTableFile(const char *file) { boss_FloatTable_open(&table, file); }
};

/* Stands at the far end of the stage. boss_Dragon_beginDemo makes him begin. */
inline boss_Dragon::boss_Dragon(const Octaword &name)
    : boss_bossBase(asName(name), zeroVector(), ENTITY_BOSS), energy(this), flash(this), resistances(findDamageReceiver(Octaword_fromText("boss1")))
{
    rockPlaces = (boss_IntTable *)configPool_findTable("b_white_DragonStonePutTbl.exdb", Exdbboss_int_tbl_getTypeName());
    rockCounts = IntTableFile("b_white_DragonStoneTbl.exdb").table;
    waitTimes = FloatTableFile("b_white_DragonWaitTbl.exdb").table;
    overheatTimes = FloatTableFile("b_white_DragonOverHeatTime.exdb").table;
    breathTimes = FloatTableFile("b_white_DragonBreathTime.exdb").table;
    f32 fullEnergy = boss_dragonParam->energy;
    addPart(parts, &energy);
    (u128 &)origin = vector(0.0f, 0.0f, 270.0f, 0.0f);
    scenery = 0;
    model = (PuppetModel *)new boss_Puppet(this, (u128 &)origin, vector(0.0f, 0.0f, 1.0f, 0.0f), boss_Dragon_bodyModelName,
                                           boss_Dragon_bodyMotions, 27);
    Puppet_addShapes(model, Octaword_fromText("bos_drg_mark_m"));
    Puppet_addCollision(model, Octaword_fromText("bos_drg_body_d_m"));
    puppetOf(this)->fadeSeconds = 0.2f;
    isFirstTime = false;
    flash.skeleton = boss_Puppet_getModel(model);
    if (getAreaValues()->isMissing(boss_Dragon_initFlag.name))
        isFirstTime = true;
    unknown_7B = false;
    getAreaValues()->set(boss_Dragon_initFlagAgain.name, 1);
    laser = 0;
    boss_Energy_init(&energy, "dragonHP", false, fullEnergy);
    leftKey = new boss_WindUpKey(Octaword(boss_Dragon_leftName.name), this);
    rightKey = new boss_WindUpKey(Octaword(boss_Dragon_rightName.name), this);
    boss_UFO *upper = createUFO();
    upper->model = (PuppetModel *)new boss_Puppet(upper, boss_Dragon_ufoModelName, boss_Dragon_ufoMotions, 27);
    ufo = upper;
    quakeTime = 0.0f;
    puppetOf(this)->unknown_F2 = true;
    puppetOf(upper)->unknown_F2 = true;
    boss_Energy_addToDebugMenu(&energy, this, &debugMenus);
    boss_Attachment_start(&sound8090);
    boss_Dragon_initEffects(this);
    timeSinceWait = 0.0f;
    wall = boss_bossBase_createScenery(this, "default", "cam_wall");
}

/* Called by the manager when everything is there. */
extern "C" void boss_Dragon_beginDemo(boss_Dragon *self)
{
    if (self->bossState == DRAGON_PREPARE) {
        self->unknown_7B = true;
        boss_bossBase_setState(self, DRAGON_DEMO, true);
    }
}

/* Lets the player go when it is in the state 12 (probably held by a sneeze or a cut-in). */
void boss_ManagerWhite::update()
{
    static const KeyText playerKey = { "player" };
    boss_Manager::update();
    PlayerPart *player = (PlayerPart *)getPlayer()->query(playerKey.key);
    if (player && player->getState() == 12)
        boss_releasePlayer();
}

/* With the debug functions: takes away the wall that keeps the player in the stage. */
void boss_ManagerWhite::onDebugCross()
{
    void *solids = getCollisionMeshes();
    CollisionMeshes_remove(solids, Octaword_fromText("col_cam_wall"));
}

extern "C" void boss_IntTable_open(boss_IntTable **out, const char *file)
{
    *out = (boss_IntTable *)configPool_findTable(file, Exdbboss_int_tbl_getTypeName());
}

extern "C" void boss_FloatTable_open(boss_FloatTable **out, const char *file)
{
    *out = (boss_FloatTable *)configPool_findTable(file, Exdbboss_float_tbl_getTypeName());
}

extern "C" const char *boss_WindUpKey_palettes[2];      /* "meka_zenmai_o03", "meka_zenmai_o04" */

/* A closed key that turns slowly. */
inline boss_WindUpKey::boss_WindUpKey(const Octaword &name, boss_Dragon *dragon_)
    : boss_bossBase(asName(name), zeroVector(), ENTITY_BOSS), dragon(dragon_), spin(this)
{
    boss_Puppet *key = new boss_Puppet(this, Octaword_fromText("bos_drg_zenmai1_m"), boss_WindUpKey_motions, 2);
    model = (PuppetModel *)key;
    key->castsShadow = false;
    key->loops = false;
    boss_Puppet_play((PuppetModel *)key, "Close");
    isOpen = false;
    (UnitMatrix &)place = unitMatrix();
    Pulse_start(&spin);
    boss_PaletteFade_init(&glow, boss_Puppet_getModel(model), "meka_zenmai_o", boss_WindUpKey_palettes, 2);
    closesAfterSpin = false;
    canBeHit = false;
}

extern "C" const char *boss_Dragon_stateNames[17];

const char *boss_Dragon::getStateName(s32 state)
{
    if (state < 17)
        return boss_Dragon_stateNames[state];
    return 0;
}

/* ---- The dragon ----------------------------------------------------------------------------------------------------------- */

/* Names all effects and sounds. The numbers behind the names of the effects are the way they follow the dragon (0 not at all, 1 his
 * position, 6 and 8 a point of the model) and which values they take over. */
extern "C" void boss_Dragon_initEffects(boss_Dragon *self)
{
    boss_Effect_init(&self->breath, self, "fx_bs1_DrgBreath", 6, 1);
    boss_Attachment_setNode(&self->breath, "mark_drg_laser");
    /* matching device: a reference, so that the last call does not become a jump. */
    const u128 &breathScale = vector(3.0f, 3.0f, 3.0f, 0.0f);
    boss_Effect_setScale(&self->breath, breathScale);
    boss_Effect_init(&self->breathStart, self, "fx_bs1_DrgBreathPre", 8, 1);
    boss_Attachment_setNode(&self->breathStart, "mark_drg_laser");
    boss_Effect_setScale(&self->breathStart, breathScale);
    self->shake.height = 0.4f;
    self->shake.swings = 1.0f;
    self->shake.seconds = 0.2f;
    self->shake.unknown_48 = 0.0f;
    self->shake.runsWithoutOwner = true;
    boss_Effect_init(&self->stampDust, self, "fx_bs1_DrgFumi1", 1, 1);
    boss_Effect_setScale(&self->stampDust, vector(2.0f, 2.0f, 2.0f, 0.0f));
    boss_Effect_init(&self->downDust, self, "fx_bs1_DrgDown", 1, 1);
    boss_Effect_init(&self->headDust, self, "fx_bs1_DrgDown", 0, 0x10);
    boss_Effect_init(&self->fireStart, self, "fx_bs1_DrgFireSt", 8, 1);
    boss_Effect_init(&self->fireMuzzle, self, "fx_bs1_DrgFireMzl", 8, 1);
    boss_Attachment_setNode(&self->fireStart, "mark_drg_laser");
    boss_Attachment_setNode(&self->fireMuzzle, "mark_drg_laser");
    boss_Effect_init(&self->sneezeWind, self, "fx_bs1_DrgKushami", 8, 1);
    boss_Attachment_setNode(&self->sneezeWind, "mark_drg_laser");
    boss_Effect_setDirection(&self->sneezeWind, vector(0.0f, 0.0f, 1.0f, 0.0f));
    boss_Effect_init(&self->punchDust, self, "fx_bs1_DrgFumi2", 0, 0x10);

    boss_Sound_init(&self->sound8090, self, "BOS8090", 1);
    boss_Sound_init(&self->fireVoice, self, "BOS8001", 1);
    boss_Sound_init(&self->punchVoice1, self, "BOS8003", 1);
    boss_Sound_init(&self->stampVoice, self, "BOS8004", 1);
    boss_Sound_init(&self->breathVoice, self, "BOS8005", 1);
    boss_Sound_init(&self->sound8007, self, "BOS8007", 1);
    boss_Sound_init(&self->punchVoice2, self, "BOS8008", 1);
    boss_Sound_init(&self->painVoice1, self, "BOS8009", 1);
    boss_Sound_init(&self->painVoice2, self, "BOS8010", 1);
    boss_Sound_init(&self->strongPainVoice1, self, "BOS8011", 1);
    boss_Sound_init(&self->strongPainVoice2, self, "BOS8012", 1);
    boss_Sound_init(&self->overheatVoice, self, "BOS8013", 1);
    boss_Sound_init(&self->strongPainVoice3, self, "BOS8014", 1);
    boss_Sound_init(&self->deathVoice, self, "BOS8015", 1);
    boss_Sound_init(&self->sneezeVoice, self, "BOS8016", 1);
    boss_Sound_init(&self->sneezeVoiceEnd, self, "BOS8017", 1);
    boss_Sound_init(&self->laughVoice1, self, "BOS8018", 1);
    boss_Sound_init(&self->laughVoice2, self, "BOS8019", 1);
    boss_Sound_init(&self->laughVoice3, self, "BOS8020", 1);
    boss_Sound_init(&self->sound8021, self, "BOS8021", 1);
    boss_Sound_init(&self->sound8022, self, "BOS8022", 1);
    boss_Sound_init(&self->overheatStartVoice, self, "BOS8023", 1);
    boss_Sound_init(&self->whiteoutVoice, self, "BOS8024", 1);
    boss_Sound_init(&self->sound8025, self, "BOS8025", 1);
    boss_Sound_init(&self->beatenVoice1, self, "BOS8026", 1);
    boss_Sound_init(&self->beatenVoice2, self, "BOS8027", 1);
    boss_Sound_init(&self->sound8028, self, "BOS8028", 1);
    boss_Sound_init(&self->sound8030, self, "BOS8030", 1);
    boss_Sound_init(&self->sound8031, self, "BOS8031", 1);
    boss_Sound_init(&self->moveSound, self, "BOS8100", 0);
    boss_Sound_init(&self->stampSound, self, "BOS8101", 0);
    boss_Sound_init(&self->quakeSound, self, "BOS8102", 0);
    boss_Sound_init(&self->sound8103, self, "BOS8103", 0);
    boss_Sound_init(&self->sound8104, self, "BOS8104", 0);
    boss_Sound_init(&self->breathTurnSound, self, "BOS8105", 0);
    boss_Sound_init(&self->breathSound, self, "BOS8106", 0);
    boss_Sound_init(&self->breathEndSound, self, "BOS8107", 0);
    boss_Sound_init(&self->overheatSound, self, "BOS8108", 0);
    boss_Sound_init(&self->overheatEndSound, self, "BOS8109", 0);
    boss_Sound_init(&self->sound8110, self, "BOS8110", 0);
    boss_Sound_init(&self->sound8111, self, "BOS8111", 0);
    boss_Sound_init(&self->hitSound, self, "BOS8112", 0);
    boss_Sound_init(&self->bodySound, self, "BOS8113", 0);
    boss_Sound_init(&self->explosionSound, self, "BOS8114", 0);
    boss_Sound_init(&self->sneezeSound, self, "whi_kushami", 0);
    boss_Sound_init(&self->noDamageSound, self, "COM3_NonDamageL", 0);
}

inline boss_Dragon::~boss_Dragon() throw()
{
    boss_bossBase_removeScenery(this, wall);
}

/* "target0" is the point where the breath comes from: the camera and the shots of the player aim there. */
bool boss_Dragon::getMatrix(u128 point, Matrix *out)
{
    static const KeyText target = { "target0" };
    if (sameKey(point, target.key)) {
        *(WorldMatrix *)out = boss_getPointMatrix(boss_Puppet_getModel(model), "mark_drg_laser");
        return true;
    }
    return false;
}

/* The player touches shape 0, which is at least the shaking ground (doPreDraw): he takes a hit "bash" without damage. The push for half
 * a second is only one unit per second, so what moves him is his own reaction to "bash" (probably). */
void boss_Dragon::onTouch(Entity *other, s32, s32 shape, u128)
{
    static const KeyText bash = { "bash" };
    if (isAlive(this) && !shape && isPlayer(other)) {
        boss_Drag *push = new boss_Drag(getPlayer(), 0, 0.5f);
        u128 direction = vector(0.0f, 0.0f, 1.0f, 0.0f);
        (u128 &)push->velocity = direction;
        NewHit hit(direction, 0, 0.0f, bash.key, nextSerial());
        other->onHit(this, 0, &hit);
    }
}

/* The same as translationMatrix (boss_matrix.h) for boss_Dragon::doPreDraw, which writes the result to a given place. */
static inline void writeTranslation(TranslationMatrix &out, Vec position)
{
    TranslationMatrix m;
    Matrix_construct(&m);
    Vec w;
    /* matching device: read the constant before the two masked moves define all four numbers. */
    asm("" : "=j"(w) : "r"((u128)vuUnitW));
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(s128)0;
    VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(one, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = (VuDoublewords)x;
    m.z = (VuDoublewords)z;
    out.x = m.x;
    out.y = m.y;
    out.z = m.z;
    out.w = m.w;
}

/* While the ground shakes, enters the ground of the whole stage as shape 0, a box half a unit high: see onTouch. Tells where the monkey is and puts the wall
 * that keeps the player in the stage at its place. */
void boss_Dragon::doPreDraw()
{
    /* matching device: two places on the stack that are used twice. */
    WorldMatrix first, second;
    boss_ColorFlash_apply(&flash);
    f32 start = boss_dragonParam->stageZMax;
    f32 end = boss_dragonParam->stageZMin - 40.0f;
    f32 length = end - start;
    /* matching device: take the absolute value in place before the length is packed. */
    asm("abs.s %0,%0" : "+f"(length));
    f32 middle = (end + start) * 0.5f;
    if (quakeTime > 0.0f) {
        u128 size = vector(100.0f, 0.5f, length, 0.0f);
        UnitMatrix &turn = (UnitMatrix &)first;
        writeUnit(turn, (UnitMatrix &)second);
        collision_addBox(1, (Vec)vector(0.0f, 0.0f, middle, 0.0f), turn, size, this, 0);
        quakeTime -= frameTime;
    }
    if (model && bossState != DRAGON_DEATH && bossState != DRAGON_BEFORE_CLEAR) {
        getPointMatrix(&second, boss_Puppet_getModel(model), "mark_drg_laser");
        Vec place = add((Vec)second.row[3].q, (Vec)vector(0.0f, 10.0f, 20.0f, 0.0f));
        boss_enterMonkey(place, Octaword_fromText("ape_bs1_00"));
    }
    if (wall) {
        ModelCollision_submit(Model_getCollision(wall), this);
        writeTranslation((TranslationMatrix &)first, (Vec)vectorLoaded(0.0f, 0.0f, -5.0f, 0.0f));
        ScaleMatrix scale = scaleMatrix(vector(0.6f, 1.0f, 1.0f, 0.0f));
        Matrix_construct(&second);
        Matrix_multiply(&second, &first, &scale);
        Model_setMatrix(wall, second);
    }
}

/* The punch: in the frame in which it lands it hits the player with a power of 20 if he is within 40 units of a line
 * from 30 units on one side of the dragon to 30 units on the other, 10 units above the ground. */
void boss_Dragon::interact()
{
    if (!punches)
        return;
    FoundShapes found;
    f32 height = 10.0f;
    f32 radius = 40.0f;
    /* matching device: one more use of the height loads it before the position. */
    asm("" : "+f"(radius) : "r"(height));
    const PackedVector &middle = (PackedVector &)position;
    u128 left = (middle + PackedVector(-30.0f, height, 0.0f, 0.0f)).words;
    FoundObjects_constructInCapsule(&found, (middle + PackedVector(30.0f, height, 0.0f, 0.0f)).words, left, radius, this, 4);
    for (s32 i = 0; i < found.count; ++i) {
        if (isPlayer(found.entries[i].object)) {
            f32 power = 20.0f;
            NewHit hit(vectorLateXY(0.0f, 0.0f, 1.0f, 0.0f), 0, power, 0, nextSerial());
            found.entries[i].object->onHit(this, 0, &hit);
        }
    }
    punches = false;
}

/* Takes energy away, but in one frame never more than the power of a single hit. False if nothing was taken. */
static inline bool takeEnergy(boss_Dragon *self, f32 power)
{
    f32 left = self->energy.before - power;
    if (self->energy.energy < left)
        return false;
    self->energy.energy = left;
    return true;
}

static inline bool canBeHit(boss_Dragon *self) { return self->unknown_7B && self->cooldown <= 0.0f; }

/* A hit on a weak point (shape -1 from an open key, shape 15 while he is overheated) takes 40 more than its power, ends the breath and
 * leads to DRAGON_DAMAGE_WAIT. Any other hit only counts while the player wears a costume; then the reaction decides.
 * 0: no effect, 1: it counts, 2: it bounces off. */
s32 boss_Dragon::onHit(Entity *source, s32 shape, const Hit *hit)
{
    if (!boss_isPlayerAlive())
        return 0;
    if (!isAlive(this))
        return 0;
    if (!canBeHit(this))
        return 0;
    boss_HitHistory *history = &hits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 now = hits.next;
    s32 slot = history->next;
    hits.next = now == 7 ? 0 : now + 1;
    (HitWords &)history->hit[slot] = *(const HitWords *)hit;

    if (shape == -1 || (shape == 15 && bossState == DRAGON_OVERHEAT)) {
        if (laser) {
            removeLaser(laser);
            laser = 0;
        }
        f32 power = hit->power + 40.0f;
        if (!takeEnergy(this, power))
            return 2;
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 1.0f, 1.0f);
        cameras_shake(power * 0.05f, 3.0f, power * 0.025f, 0.0f);
        boss_Attachment_stop(&breathSound);
        spinAndCloseKey(leftKey);
        spinAndCloseKey(rightKey);
        boss_bossBase_setState(this, DRAGON_DAMAGE_WAIT, true);
        if (energy.energy / energy.full <= 0.0f)
            boss_bossBase_setState(this, DRAGON_DAMAGE_DEATH, true);
        blinkDelay = 0.2f;
        blinkTime = boss_dragonParam->damageBlinking;
        boss_Attachment_start(&hitSound);
        return 1;
    }

    if (!D_0064991C) {
        boss_Attachment_start(&noDamageSound);
        return 2;
    }
    if (!canBeHit(this))
        return 2;
    if (source == laser)
        return 2;
    f32 power = hit->power;
    boss_HitReaction_hit(&reaction, power);
    if (!takeEnergy(this, power))
        return 1;
    cameras_shake(power * 0.035f, 3.0f, power * 0.025f, 0.0f);
    if (energy.energy / energy.full <= 0.0f) {
        boss_HitReaction_clearReports(&reaction);
        boss_bossBase_setState(this, DRAGON_DAMAGE_DEATH, true);
    } else {
        boss_Attachment_start(&hitSound);
    }
    return 1;
}

/* The model flashes, stronger after a hit with a power from 10. */
void boss_Dragon::onDamage(f32 power)
{
    if (power >= 10.0f)
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.5f, 1.0f);
    else
        boss_ColorFlash_start(&flash, colorFlash_getDamageKeys(), 0.4f, 1.0f);
}

void boss_Dragon::onInterrupt()
{
    boss_Attachment_start(boss_pickSound(0, &painVoice1, &painVoice2, 0, 0, 0));
}

extern "C" {
/* Counters; no function here sets them back when a fight begins. */
extern s32 boss_Dragon_sparkFrames;         /* frames since the last spark of the nearly beaten dragon */
extern s32 boss_Dragon_sparkCount;          /* sparks since the last sound of an explosion */
extern s32 boss_Dragon_explosionFrames;     /* frames since the last explosion of the beaten dragon */
extern s32 boss_LaserWhite_bulletFrames;    /* frames since the last bullet of the breath */
extern f32 boss_Dragon_eyeOffset;           /* -1 to 1: how far the texture of the eyes has moved, one length per second */
void boss_Dragon_stateWait(boss_Dragon *self);
void boss_Dragon_stateCloseAttack(boss_Dragon *self);
void boss_Dragon_stateFarAttack(boss_Dragon *self);
void boss_Dragon_stateBreath(boss_Dragon *self);
void boss_Dragon_stateOverheat(boss_Dragon *self);
void boss_Dragon_stateDamageCounter(boss_Dragon *self);
void boss_Dragon_stateDamageWait(boss_Dragon *self);
void boss_Dragon_stateDamageDeath(boss_Dragon *self);
void boss_Dragon_stateSmallDamage(boss_Dragon *self);
void boss_Dragon_stateBigDamage(boss_Dragon *self);
void boss_Dragon_stateCounter(boss_Dragon *self);
void boss_Dragon_stateDeath(boss_Dragon *self);
void boss_Dragon_stateSneeze(boss_Dragon *self);
void boss_Dragon_stateBeforeClear(boss_Dragon *self);
}

static inline void placeKey(boss_WindUpKey *key, WorldMatrix matrix) { (WorldMatrix &)key->place = matrix; }
static inline void placeUFO(boss_UFO *ufo, WorldMatrix matrix) { (WorldMatrix &)ufo->place = matrix; }

/* Pushes the player back who comes nearer than z = 300 (the dragon stands at 270), moves the parts of the dragon on, runs the
 * state, and lets a spark fly every 27 frames while less than a fifth of the energy is left. */
void boss_Dragon::doUpdate()
{
    u128 player = boss_getPlayerPosition();
    if (LaneOf(player, 2) < 300.0f) {
        u128 now = boss_getPlayerPosition();
        f32 depth = 300.0f - LaneOf(now, 2);
        boss_Drag *push = new boss_Drag(getPlayer(), 0, 0.2f);
        (u128 &)push->velocity = vectorLateXY(0.0f, 0.0f, depth + depth + 10.0f, 0.0f);
    }
    boss_HitReaction_report(&reaction, this);
    boss_PlayerEnergy_watch(&playerEnergy, this);
    WorldMatrix left = boss_getPointMatrix(boss_Puppet_getModel(model), "mark_drg_zenmaiL");
    WorldMatrix right = boss_getPointMatrix(boss_Puppet_getModel(model), "mark_drg_zenmaiR");
    placeKey(leftKey, left);
    placeKey(rightKey, right);
    placeUFO(ufo, getWorldMatrix());

    switch (bossState) {
    case DRAGON_PREPARE:
        break;
    case DRAGON_DEMO:
        switch (activeStep()) {
        case 0:
            boss_switchCamera("battle", 0.0f);
            boss_bossBase_advance(this, BOSS_STEP);
            stepDelay = 0.2f;
            break;
        case 1:
            boss_bossBase_setState(this, DRAGON_WAIT, true);
            break;
        case 2:
            break;
        }
        break;
    case DRAGON_WAIT:
        boss_Dragon_stateWait(this);
        break;
    case DRAGON_CLOSE_ATTACK:
        boss_Dragon_stateCloseAttack(this);
        break;
    case DRAGON_FAR_ATTACK:
        boss_Dragon_stateFarAttack(this);
        break;
    case DRAGON_BREATH:
        boss_Dragon_stateBreath(this);
        break;
    case DRAGON_OVERHEAT:
        boss_Dragon_stateOverheat(this);
        break;
    case DRAGON_DAMAGE_COUNTER:
        boss_Dragon_stateDamageCounter(this);
        break;
    case DRAGON_DAMAGE_WAIT:
        boss_Dragon_stateDamageWait(this);
        break;
    case DRAGON_DAMAGE_DEATH:
        boss_Dragon_stateDamageDeath(this);
        break;
    case DRAGON_SMALL_DAMAGE:
        boss_Dragon_stateSmallDamage(this);
        break;
    case DRAGON_BIG_DAMAGE:
        boss_Dragon_stateBigDamage(this);
        break;
    case DRAGON_COUNTER:
        boss_Dragon_stateCounter(this);
        break;
    case DRAGON_DEATH:
        boss_Dragon_stateDeath(this);
        break;
    case DRAGON_SNEEZE:
        boss_Dragon_stateSneeze(this);
        break;
    case DRAGON_BEFORE_CLEAR:
        boss_Dragon_stateBeforeClear(this);
        break;
    case DRAGON_TEST:
        if (activeStep() == 0) {
            boss_rocksBreak = true;
            boss_Dragon_dropRocks(this);
            boss_bossBase_advance(this, BOSS_STEP);
        }
        break;
    }

    s32 number = Random_int(gameRandom, 0, 4);
    const char *effects[4] = { "fx_bs1_DrgSpark", "fx_bs1_DrgSpark", "fx_bs1_DrgSpark", "fx_bs1_DrgSpark" };
    u8 result[16];
    Octaword effect, name, battle;
    Vec center;
    s32 percent = getEnergyPercent(this);
    if (boss_Dragon_sparkFrames++ >= 26 && percent < 20 && percent > 0) {
        /* somewhere near the dragon, 20 units away, and a little higher and nearer to the player */
        constructName(&name, effects[number]);
        Vec loaded;
        /* matching device: load the position between the two halves of the name. */
        asm("lqc2 %0,%1" : "=j"(loaded) : "m"(position));
        center = loaded;
        effect = name;
        /* matching device: scale the returned vector in vf2. */
        register Vec away asm("vf2") = (Vec)randomDirectionInSpace();
        away = __builtin_mips5900_vmulf(15, away, 20.0f, away);
        Vec place = __builtin_mips5900_vadd(15, center, away, center);
        /* matching device: one register for both zeros. */
        register f32 zero asm("t6") = 0.0f;
        Vec up = (Vec)joinPairs(pair(zero, 20.0f), pair(30.0f, zero));
        place = __builtin_mips5900_vadd(15, place, up, place);
        startEffect(result, effect, (u128)place);
        boss_Dragon_sparkFrames = 0;
        if (++boss_Dragon_sparkCount == 4) {
            boss_Attachment_start(&explosionSound);
            boss_Dragon_sparkCount = 0;
        }
    }

    boss_ColorFlash_update(&flash);
    timeSinceWait += frameTime;
    if (model) {
        boss_Dragon_eyeOffset -= frameTime;
        u128 offset = vectorLateXY(0.0f, boss_Dragon_eyeOffset, 0.0f, 0.0f);
        void *skeleton = boss_Puppet_getModel(model);
        constructName(&name, "mat_drg_eyes");
        Model_setTextureOffset(skeleton, name, 0, offset);
        if (boss_Dragon_eyeOffset >= 1.0f)
            boss_Dragon_eyeOffset -= 1.0f;
        if (boss_Dragon_eyeOffset <= -1.0f)
            boss_Dragon_eyeOffset += 1.0f;
    }
    if (bossState != DRAGON_DEMO && bossState != DRAGON_FAR_ATTACK) {
        getCameraName(&name);
        constructName(&battle, "battle");
        if (sameName(name, battle))
            boss_resetPlayCamera(0.5f);
    }
}

/* The dragon laughs. */
void boss_Dragon::onPlayerHurt()
{
    boss_Attachment_start(boss_pickSound(0, &laughVoice1, &laughVoice2, &laughVoice3, 0, 0));
}

void boss_Dragon::onPlayerBeaten()
{
    boss_Sound *voice = boss_pickSound(0, &beatenVoice1, &beatenVoice2, 0, 0, 0);
    voice->replaces = true;
    boss_Attachment_start(voice);
}

/* The same as openKey with its own flag. */
static inline void openKeyLast(boss_WindUpKey *key)
{
    if (key->isOpen != true) {
        PuppetModel *model = key->model;
        ((boss_Puppet *)model)->paused = false;
        boss_Puppet_play(model, "Open");
        s32 on;
        /* matching device: load the flag again instead of reusing the compared value. */
        asm("li %0,1" : "=r"(on));
        (u8 &)key->isOpen = on;
        key->canBeHit = true;
    }
}

/* A vector with another y. */
static inline u128 withY(u128 v, f32 y)
{
    VuDoublewords xy;
    /* matching device: replace the second word of the vector. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    VuDoublewords zw = __builtin_mips5900_pcpyud((VuDoublewords)v, (VuDoublewords)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

/* A text as a name. matching device: the unused first name keeps the place that it has in the game. */
struct TextName {
    Octaword unused, name;
    TextName(const char *text) { constructName(&name, text); }
};

/* Integers of a std::vector. */
struct WeightList {
    s32 *first, *end, *limit;
};

static inline void shakeCamera(f32 seconds, f32 height) { cameras_shake(height, 30.0f, seconds, 0.0f); }

/* ---- The states of the dragon ---------------------------------------------------------------------------------------------- */

extern "C" {

/* He stamps after 2.1 seconds: the rocks that lie there break, for 0.2 seconds the ground pushes away the player who stands on it, four small
 * enemies are thrown into the stage and new rocks fall. Then he waits as long as b_white_DragonWaitTbl says for his energy
 * and chooses the next attack. */
void boss_Dragon_stateWait(boss_Dragon *self)
{
    f32 seconds = getSeconds(self, self->waitTimes);
    switch (self->activeStep()) {
    case 0: {
        self->attackCount = Random_int(gameRandom, boss_dragonParam->attackNumMin, boss_dragonParam->attackNumMax);
        boss_bossBase_advance(self, BOSS_STEP);
        play(self, "Quake");
        boss_Attachment_start(&self->moveSound);
        boss_Attachment_startAfter(&self->stampSound, 0.8f);
        boss_Attachment_startAfter(&self->stampVoice, 1.8f);
        boss_Attachment_startAfter(&self->quakeSound, 2.0f);
        boss_Attachment_startAfter(&self->stampDust, 2.1f);
        boss_Attachment_startAfter(&self->punchDust, 2.1f);
        /* matching device: a reference, so that the last calls do not become jumps. */
        const u128 &fist = vector(0.0f, 0.0f, 460.0f, 0.0f);
        boss_Effect_setPosition(&self->punchDust, fist);
        boss_HitReaction_setFlinches(&self->reaction, 0);
        boss_HitReaction_setAddsUp(&self->reaction, 0);
        boss_Attachment_start(&self->stampVoice);
        break;
    }
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 2.1f;
        break;
    case 2:
        boss_rocksBreak = true;
        boss_Dragon_shakeStage(self, SHAKE_STAMP);
        boss_Attachment_start(&self->quakeSound);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_throwEnemy("zako0", 1, "zak_gnd_knt", "", 40.0f);
        boss_throwEnemy("zako1", 1, "zak_gnd_knt", "", 40.0f);
        boss_throwEnemy("zako2", 1, "zak_gnd_knt", "", 40.0f);
        boss_throwEnemy("zako3", 1, "zak_gnd_knt", "", 40.0f);
        self->stepDelay = 0.05f;
        break;
    case 3:
        boss_Dragon_dropRocks(self);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = seconds - 2.1f;
        break;
    case 4:
#ifndef VERSION_SCPS_15096
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, 0);
        break;
    case 5:
#endif
        self->timeSinceWait = 0.0f;
        boss_Dragon_chooseNextState(self);
        break;
    }
}

/* A punch. The fist lands after half a second and hits along the whole width of the stage (boss_Dragon::interact). If the player is still
 * near he sneezes afterwards. */
void boss_Dragon_stateCloseAttack(boss_Dragon *self)
{
    s32 step = -1;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    switch (step) {
    case 0: {
        play(self, "Panchi");
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        boss_Attachment_startAfter(&self->stampDust, 0.4f);
        boss_Attachment_startAfter(&self->punchDust, 0.4f);
        /* matching device: a reference, so that the last calls do not become jumps. */
        const u128 &fist = vector(0.0f, 0.0f, 460.0f, 0.0f);
        boss_Effect_setPosition(&self->punchDust, fist);
        boss_Attachment_start(boss_pickSound(0, &self->punchVoice1, &self->punchVoice2, 0, 0, 0));
        boss_HitReaction_setFlinches(&self->reaction, 0);
        boss_HitReaction_setAddsUp(&self->reaction, 0);
        break;
    }
    case 1:
        boss_Dragon_shakeStage(self, SHAKE_PUNCH);
        boss_Attachment_start(&self->stampSound);
        self->punches = true;
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Panchi");
        break;
    case 2: {
        /* matching device: compare with the step itself below, which is 2 here. */
        asm("" : "+r"(step), "+r"(self));
        f32 distance = (s32)boss_getDistanceToPlayer((Vec)(u128 &)self->origin);
        if (step == boss_FloatTable_findLevel(boss_white_openDistanceTable(), 0, distance))
            boss_bossBase_setState(self, DRAGON_SNEEZE, true);
        else
            boss_Dragon_chooseNextState(self);
        break;
    }
    }
}

/* Spits a ball of fire at the place where the player is, 2.25 seconds after the motion began. */
void boss_Dragon_stateFarAttack(boss_Dragon *self)
{
    MatrixMember mouth;
    switch (self->activeStep()) {
    case 0:
        play(self, boss_Dragon_fireMotion);
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Attachment_start(&self->moveSound);
        self->stepDelay = 2.25f;
        boss_Attachment_startAfter(&self->fireStart, 1.5f);
        if (sameName(boss_getCameraName(), Octaword_fromText("scope_camera")))
            boss_switchCamera("battle", 0.5f);
        break;
    case 1:
        (WorldMatrix &)mouth = boss_getPointMatrix(boss_Puppet_getModel(self->model), "mark_drg_laser");
        new boss_FireBall(mouth.row[3].q, (u128 &)getPlayer()->position, self);
        boss_Attachment_start(&self->fireMuzzle);
        boss_Attachment_start(&self->fireVoice);
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, 0);
        break;
    case 2:
        boss_Dragon_chooseNextState(self);
        break;
    }
}

}

/* The laser begins 10 units above the ground at z = 250. */
inline boss_LaserWhite::boss_LaserWhite(const char *name, u128 position)
    : boss_bossBase(asName(TextName(name).name), position, ENTITY_BOSS), effect(EffectHandle::UNSET)
{
    hit.serial = D_006A2F28++;
    s32 none;
    /* matching device: keep the empty value apart from the other -1 constants. */
    asm("" : "=r"(none) : "0"(-1));
    effect.number = none;
    effect.generation = none;
    s32 again;
    /* matching device: build the second empty handle after the first one is stored; leave t6 unused. */
    asm("" : "=r"(again) : "0"(none), "m"(effect) : "t6");
    effect = EffectHandle(again);
    hit.power = 0.0f;
    (u128 &)hit.direction = 0;
    (u128 &)hit.position = 0;
    hit.kind = 0;
}

/* Two motions at once for both parts of the dragon, mixed by turnHead. */
static inline void playPair(boss_Dragon *self, const char *right, const char *left)
{
    boss_Puppet_playPair(self->model, right, left);
    boss_Puppet_playPair(self->ufo->model, right, left);
}

/* From two motions back to a single one. */
static inline void playSingle(boss_Dragon *self, const char *motion)
{
    boss_Puppet_fadeTo(self->model, motion);
    boss_Puppet_fadeTo(self->ufo->model, motion);
}

/* How far the head is turned: 0 is the motion "...R" alone, 1 the motion "...L" alone. */
static inline void turnHead(boss_Dragon *self, f32 weight)
{
    puppetOf(self)->pairWeight = weight;
    puppetOf(self->ufo)->pairWeight = weight;
}

static inline void placeLaser(boss_LaserWhite *laser, u128 position)
{
    (u128 &)laser->origin = position;
    EffectHandle *effect = &laser->effect;
    if (EffectHandle_isAlive(effect)) {
        RunningEffect *running = EffectHandle_placement(effect);
        Vec offset = (Vec)simd_Vector_make(0.0f, 40.0f, -10.0f, 0.0f);
        offset = __builtin_mips5900_vadd(15, (Vec)position, offset, offset);
        running->position = simd_withW((u128)offset, 1.0f);
    }
}

/* The laser follows the mouth, 15 units above the ground. */
static inline void aimLaser(boss_Dragon *self)
{
    WorldMatrix mouth;
    getPointMatrix(&mouth, boss_Puppet_getModel(self->model), "mark_drg_laser");
    placeLaser(self->laser, withY(mouth.row[3].q, 15.0f));
}

/* matching device: a function of its own, for the constant 1 of BOSS_STEP. */
static inline f32 elapsed(boss_Dragon *self, s32 clock) { return boss_bossBase_getTime(self, clock); }

/* The breath, a laser that the head swings from side to side in a sine, there and back in 6.3 seconds, or in 3.1 when less than
 * half of the energy is left. It lasts as long as b_white_DragonBreathTime says. The two keys open when it begins: hit one of them and it ends. Afterwards he
 * overheats (step 11 goes on to the next state). */
extern "C" void boss_Dragon_stateBreath(boss_Dragon *self)
{
    static const KeyText blaze = { " blaze" };
    f32 found = boss_FloatTable_lookUp(self->breathTimes, 0, 1, getEnergyPercent(self));
    f32 seconds = 5.5f;
    f32 zero = 0.0f;
    /* matching device: keep this zero apart from the one in activeStep. */
    asm("" : "+f"(zero));
    if (found != zero)
        seconds = found;
    f32 speed = 1.0f;
    if (self->energy.energy / self->energy.full < 0.5f)
        speed = 2.0f;
    f32 turn = fastSin(elapsed(self, BOSS_STATE) * speed) * 0.5f + 0.5f;

    switch (self->activeStep()) {
    case -1:
        break;
    case 0:
        if (self->laser)
            removeLaser(self->laser);
        self->laser = 0;
        play(self, boss_Dragon_breathMotion);
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Breth");
        boss_Attachment_startAfter(&self->breathVoice, 0.8f);
        boss_Attachment_start(&self->moveSound);
        boss_Cutin_create("UI_wht_cutin1_m", 1, 0.5f);
        boss_Attachment_startAfter(&self->breathStart, 2.0f);
        break;
    case 1:
        playPair(self, "Breth2R", "Breth2L");
        turnHead(self, turn);
        boss_Attachment_start(&self->breathTurnSound);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        turnHead(self, turn);
        if (elapsed(self, BOSS_STEP) >= 0.2f) {
            boss_LaserWhite *laser = new boss_LaserWhite("Laser", vector(0.0f, 10.0f, 250.0f, 0.0f));
            HitFields hit;
            s64 serial = D_006A2F28++;
            Hit_construct((Hit *)&hit, blaze.key, simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), 0, 20.0f, serial);
            (HitWords &)laser->hit = (HitWords &)hit;
            self->laser = laser;
            boss_Attachment_start(&self->breath);
            openKey(self->leftKey);
            openKeyLast(self->rightKey);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 3:
        turnHead(self, turn);
        aimLaser(self);
        if (boss_Puppet_hasPlayed(self->model, 0))
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 4:
        playPair(self, "Breth3R", "Breth3L");
        turnHead(self, turn);
        aimLaser(self);
        boss_Attachment_start(&self->breathSound);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 5:
        turnHead(self, turn);
        aimLaser(self);
        if (elapsed(self, BOSS_STEP) > seconds)
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 6:
        removeLaser(self->laser);
        self->laser = 0;
        playPair(self, "Breth4R", "Breth4L");
        turnHead(self, turn);
        boss_Attachment_start(&self->breathEndSound);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 7:
        turnHead(self, turn);
        if (boss_Puppet_hasPlayed(self->model, 0))
            boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 8: {
        /* the head falls to the ground */
        playSingle(self, "Breth5");
        boss_bossBase_advance(self, BOSS_STEP);
        boss_Effect *dust = &self->headDust;
        boss_Attachment_startAfter(dust, 0.2f);
        boss_Effect_setPosition(dust, vector(0.0f, 0.0f, 340.0f, 0.0f));
        self->stepDelay = 0.3f;
        break;
    }
    case 9:
        boss_Dragon_shakeStage(self, SHAKE_HEAD);
        boss_Attachment_start(&self->bodySound);
        boss_Attachment_stop(&self->breathSound);
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Breth5");
        break;
    case 10:
        play(self, "Overheat0");
        self->awaitedMotion = 0;
        self->awaitsMotion = true;
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 11:
        boss_bossBase_advance(self, BOSS_STATE);
        break;
    }
}

extern "C" {

/* He lies there and can be hit at shape 15 of the model (it is not known which part that is) as long as
 * b_white_DragonOverHeatTime says. Then the keys close and he gets up. */
void boss_Dragon_stateOverheat(boss_Dragon *self)
{
    f32 seconds = getSeconds(self, self->overheatTimes);
    switch (self->activeStep()) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = seconds;
        boss_Attachment_start(&self->overheatStartVoice);
        boss_Attachment_startAfter(&self->overheatVoice, 1.5f);
        boss_Attachment_start(&self->overheatSound);
        boss_HitReaction_setFlinches(&self->reaction, 1);
        boss_HitReaction_setAddsUp(&self->reaction, 1);
        break;
    case 1:
        puppetOf(self)->paused = false;
        closeKey(self->leftKey);
        closeKey(self->rightKey);
        boss_Attachment_start(&self->overheatEndSound);
        play(self, "Overheat2");
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Overheat3");
        break;
    case 2:
        boss_bossBase_setState(self, DRAGON_WAIT, true);
        break;
    }
}

/* A sneeze after a hit, 0.86 seconds after the state began, then the breath. No function begins this state. */
void boss_Dragon_stateDamageCounter(boss_Dragon *self)
{
    f32 reach = boss_dragonParam->sneezeBlowDistance;
    f32 rate = boss_dragonParam->sneezeBlowRate;
    switch (self->activeStep()) {
    case 0:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.15f;
        boss_Attachment_start(&self->painVoice1);
        boss_Attachment_start(&self->bodySound);
        boss_Attachment_startAfter(&self->sneezeWind, 1.0f);
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 2:
        if (boss_bossBase_getTime(self, BOSS_STATE) >= 0.86f) {
            sneeze(self, reach, rate);
            boss_bossBase_advance(self, BOSS_STEP);
        }
        break;
    case 3:
        boss_releasePlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Counter");
        break;
    case 4:
        endFade(self);
        boss_bossBase_setState(self, DRAGON_BREATH, true);
        break;
    }
}

/* After a hit on a weak point he falls down and gets up again. */
void boss_Dragon_stateDamageWait(boss_Dragon *self)
{
    switch (self->activeStep()) {
    case 0: {
        boss_HitReaction *reaction = &self->reaction;
        play(self, "Damage0");
        boss_Sound *voice = boss_pickSound(0, &self->strongPainVoice1, &self->strongPainVoice2, &self->strongPainVoice3, 0, 0);
        voice->replaces = true;
        boss_Attachment_start(voice);
        boss_Attachment_start(&self->bodySound);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.2f;
        self->cooldown = 0.5f;
        boss_HitReaction_setAddsUp(reaction, 0);
        boss_HitReaction_setFlinches(reaction, 0);
        break;
    }
    case 1:
        boss_Attachment_startAfter(&self->shake, 0.35f);
        boss_Attachment_startAfter(&self->downDust, 0.34f);
        boss_Attachment_startAfter(&self->moveSound, 1.0f);
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Damage0");
        break;
    case 2:
        endFade(self);
        boss_bossBase_setState(self, DRAGON_WAIT, true);
        self->unknown_7B = true;
        break;
    }
}

/* A name as characters only. matching device: such a copy keeps the order of the original. */
struct RawName {
    char text[32];
} __attribute__((aligned(16)));

/* The last hit: he falls down in slow motion, with an explosion every eighth frame, and is beaten. */
void boss_Dragon_stateDamageDeath(boss_Dragon *self)
{
    s32 number = Random_int(gameRandom, 0, 4);
    const char *effects[4] = { "fx_bs1_DrgExp", "fx_bs1_DrgExp", "fx_bs1_DrgExp", "fx_bs1_DrgExp" };
    EffectHandle handle(EffectHandle::UNSET);
    if (++boss_Dragon_explosionFrames == 8) {
        /* an explosion of twice the usual size, 30 units away from the dragon and 20 units higher */
        RawName name;
        RawName original;
        constructName((Octaword *)&original, effects[number]);
        name = original;
        Vec position = (Vec)(u128 &)self->position;
        /* matching device: hold the random direction in vf3. */
        register Vec direction asm("vf3") = (Vec)randomDirectionInSpace();
        /* matching device: t7 holds the height and then the scale, t6 the zeros. */
        register f32 size asm("t7") = 20.0f;
        register f32 zero asm("t6") = 0.0f;
        Vec offset = (Vec)vectorLoaded(zero, size, zero, zero);
        direction = __builtin_mips5900_vmulf(15, direction, 30.0f, direction);
        Vec point = __builtin_mips5900_vadd(15, position, direction, position);
        size = 2.0f;
        u128 scale = vectorLoaded(size, size, size, zero);
        point = __builtin_mips5900_vadd(15, point, offset, point);
        startEffectScaled(&handle, (Octaword &)name, (u128)point, scale);
        boss_Dragon_explosionFrames = 0;
    }
    switch (self->activeStep()) {
    case 0: {
        play(self, "Damage0");
        Puppet_setRate(self->model, 0, 0.5f);
        Puppet_setRate(self->ufo->model, 0, 0.5f);
        self->unknown_7B = false;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.2f;
        boss_Attachment_start(&self->explosionSound);
        self->deathVoice.replaces = true;
        boss_Attachment_start(&self->deathVoice);
        screenGhost_start(2.0f, 0.4f);
        boss_LaserWhite *laser = self->laser;
        if (laser) {
            if (EffectHandle_isAlive(&laser->effect))
                EffectHandle_remove(&laser->effect);
            handle.generation = handle.number = -1;
            laser->effect = handle;
            Entity_kill(laser);
            self->laser = 0;
        }
        break;
    }
    case 1:
        boss_Attachment_startAfter(&self->shake, 0.35f);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 2.0f;
        break;
    case 2:
        endFade(self);
        boss_bossBase_setState(self, DRAGON_DEATH, true);
        break;
    }
}

/* A small hit interrupts him. No function begins this state. */
void boss_Dragon_stateSmallDamage(boss_Dragon *self)
{
    switch (self->activeStep()) {
    case 0:
        play(self, "Damage3");
        boss_Attachment_start(&self->strongPainVoice2);
        boss_Attachment_start(&self->bodySound);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.2f;
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Damage3");
        break;
    case 2:
        endFade(self);
        boss_Dragon_chooseNextState(self);
        break;
    }
}

/* The same with a larger motion. No function begins this state either. */
void boss_Dragon_stateBigDamage(boss_Dragon *self)
{
    switch (self->activeStep()) {
    case 0:
        play(self, "Damage1");
        boss_Attachment_start(&self->strongPainVoice2);
        boss_Attachment_start(&self->bodySound);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.2f;
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Damage1");
        break;
    case 2:
        endFade(self);
        boss_Dragon_chooseNextState(self);
        break;
    }
}

/* A sneeze two seconds after the motion began, then DRAGON_WAIT. No function begins this state. */
void boss_Dragon_stateCounter(boss_Dragon *self)
{
    f32 reach = boss_dragonParam->sneezeBlowDistance;
    f32 rate = boss_dragonParam->sneezeBlowRate;
    switch (self->activeStep()) {
    case 0:
        play(self, boss_Dragon_sneezeMotion);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.0f;
        boss_Attachment_startAfter(&self->sneezeWind, 2.0f);
        break;
    case 1:
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 2.0f;
        break;
    case 2:
        sneeze(self, reach, rate);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 3:
        boss_releasePlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Kushami");
        break;
    case 4:
        awaitMotion(self, "Taiki");
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 5:
        boss_bossBase_setState(self, DRAGON_WAIT, true);
        break;
    }
}

/* The end of the dragon: the picture goes white; behind it the monkey appears, the player is moved to a place in front of him, all small enemies
 * and the rocks vanish. If the player is dead when the state begins, nothing of this happens. */
void boss_Dragon_stateDeath(boss_Dragon *self)
{
    switch (self->activeStep()) {
    case 0:
        puppetOf(self)->paused = true;
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.5f;
        /* fallthrough */
    case 1:
        if (!boss_isPlayerAlive()) {
            boss_bossBase_setState(self, DRAGON_PREPARE, true);
        } else {
            screenFade_toWhite(0.5f);
            boss_holdPlayer();
            boss_beginFlagEvent();
            if (self->wall) {
                boss_bossBase_removeScenery(self, self->wall);
                self->wall = 0;
            }
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 0.5f;
            boss_Attachment_start(&self->whiteoutVoice);
            boss_Attachment_stop(&self->breathSound);
        }
        break;
    case 2:
        new boss_White;
        play(self, "Down");
        play(self, "Down");
        boss_pushPlayerTo(vectorLoaded(-20.0f, 0.0f, 400.0f, 0.0f));
        boss_rocksBreak = true;
        Puppet_show(self->leftKey->model, false);
        Puppet_show(self->rightKey->model, false);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.3f;
        break;
    case 3: {
        /* the small figure of the monkey in the upper part of the dragon */
        void *skeleton = boss_Puppet_getModel(self->ufo->model);
        Model_showShape(skeleton, Octaword_fromText("bos_wht_lowpolyShape"), false);
        screenFade_fromWhite(0.5f);
        entities_killKinds(EntityKinds_constructFromFour(ENTITY_ENEMY, 0, 0, 0).bits);
        boss_releasePlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 0.2f;
        break;
    }
    case 4:
        boss_endFlagEvent();
        break;
    }
}

/* The sneeze when the player stands near, or 10 to 30 seconds after the last DRAGON_WAIT. Then the breath. */
void boss_Dragon_stateSneeze(boss_Dragon *self)
{
    f32 reach = boss_dragonParam->sneezeBlowDistance;
    f32 rate = boss_dragonParam->sneezeBlowRate;
    /* matching device: hold the step in t5 through the dispatch. */
    register s32 step asm("t5");
    step = -1;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    switch (step) {
    case 0:
        play(self, boss_Dragon_sneezeMotion);
        boss_bossBase_advance(self, BOSS_STEP);
        self->stepDelay = 2.0f;
        boss_Attachment_startAfter(&self->sneezeWind, 2.0f);
        break;
    case 3:
        boss_bossBase_setState(self, DRAGON_BREATH, true);
        break;
    case 2:
        boss_releasePlayer();
        boss_bossBase_advance(self, BOSS_STEP);
        awaitMotion(self, "Kushami");
        break;
    case 1:
        sneeze(self, reach, rate);
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    }
}

/* Only creates the monkey. No function begins this state. */
void boss_Dragon_stateBeforeClear(boss_Dragon *self)
{
    if (self->activeStep() != 0)
        return;
    new boss_White;
    play(self, "Down");
    play(self, "Down");
    boss_bossBase_advance(self, BOSS_STEP);
}

/* What he does next. If the last DRAGON_WAIT is more than 30 seconds ago (20 below half of the energy, 10 below a quarter) he sneezes.
 * Otherwise the distance of the player decides: row 2 (far away), 1 or 0 (near) of boss_mode_select.exdb gives the weights of punch, sneeze
 * and ball of fire. */
void boss_Dragon_chooseNextState(boss_Dragon *self)
{
    f32 share = self->energy.energy / self->energy.full;
    f32 limit = 30.0f;
    if (!(share >= 0.5f)) {
        limit = 20.0f;
        if (!(share >= 0.25f))
            limit = 10.0f;
    }
    if (limit < self->timeSinceWait) {
        boss_bossBase_setState(self, DRAGON_SNEEZE, true);
        return;
    }

    s32 row = -boss_getDistanceLevel((u128 &)self->origin, boss_getPlayerPosition(), 0);
    /* matching device: keep the negation apart from the sum. */
    asm("" : "+r"(row));
    switch (boss_pickMode(row + 2)) {
    case 0:
        boss_bossBase_setState(self, DRAGON_CLOSE_ATTACK, true);
        break;
    case 1:
        boss_bossBase_setState(self, DRAGON_SNEEZE, true);
        break;
    case 2:
        boss_bossBase_setState(self, DRAGON_FAR_ATTACK, true);
        break;
    }
}

void std_vector_s32_push_back(WeightList *self, const s32 &value);
void std_vector_s32_deallocate(s32 *first, s32 count);

/* Lets up to three rocks fall. The row of b_white_DragonStoneTbl for his energy holds three weights: for three, two and one rock.
 * b_white_DragonStonePutTbl has a row for each pattern: the row of the stage (from 1) for each of the three columns, and the
 * weight of the pattern. The middle column has no rock in the first row. */
void boss_Dragon_dropRocks(boss_Dragon *self)
{
    s32 limits[16], weights[3];
    s32 rows = Exdbboss_int_tbl_getRowCount(self->rockCounts);
    s32 percent = getEnergyPercent(self);
    for (s32 i = 0; i < rows; ++i)
        limits[i] = Exdbboss_int_tbl_getRow(self->rockCounts, i)->value[0];
    s32 level = boss_findLevel(percent, limits, rows);
    boss_readInts(weights, Exdbboss_int_tbl_getRow(self->rockCounts, level)->value + 1, 3);
    s32 count = 3 - boss_pickWeighted(weights, 3);

    rows = Exdbboss_int_tbl_getRowCount(self->rockPlaces);
    WeightList patterns;
    /* matching device: the unused allocator behind the three pointers of the vector. */
    u8 allocator[16] __attribute__((aligned(16)));
    patterns.limit = patterns.end = patterns.first = 0;
    for (s32 i = 0; i < rows; ++i)
        std_vector_s32_push_back(&patterns, Exdbboss_int_tbl_getRow(self->rockPlaces, i)->value[3]);
    s32 pattern = boss_pickWeighted(patterns.first, patterns.end - patterns.first);
    boss_IntRow *places = Exdbboss_int_tbl_getRow(self->rockPlaces, pattern);
    s32 firstColumn = Random_int(gameRandom, 0, 3);
    for (s32 i = 0; i < count; ++i) {
        s32 column = (i + firstColumn) % 3;
        s32 row = boss_readInt(places->value, column) - 1;
        if ((column ^ 1) | row)
            new boss_Rock(column, row);
    }
    std_vector_s32_deallocate(patterns.first, patterns.limit - patterns.first);
}

/* Shakes the camera: boss_ShakeKind. A stamp and a punch also make the ground push for 0.2 seconds. */
void boss_Dragon_shakeStage(boss_Dragon *self, s32 kind)
{
    u8 result[16];
    Octaword effect, name;
    u128 first;
    f32 level = boss_dragonParam->quakeLevel;
    switch (kind) {
    case SHAKE_STAMP:
        self->quakeTime = 0.2f;
        shakeCamera(1.5f, level);
        break;
    case SHAKE_PUNCH:
        self->quakeTime = 0.2f;
        shakeCamera(1.0f, level);
        constructName(&name, "fx_bs1_DrgFootStamp");
        first = name.lo;
        /* matching device: read the first half of the name before the position. */
        asm("" : "+r"(first), "+m"(self->position));
        effect.lo = first;
        effect.hi = name.hi;
        startEffect(result, effect, (u128 &)self->position);
        break;
    case SHAKE_SMALL:
        shakeCamera(0.5f, 0.5f);
        break;
    case SHAKE_HEAD:
        shakeCamera(0.5f, 0.3f);
        break;
    }
}

/* ---- std::vector<int> of the C++ library, for the weights of the patterns of rocks ----------------------------------------------- */

void *malloc(u32);
void free(void *);
void *memmove(void *, const void *, u32);
void *malloc_alloc_oom_malloc(u32 size);          /* memory when malloc has none (probably) */
s32 *std_copy_backward_s32(const s32 *first, const s32 *last, s32 *resultEnd);
}

/* The iterator of the library: a pointer in a class. */
struct WeightIterator {
    s32 *place;
    explicit WeightIterator(s32 *const &p) : place(p) {}
    s32 *const &base() const { return place; }
    WeightIterator &operator++() { ++place; return *this; }
};
static inline s32 operator-(const WeightIterator &a, const WeightIterator &b) { return a.base() - b.base(); }

static inline s32 *copyWeights(const s32 *first, const s32 *last, s32 *result)
{
    memmove(result, first, sizeof(s32) * (last - first));
    return result + (last - first);
}
static inline WeightIterator copyUninitialized(WeightIterator first, WeightIterator last, WeightIterator result)
{
    return WeightIterator(copyWeights(first.base(), last.base(), result.base()));
}
static inline WeightIterator copyBackward(WeightIterator first, WeightIterator last, WeightIterator resultEnd)
{
    return WeightIterator(std_copy_backward_s32(first.base(), last.base(), resultEnd.base()));
}

static inline void *allocateMemory(u32 size)
{
    void *memory = malloc(size);
    if (0 == memory)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}
static inline void freeWeights(s32 *first, u32 count) { if (0 != count) free(first); }
static inline s32 *allocateWeights(u32 count) { return 0 == count ? 0 : (s32 *)allocateMemory(count * sizeof(s32)); }

static inline void construct(s32 *place, const s32 &value)
{
    if (place)
        *place = value;
}

extern "C" {
void std_vector_s32_insert(WeightList *self, WeightIterator place, const s32 &value);

void std_vector_s32_push_back(WeightList *self, const s32 &value)
{
    if (self->end != self->limit) {
        construct(self->end, value);
        ++self->end;
    } else {
        std_vector_s32_insert(self, WeightIterator(self->end), value);
    }
}

/* Puts a value in front of place. A full vector moves to memory of twice the size. */
void std_vector_s32_insert(WeightList *self, WeightIterator place, const s32 &value)
{
    if (self->end != self->limit) {
        construct(self->end, *(self->end - 1));
        ++self->end;
        s32 copy = value;
        copyBackward(place, WeightIterator(self->end - 2), WeightIterator(self->end - 1));
        *place.base() = copy;
    } else {
        const u32 oldCount = self->end - self->first;
        const u32 count = oldCount != 0 ? 2 * oldCount : 1;
        WeightIterator newFirst(allocateWeights(count));
        WeightIterator newEnd(newFirst);
        newEnd = copyUninitialized(WeightIterator(self->first), place, newFirst);
        construct(newEnd.base(), value);
        ++newEnd;
        newEnd = copyUninitialized(place, WeightIterator(self->end), newEnd);
        freeWeights(self->first, self->limit - self->first);
        self->first = newFirst.base();
        self->end = newEnd.base();
        self->limit = newFirst.base() + count;
    }
}

void free(void *memory);       /* frees it */

void std_vector_s32_deallocate(s32 *first, s32 count)
{
    if (count != 0)
        free(first);
}

s32 *std_copy_backward_s32(const s32 *first, const s32 *last, s32 *resultEnd)
{
    s32 count = last - first;
    s32 *result = resultEnd - count;
    memmove(result, first, count * sizeof(s32));
    return result;
}
}

/* ---- Small things for the monkey, the rocks, the keys and the fire --------------------------------------------------------- */

/* The name of an effect. matching device: made in one place and copied to another one. */
extern "C" RawName rawName(const char *text) __asm__("Octaword_fromText");  /* the same function */
static inline RawName effectName(const char *text)
{
    RawName name = rawName(text);
    return RawName(name);
}

/* The same scale in all directions. */
static inline ScaleMatrix scaleMatrixOf(f32 all)
{
    ScaleMatrix m;
    Matrix_construct(&m);
    Vec v = (Vec)simd_Vector_make(all, all, all, 0.0f);
    m.row[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleMatrix result = m;
    m.row[3] = vuUnitW;
    return result;
}

/* translationMatrix (boss_matrix.h) without its reserved register. */
struct TranslationRows {
    VuWords x, y, z;
    VuFloats w;
    TranslationRows() {}
    TranslationRows(const TranslationRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    TranslationRows &operator=(const TranslationRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

template <class Rows, class Row>
static inline __attribute__((always_inline)) Rows makeTranslation(u128 position)
{
    Rows m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(s128)0;
    VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords y = __builtin_mips5900_pcpyud(one, zero);
    VuWords x = __builtin_mips5900_prot3w((VuWords)y);
    VuWords z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (Row)x;
    m.y = (Row)y;
    m.z = (Row)z;
    return Rows(m);
}
static inline TranslationRows translationRows(u128 position) { return makeTranslation<TranslationRows, VuWords>(position); }
static inline TranslationMatrix translationOf(u128 position) { return makeTranslation<TranslationMatrix, VuDoublewords>(position); }

/* One number of a vector, read directly. */
static inline f32 numberOf(u128 v, s32 lane)
{
    u128 shifted;
    f32 number;
    /* matching device: as in LaneOf. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(v));
    asm("sll %0,%1,0" : "=r"(number) : "r"(shifted));
    return number;
}

/* The same. matching device: the vector comes through a register of the vector unit. */
static inline f32 numberOfLoaded(Vec v, s32 lane)
{
    u128 shifted;
    f32 number;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(lane * 4), "r"(v));
    asm("sll %0,%1,0" : "=r"(number) : "r"(shifted));
    return number;
}
extern "C" Vec randomDirection() __asm__("randomDirectionInSpace");  /* the same function */

/* One number of a vector, with a reference in place of the pointer of LaneOf. */
struct NumberIn {
    VectorWords &vector;
    s32 lane;

    NumberIn(u128 &v, s32 number) : vector((VectorWords &)v), lane(number) {}
    operator f32() const { return numberOf(vector.words, lane); }
    u128 operator=(f32 number) const { return vector.words = simd_Vector_with(vector.words, lane, number); }
};

/* The place of a vector and a number in it, as LaneOf without functions. */
struct Lane {
    u128 *vector;
    s32 number;
    Lane() {}
    Lane(u128 *v, s32 n) : vector(v), number(n) {}
};

static inline u128 readVector(const u128 *v) { return *v; }

extern "C" EffectHandle startNamedEffect(const RawName &name, u128 position, u128 scale, u128 direction) __asm__("effects_playAlong");
static inline s32 hitObject(Entity *target, Entity *source, s32 shape, const Hit *hit) { return target->onHit(source, shape, hit); }

static inline u128 normalizedWords(u128 v)
{
    Vec unit = normalized((Vec)v);
    return (u128)unit;
}

/* A place after one frame. */
static inline u128 moved(u128 place, u128 velocity, f32 frameTime)
{
    Vec step = __builtin_mips5900_vmulf(15, (Vec)velocity, frameTime, (Vec)velocity);
    Vec next = __builtin_mips5900_vadd(15, (Vec)place, step, (Vec)place);
    return (u128)next;
}

static inline f32 heightOf(u128 place) { return NumberIn(place, 1); }

/* matching device: a single instruction for the larger number. */
static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Three times the usual size. */
static inline u128 burstSize()
{
    f32 zero = 0.0f;
    f32 size = 3.0f;
    u128 xy;
    /* matching device: one register for x and y, which keeps the zero ahead of it. */
    asm("ppacw %0,%1,%1" : "=r"(xy) : "r"(size));
    return joinPairs((VuWords)xy, pair(size, zero));
}

/* The effect of a ball of fire that bursts. */
static inline void burst(boss_FireBall *self, const char *effect)
{
    effects_playScaled(Octaword_fromText(effect), (u128 &)self->origin, burstSize());
}

extern "C" void Hit_construct(Hit *self, u128 kind, u128 direction, u128 position, f32 power, s64 serial)
{
    self->serial = serial;
    (u128 &)self->direction = direction;
    self->power = power;
    self->kind = kind;
    (u128 &)self->position = position;
}

/* ---- The monkey, the rocks and the fire are created ---------------------------------------------------------------------------- */

extern "C" {
extern const NameText boss_White_redLampTexture = { "pipo_red" };
extern const NameText boss_White_lampTexture = { "pipo" };
}

/* He appears 100 units above the ground in front of the dragon, with a red lamp and stars over his head, and falls. */
inline boss_White::boss_White() : boss_bossBase(asName(Octaword_fromText("White")), (u128)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), ENTITY_BOSS)
{
    boss_Puppet *puppet = new boss_Puppet(this, Octaword_fromText("bos_wht_model"), boss_White_motions, 4);
    model = (PuppetModel *)puppet;
    Puppet_addShapes(model, Octaword_fromText("bos_wht_model"));
    Puppet_addCollision(model, Octaword_fromText("bos_wht_model"));

    (u128 &)origin = (u128)m2c_ee_vec4_bits(0.0f, 100.0f, 400.0f, 0.0f);
    (u128 &)direction = (u128)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
    (u128 &)scale = (u128)m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
    boss_Effect_init(&lamp, this, "fx_ape_LampRed", 8, 8);
    boss_Attachment_setNode(&lamp, "mark_wht_pipo");
    boss_Sound_init(&damageVoice, this, "BOS8030", 1);
    boss_Sound_init(&dizzySound, this, "COM2_Saru_PiyoPiyo", 0);
    dizzySound.atOwner = false;
    boss_Attachment_start(&dizzySound);
    boss_DizzyStars_init(&stars, this, "mark_wht_pipo", unitMatrix());
    boss_DizzyStars_show(&stars, 1);
    boss_Attachment_start(&lamp);
    {
        NameText off, on;
        off.name.lo = boss_White_redLampTexture.name.lo;
        off.name.hi = boss_White_redLampTexture.name.hi;
        on.name.lo = boss_White_lampTexture.name.lo;
        on.name.hi = boss_White_lampTexture.name.hi;
        Puppet_replaceTexture(model, on.name, off.name);
    }
    boss_bossBase_setState(this, WHITE_FALL, true);
    netOffset = (u128)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
}

/* Puts a rock above its place, at a height and with a time of the fall that are drawn between the limits of the table. */
inline boss_Rock::boss_Rock(s32 column, s32 row) : boss_bossBase(asName(Octaword_fromText("Rock")), zeroVector(), ENTITY_BOSS)
{
    s32 side = 0;
    boss_rocksBreak = false;
    scenery = boss_bossBase_createScenery(this, "default", "boss1a_iwa1");
    f32 x = (column - 1) * boss_dragonParam->rockIntervalX;
    f32 z = row * boss_dragonParam->rockIntervalZ + boss_dragonParam->rockStartLine;
    fallTime = 0.0f;
    maxHeight = 0.0f;
    /* it would come from the side, but both distances are 0 */
    f32 awayX = Random_float(gameRandom, 0.0f, 0.0f);
    f32 awayZ = Random_float(gameRandom, 0.0f, 0.0f);
    switch (column) {
    case 0:
        break;
    case 1:
        side = Random_int(gameRandom, 0, 2);
        break;
    case 2:
        side = 1;
        break;
    }

    f32 time = Random_float(gameRandom, boss_dragonParam->rockTimeMin, boss_dragonParam->rockTimeMax);
    f32 peak = Random_float(gameRandom, boss_dragonParam->rockHeightMin, boss_dragonParam->rockHeightMax);
    Throw fall;
    fall.start = 0.0f;
    fall.gravity = 0.0f;
    fall.speed = 0.0f;
    fall.peak = peak;
    fall.time = time;
    fall.end = 0.0f;
    fall.gravity = boss_dragonParam->rockGravity;
    boss_Throw_solve(&fall, 0);
    /* matching device: the flag gets its 1 from a variable. */
    s32 on = 1;
    (u8 &)unknown_79 = on;
    unknown_148 = 1.0f;
    switch (side) {
    case 0: {
        u128 speed = vector(-awayX / time, fall.speed, -awayZ / time, 0.0f);
        u128 place = vector(x + awayX, fall.start, z + awayZ, 0.0f);
        (u128 &)origin = place;
        velocity = speed;
        break;
    }
    case 1: {
        u128 speed = vector(awayX / time, fall.speed, awayZ / time, 0.0f);
        u128 place = vector(x - awayX, fall.start, z - awayZ, 0.0f);
        (u128 &)origin = place;
        velocity = speed;
        break;
    }
    }

    boss_Effect_init(&heating, this, "fx_bs1_DrgStoneHeating", 1, 0x21);
    boss_Effect_setDirection(&heating, vector(0.0f, 0.0f, 1.0f, 0.0f));
    boss_Effect &effect = heating;
    heating.usesOffset = true;
    u128 way = vector(0.0f, 10.0f, -10.0f, 0.0f);
    WorldMatrix offset, m;
    /* matching device: reserve vf1 for the last row before the call. */
    register Vec w asm("vf1");
    asm("" : "=j"(w));
    Matrix_construct(&m);
    w = __builtin_mips5900_vmove(7, (Vec)way, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(u128)0;
    VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    VuDoublewords yAxis = __builtin_mips5900_pcpyud(one, zero);
    VuWords xAxis = __builtin_mips5900_prot3w((VuWords)yAxis);
    VuWords zAxis = __builtin_mips5900_prot3w(xAxis);
    m.row[1].q = (u128)yAxis;
    m.row[3].q = (u128)w;
    m.row[0].q = (u128)xAxis;
    m.row[2].q = (u128)zAxis;
    offset.row[0].q = m.row[0].q;
    offset.row[1].q = m.row[1].q;
    offset.row[2].q = m.row[2].q;
    offset.row[3].q = m.row[3].q;
    if (!heating.offset) {
        WorldMatrix *matrix = (WorldMatrix *)::operator new(sizeof(WorldMatrix));
        Matrix_construct(matrix);
        heating.offset = matrix;
    }
    *effect.offset = offset;
    boss_Sound_init(&fallSound, this, "BOS8103", 0);
    boss_Sound_init(&landingSound, this, "BOS8104", 0);
    boss_Attachment_start(&fallSound);
    push = 0.0f;
}

/* Flies to a place up to fireErrorRate beside the target, and reaches it after fireTime seconds. */
inline boss_FireBall::boss_FireBall(u128 position, u128 target, boss_Dragon *dragon_)
    : boss_bossBase(asName(Octaword_fromText("FireBall")), position, ENTITY_BOSS), dragon(dragon_)
{
    u128 *velocityPlace = &velocity;
    f32 error = boss_dragonParam->fireErrorRate;
    f32 time = boss_dragonParam->fireTime;
    Vec away = randomDirection();
    Vec way = __builtin_mips5900_vmulf(15, away, error, away);
    way = __builtin_mips5900_vadd(15, (Vec)target, way, way);
    way = __builtin_mips5900_vsub(15, way, (Vec)position, way);
    *velocityPlace = (u128)__builtin_mips5900_vmulf(15, way, 1.0f / time, way);

    Throw flight;
    flight.start = 0.0f;
    flight.peak = 0.0f;
    flight.time = 0.0f;
    flight.speed = 0.0f;
    flight.gravity = 0.0f;
    flight.end = 0.0f;
    Lane source(&position, 1);
    flight.time = boss_dragonParam->fireTime;
    flight.gravity = boss_dragonParam->fireGravity;
    flight.start = numberOfLoaded((Vec)*source.vector, source.number);
    boss_Throw_solve(&flight, 1);
    f32 speed = flight.speed;
    Lane upward;
    upward.vector = velocityPlace;
    upward.number = 1;
    *velocityPlace = simd_Vector_with(*velocityPlace, upward.number, speed);

    for (s32 i = 0; i < 3; ++i) {
        boss_Effect_init(&fire[i], this, "fx_bs1_DrgFire", 1, 1);
        boss_Effect_setScale(&fire[i], vector(3.0f, 3.0f, 3.0f, 0.0f));
        boss_Attachment_setStopsWithIt(&fire[i], 1);
    }
    boss_Attachment_start(&fire[0]);
    boss_Attachment_startAfter(&fire[1], 0.5f);
    boss_Attachment_startAfter(&fire[2], 1.0f);
    boss_Sound_init(&flySound, this, "BOS8110", 0);
    boss_Sound_init(&burstSound, this, "BOS8111", 0);
    boss_Attachment_start(&flySound);
    flySound.atOwner = false;
}

/* ---- The laser ----------------------------------------------------------------------------------------------------------------- */

/* Starts the effect, nine times its size and pointing down and forward; then every fifth frame a bullet that pushes and heats rocks and hits
 * the player. */
void boss_LaserWhite::doUpdate()
{
    switch (activeStep()) {
    case 0:
        effect = startNamedEffect(effectName("fx_bs1_DragonBreath1"),
                               addWords((u128 &)origin, vector(0.0f, 50.0f, 80.0f, 0.0f)), vector(9.0f, 9.0f, 9.0f, 0.0f),
                               normalizedWords(vector(0.0f, -1.0f, 1.0f, 0.0f)));
        boss_bossBase_advance(this, BOSS_STEP);
        stepDelay = 0.15f;
        break;
    case 1:
        if (++boss_LaserWhite_bulletFrames == 5) {
            Bullet_create((const Octaword &)rawName("red_brath"), "red_brath", addWords((u128 &)origin, vector(0.0f, -7.0f, 5.0f, 0.0f)),
                                         vector(0.0f, 0.0f, 1.0f, 0.0f), this);
            boss_LaserWhite_bulletFrames = 0;
        }
        break;
    case 2:
        break;
    }
}

void boss_LaserWhite::onKill()
{
    boss_bossBase_releaseModels(this);
}

/* ---- The keys ------------------------------------------------------------------------------------------------------------------- */

/* The rotation about the y axis. */
static inline WorldMatrix rotationY(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 s = fastSin(radians);
    f32 c = fastCos(radians);
    u128 x = vector(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), z = simd_Vector_make(s, 0.0f, c, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

WorldMatrix boss_WindUpKey::getWorldMatrix()
{
    return place * rotationY(spin.angle) * scaleMatrixOf(spin.scale);
}

/* Hands the hit on to the dragon as a hit on his weak point, with an effect if it counted. */
s32 boss_WindUpKey::onHit(Entity *source, s32, const Hit *hit)
{
    if (!isAlive(this))
        return 0;
    s32 result = dragon->onHit(source, -1, hit);
    s32 failed = result ^ 1;
    if (failed == 0) {
        effects_playAt((const Octaword &)effectName("fx_zak_Kill"), place.row[3].q);
        playWeakPointHit((u128 &)origin, readVector((const u128 *)&hit->direction), 3.0f, 3.0f);
    }
    return result;
}

void boss_WindUpKey::doPreDraw()
{
    (u128 &)origin = place.row[3].q;
    if (canBeHit)
        collision_addBox(4, (Vec)place.row[3].q, unitMatrix(), vector(30.0f, 20.0f, 20.0f, 0.0f), this, 0);
}

void boss_WindUpKey::doUpdate()
{
    boss_PaletteFade_update(&glow);
    Pulse_update(&spin);
    if (closesAfterSpin == true && spin.state == 1) {
        boss_Puppet_play(model, "Close");
        closesAfterSpin = false;
    }
}

/* ---- The monkey ----------------------------------------------------------------------------------------------------------------- */

extern "C" const char *boss_White_stateNames[1];

const char *boss_White::getStateName(s32 state)
{
    if (state <= 0)
        return boss_White_stateNames[state];
    return 0;
}

/* The place of the monkey plus his way to the net. */
WorldMatrix boss_White::getWorldMatrix()
{
    return translationOf((u128 &)origin) * translationOf(netOffset) * boss_makeLookMatrix(direction) * scaleMatrix((u128 &)scale);
}

void boss_White::onKill()
{
    boss_bossBase_releaseModels(this);
    boss_Attachment_stop(&lamp);
    boss_Attachment_stop(&dizzySound);
    boss_DizzyStars_show(&stars, 0);
}

/* Enters the shape for the net and tells where the monkey is. */
void boss_White::doPreDraw()
{
    collision_addBox(8, (Vec)(u128 &)origin, unitMatrix(), vector(10.0f, 20.0f, 10.0f, 0.0f), this, 0);
    Vec place = add((Vec)(u128 &)origin, (Vec)vector(0.0f, 5.0f, 0.0f, 0.0f));
    boss_enterMonkey(place, Octaword_fromText("ape_bs1_00"));
}

extern "C" {
void boss_White_stateCaught(boss_White *self);
void boss_White_stateFall(boss_White *self);
void boss_Rock_stateFall(boss_Rock *self);
}

void boss_White::doUpdate()
{
    switch (bossState) {
    case WHITE_CAUGHT:
        boss_White_stateCaught(this);
        break;
    case WHITE_FALL:
        boss_White_stateFall(this);
        break;
    }
    boss_DizzyStars_update(&stars);
}

/* A hit only makes him cry out. */
s32 boss_White::onHit(Entity *, s32, const Hit *hit)
{
    boss_HitHistory *history = &hits;
    if (!isAlive(this))
        return 0;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 now = hits.next;
    s32 slot = history->next;
    hits.next = now == 7 ? 0 : now + 1;
    (HitWords &)history->hit[slot] = *(const HitWords *)hit;
    boss_Puppet_play(model, "Damage");
    boss_Attachment_start(&damageVoice);
    return 1;
}

/* The part "monkey": how the net sees him. */
void *boss_White::query(u128 part)
{
    static const KeyText monkey = { "monkey" };
    if (sameKey(part, monkey.key))
        return boss_isMonkeyPartHidden() ? 0 : (boss_MonkeyPart *)this;
    return 0;
}

void *boss_White::getProfile()
{
    static const NameText profile = { "ape_bs1_00" };
    Octaword name = profile.name;
    void *table = configPool_findTable("monkeyprofile.exdb", ExdbMonkeyProfile_getTypeName());
    return ExdbMonkeyProfile_findRow(table, name);
}

s32 boss_White::getMonkeyValue04()
{
    return 2;
}

f32 boss_White::getMonkeyValue08()
{
    return -1.0f;
}

f32 boss_White::getMonkeyValue0C()
{
    return -1.0f;
}

void boss_White::onMonkey14()
{
}

s32 boss_White::getMonkeyValue18()
{
    return 0;
}

void boss_White::onMonkey1C()
{
}

/* The net has him: he is drawn in another way (13), and the collection gets him. */
void boss_White::onCaught()
{
    boss_bossBase_setState(this, WHITE_CAUGHT, true);
    Puppet_setContext(model, 13);
    boss_markMonkey(Octaword_fromText("ape_bs1_00"));
}

/* Keeps him 2 units below the net that takes him along. */
void boss_White::followNet(u128 key, const WorldMatrix *net)
{
    static const KeyText getyou = { "getyou" };
    if (sameKey(key, getyou.key) && bossState == WHITE_CAUGHT) {
        Vec way;
        way = __builtin_mips5900_vsub(15, (Vec)net->row[3].q, (Vec)(u128 &)origin, way);
        way = __builtin_mips5900_vsub(15, way, (Vec)vectorLateXY(0.0f, 2.0f, 0.0f, 0.0f), way);
        netOffset = (u128)way;
    }
}

extern "C" {

/* Caught: for 0.3 seconds he stretches and shrinks like jelly, from 0.9 seconds on he becomes thin and long, turns and is gone after 1.3 seconds. */
void boss_White_stateCaught(boss_White *self)
{
    f32 time = boss_bossBase_getTime(self, BOSS_STATE);
    if (time < 0.3f) {
        f32 angle = fastSin(time * 5.235987f) * 6.2831855f;
        f32 width = 1.25f - fastCos(angle) * 0.25f;
        f32 height = fastCos(angle) * 0.25f + 0.75f;
        /* matching device: a reference, so that the last call does not become a jump. */
        const u128 &stretched = vector(width, height, width, 1.0f);
        (u128 &)self->scale = stretched;
    } else if (time < 0.9f) {
        VuWords pairOfOnes;
        /* matching device: one pair of numbers for both halves. */
        asm("ppacw %0,%1,%2" : "=r"(pairOfOnes) : "r"(1.0f), "r"(1.0f));
        (u128 &)self->scale = joinPairs(pairOfOnes, pairOfOnes);
    } else if (time < 1.3f) {
        Puppet_setContext(self->model, 11);
        f32 angle = (time - 0.9f) * 3.9269905f;
        f32 side = fastCos(angle);
        f32 width = side * side * 0.5f;
        f32 upright = fastCos(angle);
        f32 height = 4.0f - upright * upright * 3.0f;
        (u128 &)self->scale = vector(width, height, width, 1.0f);
        Puppet_setAngle(self->model, (1.0f - fastCos(angle)) * 25.132742f);
        (u128 &)self->direction = puppetOf(self)->heading;
    } else {
        Entity_kill(self);
    }
}

/* Falls from a height of 100 units, with 400 units per second squared. */
void boss_White_stateFall(boss_White *self)
{
    s32 step = -1;
    /* matching device: the two addresses are formed before the switch. */
    u128 *velocity = &self->velocity;
    u128 *place = (u128 *)&self->origin;
    if (!self->awaitsMotion && !(self->stepDelay > 0.0f))
        step = self->step;
    switch (step) {
    case 0:
        self->velocity = vector(0.0f, 0.0f, 0.0f, 0.0f);
        (u128 &)self->origin = vector(0.0f, 100.0f, 400.0f, 0.0f);
        boss_Puppet_play(self->model, "Down1");
        boss_bossBase_advance(self, BOSS_STEP);
        break;
    case 1: {
        f32 frameTime = self->frameTime;
        (u128 &)self->origin = moved((u128 &)self->origin, self->velocity, frameTime);
        Lane upward(velocity, 1);
        Lane before(velocity, 1);
        self->velocity = simd_Vector_with(self->velocity, upward.number, numberOf(self->velocity, before.number) - frameTime * 400.0f);
        Lane height(place, 1);
        if (numberOf((u128 &)self->origin, height.number) <= 0.0f) {
            boss_Puppet_play(self->model, "Down2");
            boss_bossBase_setState(self, WHITE_WAIT, true);
        }
        break;
    }
    case 2:
        break;
    }
}
}

/* ---- The rocks ----------------------------------------------------------------------------------------------------------------- */

/* The point "target0" is far below the ground, so that nothing aims at a rock. */
bool boss_Rock::getMatrix(u128 point, Matrix *out)
{
    static const KeyText target = { "target0" };
    if (sameKey(point, target.key)) {
        *(TranslationRows *)out = translationRows(vectorLateXY(0.0f, -1000.0f, 0.0f, 0.0f));
        return true;
    }
    return false;
}

/* A matrix. matching device: rows of different types keep the order of the copies. */
struct MixedRows {
    u128 x;
    VuWords y;
    u128 z;
    Vec w;
};

/* On the ground it is a solid shape for the bullets of the breath. The round shadow lies below it at a height of 0. */
void boss_Rock::doPreDraw()
{
    /* matching device: two places on the stack that are used twice. */
    MixedRows turn, unit;
    (u128 &)position = (u128 &)origin;
    if (bossState == ROCK_LIES) {
        u128 size = vectorLoaded(10.0f, 10.0f, 10.0f, 0.0f);
        Matrix_construct(&unit);
        {
            VuDoublewords zero = (VuDoublewords)(s128)0;
            VuDoublewords w = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
            unit.w = (Vec)w;
            VuDoublewords y = __builtin_mips5900_pcpyud(w, zero);
            unit.y = (VuWords)y;
            VuWords x = __builtin_mips5900_prot3w((VuWords)y);
            unit.x = (u128)x;
            VuWords z = __builtin_mips5900_prot3w(x);
            unit.z = (u128)z;
        }
        turn.x = unit.x;
        turn.y = unit.y;
        turn.z = unit.z;
        turn.w = unit.w;
        Vec above = (Vec)vectorLoaded(0.0f, 10.0f, -10.0f, 0.0f);
        Vec place = __builtin_mips5900_vadd(15, (Vec)(u128 &)origin, above, (Vec)(u128 &)origin);
        collision_addBox(4, place, (const UnitMatrix &)turn, size, this, 0);
    }

    u128 ground = (u128 &)origin;
    LaneOf(ground, 1) = 0.0f;
    u128 place = ground;
    Matrix_construct(&turn);
    {
        Vec w;
        /* matching device: reserve a register. The two moves write all four numbers. */
        asm("" : "=j"(w));
        w = __builtin_mips5900_vmove(7, (Vec)place, w);
        w = __builtin_mips5900_vmove(8, vuUnitW, w);
        VuDoublewords zero = (VuDoublewords)(s128)0;
        VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
        VuDoublewords y = __builtin_mips5900_pcpyud(one, zero);
        VuWords x = __builtin_mips5900_prot3w((VuWords)y);
        VuWords z = __builtin_mips5900_prot3w(x);
        turn.w = w;
        unit.w = turn.w;
        turn.x = (u128)x;
        unit.x = turn.x;
        turn.y = (VuWords)y;
        unit.y = turn.y;
        turn.z = (u128)z;
        unit.z = turn.z;
    }
    shadow_addAt(&unit, 15.0f, 1.0f);
}

/* Glows from a push of 20 until it is down to 10, slides away from the dragon while bullets push it, and breaks behind z = 680 or when the
 * dragon stamps. */
void boss_Rock::doUpdate()
{
    Lane depth;
    u8 result[16] __attribute__((aligned(16)));
    Octaword name;
    Lane height;
    u128 place;
    if (push >= 20.0f) {
        if (isHot == false) {
            boss_Attachment_start(&heating);
            isHot = true;
        }
    }
    if (push <= 10.0f) {
        if (isHot == true) {
            boss_Attachment_stop(&heating);
            isHot = false;
        }
    }
    switch (bossState) {
    case ROCK_FALLS:
        boss_Rock_stateFall(this);
        break;
    case ROCK_LIES: {
        depth.vector = (u128 *)&origin;
        depth.number = 2;
        if (simd_Vector_get(*depth.vector, depth.number) > 680.0f) {
            boss_Attachment_stop(&heating);
            constructName(&name, "fx_bs1_DrgStoneBreak");
            u128 base = (u128 &)origin;
            Vec offset = (Vec)simd_Vector_make(0.0f, 10.0f, 0.0f, 0.0f);
            u128 point = (u128)__builtin_mips5900_vadd(15, (Vec)base, offset, offset);
            u128 size = simd_Vector_make(1.5f, 1.5f, 1.5f, 0.0f);
            u128 up = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
            /* matching device: form the first argument before the second one. */
            register void *out asm("a0") = result;
            register Octaword *effect asm("a1") = &name;
            asm("" : "+r"(effect) : "r"(out));
            startEffectAlong(out, *effect, point, size, up);
            scenery->visible = false;
            boss_bossBase_setState(this, ROCK_BROKEN, true);
        }
        Vec step = (Vec)simd_Vector_make(0.0f, 0.0f, push * frameTime, 0.0f);
        Vec now = (Vec)(u128 &)origin;
        (u128 &)origin = (u128)__builtin_mips5900_vadd(15, now, step, now);
        push *= 0.9f;
        break;
    }
    case ROCK_BROKEN:
        break;
    }
    place = (u128 &)position;
    height.vector = &place;
    height.number = 1;
    if (numberOf(*height.vector, height.number) <= -2000.0f)
        Entity_kill(this);
    if (boss_rocksBreak) {
        boss_Attachment_stop(&heating);
        Entity_kill(this);
        constructName(&name, "fx_bs1_DrgStoneBreak");
        startEffect(result, name, (u128 &)origin);
    }
}

/* Entity::onHit as a plain function. */
typedef s32 (*OnHit)(Entity *self, Entity *source, s32 shape, const Hit *hit);

/* While it falls it hits everything within 10 units with a power of 20. */
void boss_Rock::interact()
{
    if (bossState == ROCK_FALLS) {
        FoundShapes found;
        HitFields hit;
        FoundObjects_constructInSphere(&found, (u128 &)origin, 10.0f, this, 4);
        for (s32 i = 0; i < found.count;) {
            /* matching device: add the offset before the start of the list. */
            FoundShape *entry = (FoundShape *)(i * 8 + (u32)found.entries);
            Entity *target = entry->object;
            Vec away = normalized(subtract(target->position, position));
            hit.position = 0;
            hit.kind = 0;
            s32 shape = entry->shape;
            /* matching device: read the table of virtual functions before the hit is complete. */
            const OnHit *functions = *(const OnHit **)target;
            ++i;
            hit.direction = (u128)away;
            u64 serial = D_006A2F28++;
            hit.serial = serial;
            hit.power = 20.0f;
            functions[6](target, this, shape, (const Hit *)&hit);
        }
    }
}

/* Moves with gravity until a ray meets the ground. */
extern "C" void boss_Rock_stateFall(boss_Rock *self)
{
    NumberIn(self->velocity, 1) = NumberIn(self->velocity, 1) + -boss_dragonParam->rockGravity * self->frameTime;
    self->fallTime += self->frameTime;
    self->maxHeight = larger(NumberIn((u128 &)self->origin, 1), self->maxHeight);
    u128 from = (u128 &)self->origin;
    u128 speed = self->velocity;
    Vec to = add((Vec)from, scaled((Vec)speed, self->frameTime));
    RayHit hit = LineHit_construct(from, (u128)to, self, 0, 0);
    if (hit.hit) {
        (u128 &)self->origin = hit.point;
        boss_bossBase_setState(self, ROCK_LIES, true);
        effects_playAt(Octaword_fromText("fx_bs1_DrgStoneLanding"), (u128 &)self->origin);
        boss_Attachment_start(&self->landingSound);
    } else {
        f32 frameTime = self->frameTime;
        Vec step = scaled((Vec)self->velocity, frameTime);
        Vec next = add((Vec)(u128 &)self->origin, step);
        (u128 &)self->origin = (u128)next;
    }
}

/* Whether two keys are the same, with the packed masks tested in another way. */
static inline s32 equalKeys(u128 a, u128 b)
{
    typedef short Halves __attribute__((vector_size(16)));
    VuWords mask = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    u64 inverted = ~bits;
    s32 same;
    /* matching device: test the inverted mask with sltiu. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inverted));
    return same;
}

/* A name to compare with that of an object. */
struct RockHitName {
    u128 lo, hi;
    RockHitName(const RockHitName &other) : lo(other.lo), hi(other.hi) {}
    bool isNameOf(const Entity *object) const { return equalKeys(object->name.lo, lo) && equalKeys(object->name.hi, hi); }
};
extern "C" RockHitName rockHitName(const char *text) __asm__("Octaword_fromText");

/* A bullet of the breath (the object "red_brath") pushes it. */
s32 boss_Rock::onHit(Entity *source, s32, const Hit *)
{
    if (!isAlive(this))
        return 0;
    RockHitName bullet = rockHitName("red_brath");
    f32 zero = 0.0f;
    f32 most = 60.0f;
    s32 different = bullet.isNameOf(source) ^ 1;
    /* matching device: keep the inverted test apart from the branch. */
    asm("" : "+r"(different));
    if (different)
        return 0;
    f32 sum = push + 10.0f;
    f32 value = (sum >? zero) <? most;
    /* matching device: keep the sum apart from the limited number. */
    asm("" : "+f"(value) : "f"(sum));
    push = value;
    return 1;
}

void boss_Rock::onKill()
{
    boss_bossBase_releaseModels(this);
}

/* ---- The ball of fire ------------------------------------------------------------------------------------------------------------ */

/* Flies on and bursts at the stage: with another effect below 10 units than at a wall. */
void boss_FireBall::doUpdate()
{
    NumberIn(velocity, 1) = NumberIn(velocity, 1) + -boss_dragonParam->fireGravity * frameTime;
    u128 &place = (u128 &)origin;
    u128 from = place;
    u128 speed = velocity;
    Vec to = add((Vec)from, scaled((Vec)speed, frameTime));
    place = (u128)to;
    RayHit hit = LineHit_constructThick(from, (u128)to, dragon, 0, 0, boss_dragonParam->fireColRadius);
    if (hit.hit) {
        if (NumberIn(place, 1) < 10.0f)
            burst(this, "fx_bs1_DrgFireExp");
        else
            burst(this, "fx_bs1_DrgFireAtari");
        boss_Attachment_start(&burstSound);
        Entity_kill(this);
    } else if (heightOf((u128 &)position) <= -2000.0f) {
        Entity_kill(this);
    }
}

/* Hits everything on the way of this frame except the dragon, with a power of 20, and is gone then. */
void boss_FireBall::interact()
{
    static const KeyText flame = { "flame" };
    FoundShapes found;
    FoundObjects_constructInCapsule(&found, (u128 &)origin, moved((u128 &)origin, velocity, frameTime), boss_dragonParam->fireColRadius, dragon, 4);
    for (s32 i = 0; i < found.count; ++i) {
        NewHit hit(vectorLateXY(0.0f, 0.0f, 1.0f, 0.0f), 0, 20.0f, flame.key, nextSerial());
        hitObject(found.entries[i].object, this, found.entries[i].shape, &hit);
        effects_playScaled(Octaword_fromText("fx_bs1_DrgFireAtari"), (u128 &)origin, vectorLateXY(3.0f, 3.0f, 3.0f, 0.0f));
    }
    if (found.count) {
        boss_Attachment_start(&burstSound);
        Entity_kill(this);
    }
}

void boss_FireBall::onKill()
{
    boss_bossBase_releaseModels(this);
}

/* The same as translationMatrix (boss_matrix.h) with the rows as integers, the position last. */
static inline WorldMatrix groundMatrix(u128 position)
{
    WorldMatrix m;
    Matrix_construct(&m);
    Vec xyz = (Vec)position;
    Vec w;
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(s128)0;
    VuDoublewords one = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud(one, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = (u128)w;
    WorldMatrix copy;
    copy.row[0].q = m.row[0].q;
    copy.row[1].q = m.row[1].q;
    copy.row[2].q = m.row[2].q;
    copy.row[3].q = m.row[3].q;
    return copy;
}

/* Its shadow on the ground. */
void boss_FireBall::preDrawWithoutModel()
{
    u128 ground = (u128 &)origin;
    LaneOf(ground, 1) = 0.0f;
    WorldMatrix place = groundMatrix(ground);
    shadow_addAt(&place, boss_dragonParam->fireRadius, 1.0f);
}
