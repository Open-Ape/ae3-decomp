/*
 * Lua entry point that creates a box: reads the table at stack index 2 into a creation record, picks the class name
 * from the kind of box, and passes the record on.
 */
#include "common.h"
#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline u64 EqualMask(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    return (u64)w;
}

/* matching device: nor/sltiu tail of the 128-bit compare */
static inline s32 AllSet(u64 mask)
{
    u64 inverted = ~mask;
    s32 r;
    asm("sltiu %0,%1,1" : "=r"(r) : "r"(inverted));
    return r;
}

/* matching device: the same tail with its result in t7, for the empty test. The t6 clobber keeps the clear of
   the && result behind the compare. */
static inline s32 AllSetFirst(u64 mask)
{
    register s32 flag asm("$15");
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(flag) : "r"(mask) : "$14");
    s32 r = flag;
    return r;
}

struct Key {
    v4si low, high;

    /* leaves both halves unset */
    explicit Key(int) {}
    Key() : low((v4si)(s128)0), high((v4si)(s128)0) {}
    Key(const Key &rhs) { __builtin_memcpy(this, &rhs, sizeof(Key)); }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
    bool operator==(const Key &rhs) const {
        return AllSet(EqualMask(low, rhs.low)) && AllSet(EqualMask(high, rhs.high));
    }
    bool empty(const Key &other) const {
        return AllSetFirst(EqualMask(low, other.low)) && AllSet(EqualMask(high, other.high));
    }
};

/* matching device: interleave the low float word with the current packed vector. */
static inline s128 extend_low(f32 f, s128 v) {
    s128 r;
    __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(f), "r"(v));
    return r;
}

struct lua_State;

/* Field order and names inferred from Lua lookups. */
struct BoxConfig {
    u8 pad00[32];
    Key name, box, tag, className, type, model, animation;
    f32 animationSpeed;
    s128 parameter;
    Key trigger, optionalTrigger;
    u8 normalize;
    f32 translation, speed;
    Key multi[8], until, openSound, closeSound;
    u8 seesaw;
    f32 nearRatio, gradient, border, slip;
    Key animations[4];
    u8 background, once, save, globalSave;
    f32 omen;
    Key behavior, nextJar, sensor, sceneParticle;
    f32 count, speedX, speedY, speedZ;
    Key nextBall[4];
    u8 pad490, optimize, forceTouch, onlyApe;
    Key ape, snapTarget, snapName, watch, slutName;
    u8 defaultSensor;
    Key effect, onlyYou;
};

extern "C" {
Key Octaword_fromText(const char *) throw();
Key script_getName(lua_State *, s32, const char *, const char *);
Key script_getNameOr(lua_State *, s32, const char *, Key);
/* matching device: the eight trigger lookups share one default key by address. */
Key readTrigger(lua_State *, s32, const char *, const Key &) asm("script_getNameOr");
s32 script_findPlacement(const Key &);
f32 script_getNumber(lua_State *, s32, const char *, f32);
u8 script_getFlag(lua_State *, s32, const char *, u8);
BoxConfig func_004E0F7C();
void *RangeSwitchEntity_create(const BoxConfig &, s32);
extern const char D_006E0A80[], D_006E0AB8[], D_006E0AC0[], D_006E0AE0[], D_006E0B40[];
extern const char D_006E0C88[], D_006E1210[], D_006E1280[], D_006E12B8[], D_006E1350[];
extern const char D_006E1360[], D_006E1378[], D_006E1388[], D_006E1398[], D_006E13A8[];
extern const char D_006E13B8[], D_006E13C8[], D_006E13D8[], D_006E13E8[], D_006E1400[];
extern const char D_006E1418[], D_006E1520[], D_006E16E0[], D_006E16F0[], D_006E1700[];
extern const char D_006E1708[], D_006E1710[], D_006E1718[], D_006E1720[], D_006E1728[];
extern const char D_006E1730[], D_006E1748[], D_006E1760[], D_006E1770[], D_006E1780[];
extern const char D_006E1790[], D_006E17A0[], D_006E17B0[], D_006E17C0[], D_006E17D0[];
extern const char D_006E17E0[], D_006E17F0[], D_006E1808[], D_006E1818[], D_006E1828[];
extern const char D_006E1840[], D_006E1848[], D_006E1858[], D_006E1868[], D_006E1878[];
extern const char D_006E1888[], D_006E1898[], D_006E18A8[], D_006E18B0[], D_006E18C0[];
extern const char D_006E18D0[], D_006E18E0[], D_006E18F0[], D_006E1908[], D_006E1918[];
extern const char D_006E1928[], D_006E1940[], D_006E1958[], D_006E1968[], D_006E1980[];
extern const char D_006E1998[], D_006E19B0[], D_006E19C8[], D_006E19E0[], D_006E19F8[];
extern const char D_006E1A10[], D_006E1A28[], D_006E1A38[], D_006E1A48[], D_006E1A60[];
extern const char D_006E1A70[], D_006E1A80[], D_006E1A90[], D_006E1AA0[], D_006E1AB0[];
extern const char D_006E1AC0[], D_006E1AD0[], D_006E1AE0[], D_006E1AF0[], D_006E1B00[];
extern const char D_006E1B10[], D_006E1B20[], D_006E1B30[], D_006E1B40[];
}

static inline Key check_name(const Key &key)
{
    /* Stop constructing names on the first match. Every path returns the input key. */
    (void)(key.empty(Key()) ||
        key == Octaword_fromText(D_006E1350) ||
        key == Octaword_fromText(D_006E1360) ||
        key == Octaword_fromText(D_006E1378) ||
        key == Octaword_fromText(D_006E1388) ||
        key == Octaword_fromText(D_006E1398) ||
        key == Octaword_fromText(D_006E13A8) ||
        key == Octaword_fromText(D_006E13B8) ||
#ifndef VERSION_SCPS_15096
        key == Octaword_fromText(D_006E13C8) ||
#endif
        key == Octaword_fromText(D_006E13D8));
    return key;
}

extern "C" void script_new_ent_RangeSwitch(lua_State *state, const Key &, const Key &, const Key &, const Key &type)
{
    /* matching device: copy the two halves in order. */
    Key kind(0);
    *(volatile s128 *)&kind.low = *(const volatile s128 *)&type.low;
    *(volatile s128 *)&kind.high = *(const volatile s128 *)&type.high;
    /* matching device: the last three name tests read the copy through its address. */
    const Key *name = &kind;

    Key box = script_getName(state, 2, D_006E0C88, 0);
    s32 handle = script_findPlacement(box);
    if (!handle)
        return;
    BoxConfig data = func_004E0F7C();
    data.box = box;
    data.tag = script_getName(state, 2, D_006E0AC0, 0);
    data.name = script_getName(state, 2, D_006E0AB8, 0);
    data.className = script_getName(state, 2, D_006E1210, 0);
    data.type = script_getName(state, 2, D_006E16E0, 0);
    data.onlyYou = script_getNameOr(state, 2, D_006E16F0, data.onlyYou);
    if (kind == Octaword_fromText(D_006E1700))
        data.className = Octaword_fromText(D_006E1708);
    else if (kind == Octaword_fromText(D_006E1A80))
        data.className = Octaword_fromText(D_006E1A90);
    else if (kind == Octaword_fromText(D_006E1AA0))
        data.className = Octaword_fromText(D_006E1AB0);
    else if (kind == Octaword_fromText(D_006E1AC0) || kind == Octaword_fromText(D_006E1AD0))
        data.className = Octaword_fromText(D_006E1AE0);
    else if (*name == Octaword_fromText(D_006E1AF0))
        data.className = Octaword_fromText(D_006E1B00);
    else if (*name == Octaword_fromText(D_006E1B10))
        data.className = Octaword_fromText(D_006E1B20);
    else if (*name == Octaword_fromText(D_006E1B30))
        data.className = Octaword_fromText(D_006E1B40);
    data.model = script_getName(state, 2, D_006E0AE0, 0);
    data.animation = script_getName(state, 2, D_006E0A80, 0);

    s128 vector = data.parameter;
    f32 lane = script_getNumber(state, 2, D_006E1710, 0.0f);
    s128 pair = m2c_ee_prot3w(extend_low(lane, vector));
    vector = m2c_ee_pcpyld(m2c_ee_pcpyud(vector, vector), pair);
    data.parameter = vector;
    lane = script_getNumber(state, 2, D_006E1718, 0.0f);
    vector = m2c_ee_pcpyld(m2c_ee_pcpyud(vector, vector), extend_low(lane, vector));
    data.parameter = vector;
    lane = script_getNumber(state, 2, D_006E1720, 0.0f);
    pair = m2c_ee_prot3w(extend_low(lane, m2c_ee_pcpyud(vector, vector)));
    vector = m2c_ee_pcpyld(pair, vector);
    data.parameter = vector;
    lane = script_getNumber(state, 2, D_006E1728, 0.0f);
    pair = m2c_ee_prot3w(m2c_ee_ppacw_bits(lane, vector));
    data.parameter = m2c_ee_pcpyld(pair, vector);

    data.trigger = script_getName(state, 2, D_006E1280, 0);
    data.optionalTrigger = script_getName(state, 2, D_006E1730, 0);
    data.normalize = script_getFlag(state, 2, D_006E1748, 0);
    data.translation = script_getNumber(state, 2, D_006E1760, 0.0f);
    data.speed = script_getNumber(state, 2, D_006E0B40, data.speed);
    const Key empty;
    data.multi[0] = readTrigger(state, 2, D_006E1770, empty);
    data.multi[1] = readTrigger(state, 2, D_006E1780, empty);
    data.multi[2] = readTrigger(state, 2, D_006E1790, empty);
    data.multi[3] = readTrigger(state, 2, D_006E17A0, empty);
    data.multi[4] = readTrigger(state, 2, D_006E17B0, empty);
    data.multi[5] = readTrigger(state, 2, D_006E17C0, empty);
    data.multi[6] = readTrigger(state, 2, D_006E17D0, empty);
    data.multi[7] = readTrigger(state, 2, D_006E17E0, empty);
    data.until = script_getName(state, 2, D_006E17F0, 0);
    data.openSound = script_getName(state, 2, D_006E1808, 0);
    data.closeSound = script_getName(state, 2, D_006E1818, 0);
    data.animationSpeed = script_getNumber(state, 2, D_006E1828, data.animationSpeed);
    data.seesaw = script_getFlag(state, 2, D_006E1840, data.seesaw);
    data.nearRatio = script_getNumber(state, 2, D_006E1848, data.speed);
    data.gradient = script_getNumber(state, 2, D_006E1858, data.speed);
    data.animations[0] = script_getName(state, 2, D_006E1868, 0);
    data.animations[1] = script_getName(state, 2, D_006E1878, 0);
    data.animations[2] = script_getName(state, 2, D_006E1888, 0);
    data.animations[3] = script_getName(state, 2, D_006E1898, 0);
    data.background = script_getFlag(state, 2, D_006E18A8, 0);
    data.save = script_getFlag(state, 2, D_006E18B0, data.save);
    data.globalSave = script_getFlag(state, 2, D_006E18C0, data.globalSave);
    data.once = script_getFlag(state, 2, D_006E18D0, 0);
    data.slip = script_getNumber(state, 2, D_006E18E0, data.slip);
    data.border = script_getNumber(state, 2, D_006E18F0, data.border);
    data.omen = script_getNumber(state, 2, D_006E1908, data.omen);
    data.behavior = script_getNameOr(state, 2, D_006E1918, data.behavior);
    data.nextJar = script_getNameOr(state, 2, D_006E1928, data.nextJar);
    data.sensor = script_getNameOr(state, 2, D_006E13E8, check_name(data.sensor));
    data.sceneParticle = script_getNameOr(state, 2, D_006E1940, data.sceneParticle);
    data.count = script_getNumber(state, 2, D_006E1958, data.count);
    data.speedX = script_getNumber(state, 2, D_006E1968, data.speedX);
    data.speedY = script_getNumber(state, 2, D_006E1980, data.speedY);
    data.speedZ = script_getNumber(state, 2, D_006E1998, data.speedZ);
    data.nextBall[0] = script_getNameOr(state, 2, D_006E19B0, data.nextBall[0]);
    data.nextBall[1] = script_getNameOr(state, 2, D_006E19C8, data.nextBall[1]);
    data.nextBall[2] = script_getNameOr(state, 2, D_006E19E0, data.nextBall[2]);
    data.nextBall[3] = script_getNameOr(state, 2, D_006E19F8, data.nextBall[3]);
    data.forceTouch = script_getFlag(state, 2, D_006E1A10, 0);
    data.snapTarget = script_getName(state, 2, D_006E1A28, 0);
    data.snapName = script_getName(state, 2, D_006E1A38, 0);
    data.watch = script_getNameOr(state, 2, D_006E1400, data.watch);
    data.optimize = script_getFlag(state, 2, D_006E1418, data.optimize);
    data.slutName = script_getNameOr(state, 2, D_006E12B8, data.slutName);
    data.onlyApe = script_getFlag(state, 2, D_006E1A48, data.onlyApe);
    data.ape = script_getNameOr(state, 2, D_006E1520, data.ape);
    data.defaultSensor = script_getFlag(state, 2, D_006E1A60, data.defaultSensor);
    data.effect = script_getNameOr(state, 2, D_006E1A70, data.effect);
    RangeSwitchEntity_create(data, handle);
}
