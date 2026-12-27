/*
 * The script call that creates an object: the first argument names the type, the second is a table with its settings.
 * Each type either goes to its own reader or fills a record here and passes it on.
 */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: one expression of builtins, so that the two zero operands get their registers in this order. */
static inline u64 firstDifference(s128 a, s128 b)
{
    s128 packed = (s128)__builtin_mips5900_ppach((v8hi)(s128)0,
                                                 (v8hi)__builtin_mips5900_pceqw((v4si)a, (v4si)b));
    return ~(u64)packed;
}

static inline s32 equalFirst(s128 a, s128 b)
{
    s32 same;
    /* matching device: test all four packed comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(firstDifference(a, b)));
    return same;
}

/* The packed key consists of two 128-bit halves. */
struct Key {
    s128 low, high;
    Key() {}
    explicit Key(s128 v) : low(v), high(v) {}
    const char *text() const { return (const char *)this; }
    bool empty() const { return emptyName(low) && emptyName(high); }
    s32 emptyLate() const
    {
        s32 same;
        s32 result;
        /* matching device: the second output keeps the clear of the result behind this test. */
        asm("sltiu %0,%2,1" : "=r"(same), "=r"(result) : "r"(firstDifference(low, 0)));
        result = 0;
        if (same)
            result = emptyName(high) != 0;
        return result;
    }
    bool emptyLongName() const { return equalFirst(low, 0) && emptyName(high); }
    Key(const Key &other) : low(other.low), high(other.high) {}
    bool operator==(const Key &other) const {
        return sameName(low, other.low) && sameName(high, other.high);
    }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

struct lua_State;
struct Placement { u8 pad[0x20]; s128 position, rotation, scale; };

static inline f32 low(s128 bits)
{
    /* matching device: move the low float word through t7. */
    register f32 f asm("t7");
    asm("sll %0,%1,0" : "=r"(f) : "r"(bits));
    return f;
}

/* matching device: an independent zero in t7 for one stored half; the number keeps equal ones apart. */
#define ZERO_HALF(n) \
    ({ \
        register s128 zero_ asm("t7"); \
        asm("por %0,$0,$0" : "=r"(zero_) : "i"(n)); \
        zero_; \
    })

/* matching device: copies one half of a name through t7. */
#define COPY_HALF(to, from) \
    do { \
        register s128 half_ asm("t7") = (from); \
        (to) = half_; \
    } while (0)

/* The object's parameters: an empty parent name, then its own name. */
struct Pair { Key zero, name; };
struct Vehicle { s128 buf[68]; };
/* The library string; its allocator objects have no members. */
struct String;
struct Alloc;
extern "C" {
void string_constructWithCString(String *, const char *, const Alloc *) throw();
String *string_assign(String *, const String *) throw();
void string_Rep_M_dispose(void *, const Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
void string_constructCopy(String *, const String *) throw();
void string_appendCharsN(String *, const char *, u32) throw();
u32 strlen(const char *) throw();
extern u8 D_0072BFB4;
}
struct Alloc {
    Alloc() {}
    void destroy() { allocator_destruct_Char(this); }
} __attribute__((aligned(16)));

struct String {
    char *data;
    String(const char *text, const Alloc &a = Alloc()) throw();
    String(const String &o) { string_constructCopy(this, &o); }
    ~String()
    {
        Alloc a;
        dispose(a);
        a.destroy();
        allocator_destruct_base_Char(this);
    }
    void dispose(const Alloc &a) { string_Rep_M_dispose(data - 12, &a); }
    String &operator=(const String &o) { string_assign(this, &o); return *this; }
    String &append(const char *text) { string_appendCharsN(this, text, strlen(text)); return *this; }
    const char *text() const
    {
        data[((u32 *)data)[-3]] = D_0072BFB4;
        return data;
    }
} __attribute__((aligned(16)));

static inline String operator+(const String &a, const char *b)
{
    String r(a);
    r.append(b);
    return r;
}

/* Offsets and record sizes inferred from the lookup calls and the stack layout. */
#define FIELD(type, off) (*(type *)(data + (off)))

/* matching device: the callees are declared throw(), so the string objects need no cleanup code. */
extern "C" {
s32 strcmp(const char *, const char *) throw();
const char *lua_tostring(lua_State *, s32) throw();
f32 lua_tonumber(lua_State *, s32) throw();
void *lua_touserdata(lua_State *, s32) throw();
s32 lua_type(lua_State *, s32) throw();
s32 lua_gettop(lua_State *) throw();
void lua_settop(lua_State *, s32) throw();
void lua_pushnil(lua_State *) throw();
s32 lua_next(lua_State *, s32) throw();
Key Octaword_fromText(const char *) throw();
/* matching device: the last argument is passed as an integer here (0 or 1). */
Key script_getName(lua_State *, s32, const char *, s32) throw();
Key script_getNameOr(lua_State *, s32, const char *, Key) throw();
f32 script_getNumber(lua_State *, s32, const char *, f32) throw();
u8 script_getFlag(lua_State *, s32, const char *, u8) throw();
Placement *script_findPlacement(const Key &) throw();
s128 script_directionFromQuaternion(s128) throw();
void MonkeyEntity_create(const Key &, s128, s128, s32, const char *, const char *, const char *) throw();
void DummyMonkeyEntity_create(const Key &, s128, s128, const Key &) throw();
void EnemyEntity_create(const Key &, const Key &, const Key &, s128, s128, s128) throw();
void ChangeAreaEntity_create(const Key &, Placement *, Placement *, const Key &, const Key &, const Key &, const Key &, u8) throw();
void *ReviveEntity_create(void *) throw();
void *ReviveEntity_getInterface(void *) throw();
Entity *ReviveExEntity_create(void *) throw();
Entity *EnvSeHolderEntity_create(void *) throw();
void IReviveEntity_addPoint(void *, const Key &) throw();
void IReviveEntity_addBoxToLastPoint(void *, const Key &) throw();
void IfcReviveEx_addPoint(void *, const Key &) throw();
void IfcReviveEx_addBoxToLastPoint(void *, const Key &) throw();
void EnvSeHolder_add(void *, void *) throw();
void SubCameraEntitySettings_addArea(void *, const Key &) throw();
void SubCameraEntitySettings_addTarget(void *, const Key &) throw();
void script_readVehicleSpawns(lua_State *, void *) throw();
extern s32 playerStatus;
extern const s128 D_006E1F90, D_006E1FA0;
extern const Key D_006E1FB0, D_006E1FD0;
extern const char D_006E0A80[], D_006E0AB8[], D_006E0AC0[], D_006E0AD0[], D_006E0AE0[];
extern const char D_006E0B50[], D_006E0C88[], D_006E0CB8[], D_006E0CC8[], D_006E0CD8[];
extern const char D_006E0CE8[], D_006E0CF8[], D_006E0D08[], D_006E0D18[], D_006E0D28[];
extern const char D_006E0F90[], D_006E1040[], D_006E1210[], D_006E1280[], D_006E1700[];
extern const char D_006E17F0[], D_006E18B0[], D_006E18C0[], D_006E1A28[], D_006E1A80[];
extern const char D_006E1AA0[], D_006E1AC0[], D_006E1AD0[], D_006E1AF0[], D_006E1B10[];
extern const char D_006E1B30[], D_006E1B50[], D_006E1CF0[], D_006E1E00[], D_006E1EB0[];
extern const char D_006E1EE8[], D_006E1EF8[], D_006E1F08[], D_006E1F10[], D_006E1F20[];
extern const char D_006E1F30[], D_006E1F48[], D_006E1F60[], D_006E1F70[], D_006E1FF0[];
extern const char D_006E2000[], D_006E2010[], D_006E2018[], D_006E2020[], D_006E2028[];
extern const char D_006E2030[], D_006E2040[], D_006E2050[], D_006E2060[], D_006E2068[];
extern const char D_006E2078[], D_006E2088[], D_006E2098[], D_006E20A8[], D_006E20C0[];
extern const char D_006E20D0[], D_006E20E0[], D_006E20E8[], D_006E20F8[], D_006E2100[];
extern const char D_006E2108[], D_006E2118[], D_006E2120[], D_006E2128[], D_006E2138[];
extern const char D_006E2140[], D_006E2150[], D_006E2158[], D_006E2168[], D_006E2178[];
extern const char D_006E2180[], D_006E2190[], D_006E21A0[], D_006E21B0[], D_006E21B8[];
extern const char D_006E21C0[], D_006E21D0[], D_006E21E0[], D_006E21E8[], D_006E21F0[];
extern const char D_006E21F8[], D_006E2208[], D_006E2218[], D_006E2228[], D_006E2230[];
extern const char D_006E2240[], D_006E2248[], D_006E2250[], D_006E2268[], D_006E2278[];
extern const char D_006E2288[], D_006E2298[], D_006E22A8[], D_006E22B8[], D_006E22D0[];
extern const char D_006E22E0[], D_006E22F0[], D_006E22F8[], D_006E2300[], D_006E2310[];
extern const char D_006E2318[], D_006E2328[], D_006E2340[], D_006E2350[], D_006E2360[];
extern const char D_006E2370[], D_006E2380[], D_006E2390[], D_006E23A0[], D_006E23B0[];
extern const char D_006E23C0[], D_006E23D0[], D_006E23E0[], D_006E23F8[], D_006E2410[];
extern const char D_006E2428[], D_006E2440[], D_006E2448[], D_006E2450[], D_006E2458[];
extern const char D_006E2470[], D_006E2480[], D_006E2490[], D_006E24A0[], D_006E24B0[];
extern const char D_006E24C0[], D_006E24D0[], D_006E24E0[], D_006E24F0[], D_006E2500[];
extern const char D_006E2518[], D_006E2530[], D_006E2540[], D_006E2558[], D_006E2570[];
extern const char D_006E2588[], D_006E25A0[], D_006E25B0[], D_006E25C8[], D_006E25E0[];
extern const char D_006E25F8[], D_006E2610[], D_006E2620[], D_006E2638[], D_006E2650[];
extern const char D_006E2668[], D_006E2680[], D_006E2690[], D_006E26A8[], D_006E26C0[];
extern const char D_006E26D8[], D_006E26F0[], D_006E2700[], D_006E2710[], D_006E2728[];
extern const char D_006E2730[], D_006E2740[], D_006E2748[], D_006E2750[], D_006E2760[];
extern const char D_006E2770[], D_006E2780[], D_006E2790[], D_006E27A0[], D_006E27B0[];
extern const char D_006E27C0[], D_006E27C8[], D_006E27D0[], D_006E27D8[], D_006E27E8[];
extern const char D_006E27F8[], D_006E2808[], D_006E2820[], D_006E2830[], D_006E2840[];
extern const char D_006E2858[], D_006E2870[], D_006E2888[], D_006E28A0[], D_006E28B8[];
extern const char D_006E28D0[], D_006E28E8[], D_006E28F0[], D_006E28F8[], D_006E2900[];
extern const char D_006E2908[], D_006E2910[], D_006E2918[], D_006E2928[], D_006E2938[];
extern const char D_006E2948[], D_006E2960[], D_006E2968[], D_006E2978[], D_006E2988[];
extern const char D_006E2998[], D_006E29A8[], D_006E29B8[], D_006E29C8[], D_006E29D8[];
extern const char D_006E29E8[], D_006E29F8[], D_006E2A08[], D_006E2A10[], D_006E2A20[];
void boss_ManagerCreator_create(const char *) throw();
void DemoLauncherEntity_create(void *) throw();
void stageIntro_setSettings(void *) throw();
void script_new_ent_Player(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_MGSPlayer(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_MGSSnake(lua_State *, const char *, const char *) throw();
void script_new_ent_Collidable(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_Scales(lua_State *) throw();
void script_new_ent_Hanger(lua_State *) throw();
void script_new_ent_Rope(lua_State *) throw();
void script_new_ent_Tie(lua_State *) throw();
void script_new_ent_Antlion(lua_State *) throw();
void script_new_ent_MagnetCamera(lua_State *) throw();
void script_new_ent_ChopCamera(lua_State *) throw();
void script_new_ent_BehindCamera(lua_State *) throw();
void script_new_ent_StationCamera(lua_State *) throw();
void script_new_ent_Punching(lua_State *) throw();
void script_new_ent_Icicle(lua_State *) throw();
void script_new_ent_Cannon(lua_State *) throw();
void script_new_ent_Objspawn(lua_State *) throw();
void script_new_ent_Force(lua_State *) throw();
void script_new_ent_Platform(lua_State *) throw();
void script_new_ent_HugeSpecter(lua_State *) throw();
void script_new_ent_Stone(lua_State *) throw();
void script_new_ent_Draggable(lua_State *) throw();
void script_new_ent_Car(lua_State *) throw();
void script_new_ent_Controller(lua_State *, const char *, const char *, const char *, const char *) throw();
void script_new_ent_InfraredRaysEntity(lua_State *, const char *) throw();
void script_new_ent_LightHandler(lua_State *, const char *) throw();
void script_new_ent_KeepWatchOnEntity(lua_State *, const char *) throw();
void script_new_ent_FogSelector(lua_State *, const char *) throw();
void script_new_ent_FogHandler(lua_State *, const char *) throw();
void script_new_ent_HeroSwitch(lua_State *, const char *) throw();
void script_new_ent_Liq(lua_State *, const char *) throw();
void script_new_ent_Guide(lua_State *, const char *) throw();
void script_new_ent_RangeSwitch(lua_State *, const Key &, const Key &, const Key &, const Key &) throw();
void script_new_ent_Breakable(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_RollerHandle(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_CountSwitch(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_Button(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_MatTrigger(lua_State *, const char *, const char *, const char *) throw();
void script_new_ent_MGSDispUI_StageInfo(lua_State *) throw();
void script_new_ent_MGSBossProc(lua_State *) throw();
void script_new_ent_MGSMetal(lua_State *) throw();
void script_new_ent_MGSMine(lua_State *) throw();
void script_new_ent_MGSHostage(lua_State *) throw();
void script_new_ent_MGSGenBomb(lua_State *) throw();
void script_new_ent_MGSMonica(lua_State *) throw();
void script_new_ent_MGSBullet(lua_State *, const char *) throw();
void StrDemoLauncherEntity_create(void *) throw();
void AlertTriggerEntity_create(const Key &) throw();
void AttrVolSwitchEntity_create(void *) throw();
void BarEntity_create(void *) throw();
void BreathEntity_create(void *) throw();
void DebugEntity_create(void *) throw();
void DropableEntity_create(void *) throw();
void EnvSe_construct(void *) throw();
void GalleryItemEntity_create(void *) throw();
void GeneratorEntity_create(void *) throw();
void EntityTransform_construct(void *) throw();
void LimitCameraEntity_create(void *) throw();
void PersonalPhoneEntity_create(void *) throw();
void RangeCameraEntity_create(void *) throw();
void RoundCameraEntity_create(void *) throw();
void RAfterCamEntity_create(void *) throw();
void SubCameraEntitySettings_construct(void *) throw();
void SubCameraEntity_create(void *) throw();
void VehicleEntity_boat_create(void *) throw();
void VehicleEntity_car_create(void *) throw();
void VehicleEntity_robot_create(void *) throw();
void VehicleEntity_tank_create(void *) throw();
void VehicleEntitySettings_construct(void *) throw();
void BarRequest_construct(void *) throw();
void DemoLauncherSettings_construct(void *) throw();
void AttrVolSwitchEntitySettings_construct(void *) throw();
void RAfterCamEntitySettings_construct(void *) throw();
void LimitCameraEntitySettings_construct(void *) throw();
void RangeCameraEntitySettings_construct(void *) throw();
void DropableEntitySettings_construct(void *) throw();
void BreathEntitySettings_construct(void *) throw();
void DebugEntitySettings_construct(void *) throw();
void GeneratorEntitySettings_construct(void *) throw();
void PersonalPhoneEntitySettings_construct(void *) throw();
}

/* Four floats packed into one quadword. */
static inline s128 packVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: the last lane is moved to t7. */
    register f32 lane asm("t7") = z;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(lane));
    /* matching device: naming zw here keeps this pack second. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x), "r"(zw));
    asm("ppacw %0,%0,%1" : "+r"(zw) : "r"(xy));
    return zw;
}

/* matching device: a constant name copied as vectors, which may alias any memory. */
struct NameCopy {
    v4si low, high;
    NameCopy(const Key &k) : low((v4si)k.low), high((v4si)k.high) {}
};
static inline bool sameLongName(const Key &a, const NameCopy &b)
{
    return sameName(a.low, (s128)b.low) && sameName(a.high, (s128)b.high);
}

extern "C" s32 script_new_ent(lua_State *state)
{
    Key name, model, tag;
    Key type = Octaword_fromText(lua_tostring(state, 1));
    name = script_getName(state, 2, D_006E0AB8, 0);
    tag = script_getName(state, 2, D_006E0AC0, 0);
    model = script_getName(state, 2, D_006E0AE0, 0);

    if (!strcmp(type.text(), D_006E1FF0)) {
        script_new_ent_Collidable(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2000)) {
        script_new_ent_Platform(state);
    } else if (!strcmp(type.text(), D_006E2010)) {
        script_new_ent_Antlion(state);
    } else if (!strcmp(type.text(), D_006E2018)) {
        script_new_ent_Tie(state);
    } else if (!strcmp(type.text(), D_006E2020)) {
        script_new_ent_Rope(state);
    } else if (!strcmp(type.text(), D_006E2028)) {
        script_new_ent_Hanger(state);
    } else if (!strcmp(type.text(), D_006E2030)) {
        script_new_ent_MagnetCamera(state);
    } else if (!strcmp(type.text(), D_006E2040)) {
        script_new_ent_StationCamera(state);
    } else if (!strcmp(type.text(), D_006E2050)) {
        script_new_ent_MGSHostage(state);
    } else if (!strcmp(type.text(), D_006E2060)) {
        script_new_ent_MGSMine(state);
    } else if (!strcmp(type.text(), D_006E2068)) {
        script_new_ent_MGSMetal(state);
    } else if (!strcmp(type.text(), D_006E2078)) {
        script_new_ent_MGSBossProc(state);
    } else if (!strcmp(type.text(), D_006E2088)) {
        script_new_ent_MGSMonica(state);
    } else if (!strcmp(type.text(), D_006E2098)) {
        script_new_ent_MGSGenBomb(state);
    } else if (!strcmp(type.text(), D_006E20A8)) {
        script_new_ent_MGSDispUI_StageInfo(state);
    } else if (!strcmp(type.text(), D_006E1EE8) ||
               !strcmp(type.text(), D_006E1F30) ||
               !strcmp(type.text(), D_006E1F08) ||
               !strcmp(type.text(), D_006E1F60) ||
               !strcmp(type.text(), D_006E1EF8) ||
               !strcmp(type.text(), D_006E1F48) ||
               !strcmp(type.text(), D_006E1F10) ||
               !strcmp(type.text(), D_006E1F70) ||
               !strcmp(type.text(), D_006E1F20)) {
        script_new_ent_MGSBullet(state, type.text());
    } else if (!strcmp(type.text(), D_006E20C0)) {
        script_new_ent_BehindCamera(state);
    } else if (!strcmp(type.text(), D_006E20D0)) {
        script_new_ent_ChopCamera(state);
    } else if (!strcmp(type.text(), D_006E20E0)) {
        script_new_ent_Scales(state);
    } else if (!strcmp(type.text(), D_006E20E8)) {
        script_new_ent_Punching(state);
    } else if (!strcmp(type.text(), D_006E20F8)) {
        script_new_ent_Icicle(state);
    } else if (!strcmp(type.text(), D_006E2100)) {
        script_new_ent_Cannon(state);
    } else if (!strcmp(type.text(), D_006E2108)) {
        script_new_ent_Objspawn(state);
    } else if (!strcmp(type.text(), D_006E2118)) {
        script_new_ent_Force(state);
    } else if (!strcmp(type.text(), D_006E2120)) {
        script_new_ent_Car(state);
    } else if (!strcmp(type.text(), D_006E2128)) {
        script_new_ent_Draggable(state);
    } else if (!strcmp(type.text(), D_006E2138)) {
        script_new_ent_Stone(state);
    } else if (!strcmp(type.text(), D_006E2140)) {
        script_new_ent_HugeSpecter(state);
    } else if (!strcmp(type.text(), D_006E2150)) {
        script_new_ent_Button(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2158)) {
        script_new_ent_CountSwitch(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2168)) {
        script_new_ent_RollerHandle(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2178)) {
        script_new_ent_Player(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2180)) {
        script_new_ent_MGSPlayer(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2190)) {
        script_new_ent_MGSSnake(state, name.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E21A0)) {
        script_new_ent_MatTrigger(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E21B0)) {
        Key source = script_getName(state, 2, D_006E0AC0, 0);
        Placement *p = script_findPlacement(source);
        Key a = script_getName(state, 2, D_006E21C0, 0);
        Key b = script_getName(state, 2, D_006E21D0, 0);
        Key c = script_getName(state, 2, D_006E21E0, 0);
        const char *third = c.emptyLate() ? 0 : c.text();
        const char *second = b.emptyLongName() ? 0 : b.text();
        const char *first = a.emptyLongName() ? 0 : a.text();
        s128 rotation = script_directionFromQuaternion(p->rotation);
        s128 position = p->position;
        Key target = script_getName(state, 2, D_006E0AB8, 0);
        s32 index = (s32)script_getNumber(state, 2, D_006E21E8, 0.0f);
        MonkeyEntity_create(target, position, rotation, index, first, second, third);
    } else if (!strcmp(type.text(), D_006E21B8)) {
        Key source = script_getName(state, 2, D_006E0AC0, 0);
        Placement *p = script_findPlacement(source);
        s128 rotation = script_directionFromQuaternion(p->rotation);
        s128 position = p->position;
        Key target = script_getName(state, 2, D_006E0AB8, 0);
        Key snap = script_getName(state, 2, D_006E1A28, 0);
        DummyMonkeyEntity_create(target, position, rotation, snap);
    } else if (!strcmp(type.text(), D_006E21F0)) {
        Key cls = script_getName(state, 2, D_006E1210, 0);
        Key option = script_getName(state, 2, D_006E2208, 0);
        Placement *p = script_findPlacement(tag);
        s128 scale = p->scale;
        s128 rotation = script_directionFromQuaternion(p->rotation);
        EnemyEntity_create(name, cls, option, p->position, rotation, scale);
    } else if (!strcmp(type.text(), D_006E21F8)) {
        script_new_ent_Controller(state, name.text(), model.text(), tag.text(), type.text());
    } else if (!strcmp(type.text(), D_006E2218) ||
               !strcmp(type.text(), D_006E2228) ||
               !strcmp(type.text(), D_006E1700) ||
               !strcmp(type.text(), D_006E1A80) ||
               !strcmp(type.text(), D_006E2230) ||
               !strcmp(type.text(), D_006E1AA0) ||
               !strcmp(type.text(), D_006E1AC0) ||
               !strcmp(type.text(), D_006E1AD0) ||
               !strcmp(type.text(), D_006E1AF0) ||
               !strcmp(type.text(), D_006E1B10) ||
               !strcmp(type.text(), D_006E1B30)) {
        script_new_ent_RangeSwitch(state, name, model, tag, type);
    } else if (!strcmp(type.text(), D_006E2240)) {
        script_new_ent_Guide(state, name.text());
    } else if (!strcmp(type.text(), D_006E2248)) {
        script_new_ent_Liq(state, name.text());
    } else if (!strcmp(type.text(), D_006E2250)) {
        script_new_ent_KeepWatchOnEntity(state, name.text());
    } else if (!strcmp(type.text(), D_006E2268)) {
        script_new_ent_FogHandler(state, name.text());
    } else if (!strcmp(type.text(), D_006E2278)) {
        script_new_ent_FogSelector(state, name.text());
    } else if (!strcmp(type.text(), D_006E2288)) {
        Key alert;
        {
            Key none;
            /* matching device: the order of the four clears. */
            register s128 zero asm("t7") = ZERO_HALF(1);
            none.high = zero;
            alert.low = zero;
            alert.high = zero;
            none.low = zero;
        }
        alert = script_getName(state, 2, D_006E0AB8, 0);
        AlertTriggerEntity_create(alert);
    } else if (!strcmp(type.text(), D_006E2298)) {
        script_new_ent_LightHandler(state, name.text());
    } else if (!strcmp(type.text(), D_006E22A8)) {
        script_new_ent_HeroSwitch(state, name.text());
    } else if (!strcmp(type.text(), D_006E22B8)) {
        script_new_ent_InfraredRaysEntity(state, name.text());
    } else if (!strcmp(type.text(), D_006E22D0)) {
        struct Phone { Key name, tag, number, target; } record;
        PersonalPhoneEntitySettings_construct(&record);
        record.name = script_getNameOr(state, 2, D_006E0AB8, record.name);
        record.tag = script_getNameOr(state, 2, D_006E0AC0, record.tag);
        String prefix(D_006E22F0);
        if (!playerStatus)
            prefix = String(D_006E22F0);
        else if (playerStatus == 1)
            prefix = String(D_006E2310);
        String full = prefix + script_getNameOr(state, 2, D_006E22F8, record.name).text();
        record.number = Octaword_fromText(full.text());
        record.target = script_getNameOr(state, 2, D_006E2300, record.target);
        PersonalPhoneEntity_create(&record);
    } else if (!strcmp(type.text(), D_006E22E0)) {
        Key box = script_getName(state, 2, D_006E0C88, 1);
        Key other = script_getNameOr(state, 2, D_006E2328, Key((s128)0));
        Placement *start = script_findPlacement(box);
        Placement *end = other.empty() ? 0 : script_findPlacement(other);
        if (start) {
            Key a = script_getName(state, 2, D_006E2340, 1);
            Key b = script_getName(state, 2, D_006E2350, 1);
            Key c = script_getName(state, 2, D_006E2360, 0);
            Key until = script_getName(state, 2, D_006E17F0, 0);
            u8 flag = script_getFlag(state, 2, D_006E2370, 0);
            Key target = script_getName(state, 2, D_006E0AB8, 0);
            ChangeAreaEntity_create(target, start, end, a, b, c, until, flag);
        }
    } else if (!strcmp(type.text(), D_006E2318)) {
        script_new_ent_Breakable(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2380)) {
        struct Record { s128 buf[11]; } record;
        u8 *data = (u8 *)&record;
        EntityTransform_construct(data + 0x40);
        Key empty((s128)0);
        FIELD(f32, 0x20) = FIELD(f32, 0x24) = FIELD(f32, 0x28) = FIELD(f32, 0x2C) =
            FIELD(f32, 0x30) = FIELD(f32, 0x34) = FIELD(f32, 0x38) = 0.0f;
        FIELD(Key, 0x0) = name;
        FIELD(f32, 0x20) = script_getNumber(state, 2, D_006E23A0, 0.0f);
        FIELD(f32, 0x24) = script_getNumber(state, 2, D_006E23B0, 0.0f);
        FIELD(f32, 0x28) = script_getNumber(state, 2, D_006E23C0, 0.0f);
        FIELD(f32, 0x2C) = script_getNumber(state, 2, D_006E23D0, 0.0f);
        FIELD(f32, 0x30) = script_getNumber(state, 2, D_006E23E0, 0.0f);
        FIELD(f32, 0x34) = script_getNumber(state, 2, D_006E23F8, 0.0f);
        FIELD(f32, 0x38) = script_getNumber(state, 2, D_006E2410, 0.0f);
        RoundCameraEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2390)) {
        struct Record { s128 buf[9]; } record;
        u8 *data = (u8 *)&record;
        LimitCameraEntitySettings_construct(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = script_getName(state, 2, D_006E0C88, 0);
        FIELD(u8, 0x40) = script_getFlag(state, 2, D_006E2440, FIELD(u8, 0x40));
        FIELD(u8, 0x41) = script_getFlag(state, 2, D_006E2448, FIELD(u8, 0x41));
        FIELD(u8, 0x42) = script_getFlag(state, 2, D_006E2450, FIELD(u8, 0x42));
        FIELD(f32, 0x44) = script_getNumber(state, 2, D_006E0CB8, FIELD(f32, 0x44));
        FIELD(f32, 0x48) = script_getNumber(state, 2, D_006E0CC8, FIELD(f32, 0x48));
        FIELD(f32, 0x4C) = script_getNumber(state, 2, D_006E0CD8, FIELD(f32, 0x4C));
        FIELD(f32, 0x50) = script_getNumber(state, 2, D_006E0CE8, FIELD(f32, 0x50));
        FIELD(f32, 0x54) = script_getNumber(state, 2, D_006E0CF8, FIELD(f32, 0x54));
        FIELD(f32, 0x58) = script_getNumber(state, 2, D_006E0D08, FIELD(f32, 0x58));
        FIELD(Key, 0x60) = script_getNameOr(state, 2, D_006E2458, FIELD(Key, 0x60));
        FIELD(f32, 0x80) = script_getNumber(state, 2, D_006E0D18, FIELD(f32, 0x80));
        FIELD(f32, 0x84) = script_getNumber(state, 2, D_006E0D28, FIELD(f32, 0x84));
        LimitCameraEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2428)) {
        struct Record { s128 buf[9]; } record;
        u8 *data = (u8 *)&record;
        RAfterCamEntitySettings_construct(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = script_getNameOr(state, 2, D_006E0AD0, FIELD(Key, 0x20));
        FIELD(Key, 0x40) = script_getNameOr(state, 2, D_006E0B50, FIELD(Key, 0x40));
        FIELD(f32, 0x60) = script_getNumber(state, 2, D_006E0D18, FIELD(f32, 0x60));
        FIELD(f32, 0x64) = script_getNumber(state, 2, D_006E0D28, FIELD(f32, 0x64));
        f32 x0 = script_getNumber(state, 2, D_006E2480, low(FIELD(s128, 0x70)));
        f32 y0 = script_getNumber(state, 2, D_006E2490, low(m2c_ee_prot3w(FIELD(s128, 0x70))));
        f32 z0 = script_getNumber(state, 2, D_006E24A0, low(m2c_ee_pcpyud(FIELD(s128, 0x70), 0)));
        FIELD(s128, 0x70) = m2c_ee_vec4_bits(x0, y0, z0, 1.0f);
        f32 x1 = script_getNumber(state, 2, D_006E24B0, low(FIELD(s128, 0x80)));
        f32 y1 = script_getNumber(state, 2, D_006E24C0, low(m2c_ee_prot3w(FIELD(s128, 0x80))));
        f32 z1 = script_getNumber(state, 2, D_006E24D0, low(m2c_ee_pcpyud(FIELD(s128, 0x80), 0)));
        FIELD(s128, 0x80) = packVector(x1, y1, z1, 1.0f);
        RAfterCamEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2470)) {
        struct Record { s128 buf[238]; } record;
        u8 *data = (u8 *)&record;
        RangeCameraEntitySettings_construct(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = script_getName(state, 2, D_006E1210, 0);
        FIELD(Key, 0x60) = script_getName(state, 2, D_006E0C88, 0);
        FIELD(Key, 0x80) = script_getName(state, 2, D_006E1EB0, 0);
        FIELD(Key, 0xA0) = script_getName(state, 2, D_006E24F0, 0);
        FIELD(u8, 0xC0) = script_getFlag(state, 2, D_006E2500, 0);
        FIELD(f32, 0xC4) = script_getNumber(state, 2, D_006E1CF0, 0.1f);
        FIELD(u8, 0xED0) = script_getFlag(state, 2, D_006E2518, FIELD(u8, 0xED0));
        FIELD(f32, 0xED4) = script_getNumber(state, 2, D_006E0D18, FIELD(f32, 0xED4));
        FIELD(f32, 0xED8) = script_getNumber(state, 2, D_006E0D28, FIELD(f32, 0xED8));
        FIELD(Key, 0xC50) = script_getName(state, 2, D_006E2530, 0);
        FIELD(Key, 0xC70) = script_getName(state, 2, D_006E2540, 0);
        FIELD(Key, 0xC90) = script_getName(state, 2, D_006E2558, 0);
        FIELD(Key, 0xCB0) = script_getName(state, 2, D_006E2570, 0);
        FIELD(Key, 0xCD0) = script_getName(state, 2, D_006E2588, 0);
        FIELD(Key, 0xCF0) = script_getName(state, 2, D_006E25A0, 0);
        FIELD(Key, 0xD10) = script_getName(state, 2, D_006E25B0, 0);
        FIELD(Key, 0xD30) = script_getName(state, 2, D_006E25C8, 0);
        FIELD(Key, 0xD50) = script_getName(state, 2, D_006E25E0, 0);
        FIELD(Key, 0xD70) = script_getName(state, 2, D_006E25F8, 0);
        FIELD(Key, 0xD90) = script_getName(state, 2, D_006E2610, 0);
        FIELD(Key, 0xDB0) = script_getName(state, 2, D_006E2620, 0);
        FIELD(Key, 0xDD0) = script_getName(state, 2, D_006E2638, 0);
        FIELD(Key, 0xDF0) = script_getName(state, 2, D_006E2650, 0);
        FIELD(Key, 0xE10) = script_getName(state, 2, D_006E2668, 0);
        FIELD(Key, 0xE30) = script_getName(state, 2, D_006E2680, 0);
        FIELD(Key, 0xE50) = script_getName(state, 2, D_006E2690, 0);
        FIELD(Key, 0xE70) = script_getName(state, 2, D_006E26A8, 0);
        FIELD(Key, 0xE90) = script_getName(state, 2, D_006E26C0, 0);
        FIELD(Key, 0xEB0) = script_getName(state, 2, D_006E26D8, 0);
        RangeCameraEntity_create(data);
    } else if (!strcmp(type.text(), D_006E24E0)) {
        boss_ManagerCreator_create(name.text());
    } else if (!strcmp(type.text(), D_006E26F0)) {
        struct Record { s128 buf[23]; } record;
        u8 *data = (u8 *)&record;
        GeneratorEntitySettings_construct(data);
        FIELD(Key, 0x0) = script_getName(state, 2, D_006E0AB8, 0);
        FIELD(Key, 0x20) = script_getName(state, 2, D_006E2710, 0);
        FIELD(Key, 0x40) = script_getName(state, 2, D_006E2728, 0);
        FIELD(u8, 0x60) = script_getFlag(state, 2, D_006E18B0, 0);
        FIELD(u8, 0x90) = script_getFlag(state, 2, D_006E2730, FIELD(u8, 0x90));
        if (FIELD(Key, 0x40) == Octaword_fromText(D_006E21B0)) {
            FIELD(Key, 0xA0) = script_getName(state, 3, D_006E0AB8, 0);
            FIELD(Key, 0xC0) = script_getName(state, 3, D_006E0AC0, 0);
            FIELD(s32, 0xE0) = (s32)script_getNumber(state, 3, D_006E21E8, 0.0f);
            FIELD(Key, 0xF0) = script_getName(state, 3, D_006E21C0, 0);
            FIELD(Key, 0x110) = script_getName(state, 3, D_006E21D0, 0);
            FIELD(Key, 0x130) = script_getName(state, 3, D_006E21E0, 0);
        } else if (FIELD(Key, 0x40) == Octaword_fromText(D_006E2740)) {
            FIELD(Key, 0x70) = script_getName(state, 3, D_006E1040, 0);
        } else if (FIELD(Key, 0x40) == Octaword_fromText(D_006E21F0)) {
            FIELD(Key, 0x150) = script_getName(state, 3, D_006E0AC0, 0);
        }
        GeneratorEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2700)) {
        struct Record { s128 buf[21]; } record;
        u8 *data = (u8 *)&record;
        DropableEntitySettings_construct(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = tag;
        FIELD(Key, 0xA0) = script_getName(state, 2, D_006E2750, 0);
        FIELD(Key, 0x60) = model;
        FIELD(Key, 0x80) = script_getName(state, 2, D_006E1B50, 0);
        FIELD(Key, 0xC0) = script_getNameOr(state, 2, D_006E2760, FIELD(Key, 0xC0));
        FIELD(Key, 0xE0) = script_getNameOr(state, 2, D_006E2770, FIELD(Key, 0xE0));
        FIELD(Key, 0x100) = script_getNameOr(state, 2, D_006E2780, FIELD(Key, 0x100));
        FIELD(Key, 0x120) = script_getNameOr(state, 2, D_006E2790, FIELD(Key, 0x120));
        FIELD(f32, 0x140) = script_getNumber(state, 2, D_006E27A0, FIELD(f32, 0x140));
        DropableEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2748)) {
        struct Record { s128 buf[19]; } record;
        u8 *data = (u8 *)&record;
        BreathEntitySettings_construct(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = model;
        FIELD(Key, 0x60) = script_getName(state, 2, D_006E1B50, 0);
        FIELD(Key, 0x80) = script_getName(state, 2, D_006E0AD0, 0);
        FIELD(Key, 0xA0) = script_getName(state, 2, D_006E27C0, 0);
        FIELD(Key, 0xC0) = script_getName(state, 2, D_006E27C8, 0);
        FIELD(Key, 0xE0) = script_getName(state, 2, D_006E27D0, 0);
        FIELD(Key, 0x100) = script_getName(state, 2, D_006E27D8, 0);
        FIELD(void *, 0x120) = lua_touserdata(state, 3);
        FIELD(u8, 0x124) = script_getFlag(state, 2, D_006E27E8, 0);
        FIELD(f32, 0x128) = script_getNumber(state, 2, D_006E27F8, FIELD(f32, 0x128));
        FIELD(f32, 0x12C) = script_getNumber(state, 2, D_006E2808, FIELD(f32, 0x12C));
        BreathEntity_create(data);
    } else if (!strcmp(type.text(), D_006E27B0)) {
        struct Record { s128 buf[27]; } record;
        u8 *data = (u8 *)&record;
        AttrVolSwitchEntitySettings_construct(data);
        FIELD(void *, 0x20) = lua_touserdata(state, 3);
        FIELD(Key, 0x30) = name;
        FIELD(Key, 0x70) = model;
        FIELD(Key, 0x90) = script_getName(state, 2, D_006E0A80, 0);
        FIELD(Key, 0x50) = script_getName(state, 2, D_006E2830, 0);
        FIELD(Key, 0xB0) = script_getName(state, 2, D_006E2840, 0);
        FIELD(Key, 0xD0) = script_getName(state, 2, D_006E2858, 0);
        FIELD(u8, 0x170) = script_getFlag(state, 2, D_006E0F90, FIELD(u8, 0x170));
        FIELD(Key, 0x180) = script_getName(state, 2, D_006E2710, 0);
        FIELD(Key, 0xF0) = script_getNameOr(state, 2, D_006E2870, FIELD(Key, 0xF0));
        FIELD(Key, 0x110) = script_getNameOr(state, 2, D_006E2888, FIELD(Key, 0x110));
        FIELD(Key, 0x130) = script_getNameOr(state, 2, D_006E28A0, FIELD(Key, 0x130));
        FIELD(Key, 0x150) = script_getNameOr(state, 2, D_006E28B8, FIELD(Key, 0x150));
        FIELD(f32, 0x1A0) = script_getNumber(state, 2, D_006E28D0, FIELD(f32, 0x1A0));
        AttrVolSwitchEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2820)) {
        u8 data[0x330] __attribute__((aligned(16)));
        DemoLauncherSettings_construct(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = script_getName(state, 2, D_006E0C88, 0);
        FIELD(Key, 0x60) = script_getName(state, 2, D_006E2710, 0);
        FIELD(u8, 0xE0) = script_getFlag(state, 2, D_006E28F0, FIELD(u8, 0xE0));
        FIELD(f32, 0x2F0) = script_getNumber(state, 2, D_006E0D18, FIELD(f32, 0x2F0));
        FIELD(f32, 0x2F4) = script_getNumber(state, 2, D_006E0D28, FIELD(f32, 0x2F4));
        FIELD(u8, 0x321) = script_getFlag(state, 2, D_006E28F8, FIELD(u8, 0x321));
        FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AD0, 0);
        FIELD(Key, 0x80) = script_getNameOr(state, 2, D_006E2900, FIELD(Key, 0x80));
        FIELD(Key, 0xA0) = script_getNameOr(state, 2, D_006E2908, FIELD(Key, 0xA0));
        FIELD(Key, 0xC0) = script_getNameOr(state, 2, D_006E2910, FIELD(Key, 0xC0));
        FIELD(u8, 0x2F8) = script_getFlag(state, 2, D_006E18C0, FIELD(u8, 0x2F8));
        FIELD(Key, 0x300) = script_getNameOr(state, 2, D_006E1040, FIELD(Key, 0));
        FIELD(u8, 0x320) = script_getFlag(state, 2, D_006E2918, FIELD(u8, 0x320));
        FIELD(u8, 0x322) = script_getFlag(state, 2, D_006E2928, FIELD(u8, 0x322));
        if (lua_gettop(state) >= 3) {
            lua_pushnil(state);
            while (lua_next(state, 3)) {
                if (lua_type(state, -1) == 4) {
                    Key value = Octaword_fromText(lua_tostring(state, -1));
                    Key &entry = FIELD(Key, 0xF0 + (FIELD(s32, 0xE4)++ << 5));
                    entry.high = value.high;
                    entry.low = value.low;
                }
                lua_settop(state, -2);
            }
        }
        if (FIELD(u8, 0x321))
            stageIntro_setSettings(data);
        else
            DemoLauncherEntity_create(data);
    } else if (!strcmp(type.text(), D_006E28E8)) {
        s32 i;
        Pair keys;
        {
            Key empty;
            i = 3;
            empty.low = ZERO_HALF(1);
            COPY_HALF(keys.name.low, name.low);
            empty.high = ZERO_HALF(2);
            COPY_HALF(keys.name.high, name.high);
            keys.zero.low = keys.zero.high = ZERO_HALF(3);
        }
        void *object = ReviveEntity_getInterface(ReviveEntity_create(&keys));
        /* matching device: the extra use gives the index the first saved register. */
        asm("" : "+r"(i));
        for (; i < lua_gettop(state) - 1; ++i) {
            lua_pushnil(state);
            s32 index = 0;
            while (lua_next(state, i)) {
                if (lua_type(state, -1) == 4) {
                    if (index == 0)
                        IReviveEntity_addPoint(object, Octaword_fromText(lua_tostring(state, -1)));
                    else
                        IReviveEntity_addBoxToLastPoint(object, Octaword_fromText(lua_tostring(state, -1)));
                    ++index;
                }
                lua_settop(state, -2);
            }
        }
    } else if (!strcmp(type.text(), D_006E2938)) {
        Pair keys;
        {
            Key empty;
            COPY_HALF(keys.name.low, name.low);
            empty.low = ZERO_HALF(1);
            COPY_HALF(keys.name.high, name.high);
            {
                register s128 last asm("t7") = ZERO_HALF(4);
                keys.zero.low = last;
                keys.zero.high = last;
                empty.high = last;
            }
        }
        void *object = ReviveExEntity_create(&keys)->query(D_006E1F90);
        for (s32 i = 3; i < lua_gettop(state) - 1; ++i) {
            lua_pushnil(state);
            s32 index = 0;
            while (lua_next(state, i)) {
                if (lua_type(state, -1) == 4) {
                    if (index == 0)
                        IfcReviveEx_addPoint(object, Octaword_fromText(lua_tostring(state, -1)));
                    else if (index > 0)
                        IfcReviveEx_addBoxToLastPoint(object, Octaword_fromText(lua_tostring(state, -1)));
                    ++index;
                }
                lua_settop(state, -2);
            }
        }
    } else if (!strcmp(type.text(), D_006E2948)) {
        Key holder;
        {
            Key empty;
            COPY_HALF(holder.low, name.low);
            empty.low = ZERO_HALF(1);
            COPY_HALF(holder.high, name.high);
            empty.high = ZERO_HALF(2);
        }
        void *object = EnvSeHolderEntity_create(&holder)->query(D_006E1FA0);
        for (s32 i = 3; i < lua_gettop(state) - 1; ++i) {
            lua_pushnil(state);
            s32 index = 0;
            struct Record {
                Key first, second;
                u8 pad[16];
                s32 index;
                f32 value;
                u8 pad58[12];
                f32 limit;
            } record;
            EnvSe_construct(&record);
            while (lua_next(state, i)) {
                if (index == 0)
                    record.first = Octaword_fromText(lua_tostring(state, -1));
                else if (index == 1)
                    record.second = Octaword_fromText(lua_tostring(state, -1));
                else if (index == 2)
                    record.index = (s32)lua_tonumber(state, -1);
                else if (index == 3)
                    record.limit = record.value = lua_tonumber(state, -1);
                else if (index == 4)
                    record.limit = lua_tonumber(state, -1);
                ++index;
                lua_settop(state, -2);
            }
            EnvSeHolder_add(object, &record);
        }
    } else if (!strcmp(type.text(), D_006E2960)) {
        struct Record { s128 buf[11]; } record;
        u8 *data = (u8 *)&record;
        BarRequest_construct(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = script_getName(state, 2, D_006E0C88, 0);
        FIELD(Key, 0x60) = script_getName(state, 2, D_006E0AE0, 0);
        FIELD(Key, 0x80) = script_getNameOr(state, 2, D_006E1280, FIELD(Key, 0x80));
        FIELD(f32, 0xA0) = script_getNumber(state, 2, D_006E2978, FIELD(f32, 0xA0));
        FIELD(f32, 0xA4) = script_getNumber(state, 2, D_006E2988, FIELD(f32, 0xA4));
        FIELD(f32, 0xA8) = script_getNumber(state, 2, D_006E2998, FIELD(f32, 0xA8));
        BarEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2968)) {
        u8 data[0x170] __attribute__((aligned(16)));
        SubCameraEntitySettings_construct(data);
        FIELD(Key, 0x10) = name;
        FIELD(Key, 0x30) = tag;
        FIELD(Key, 0x50) = script_getName(state, 2, D_006E29B8, 0);
        lua_pushnil(state);
        while (lua_next(state, 2)) {
            if (lua_type(state, -2) == 4) {
                Key key = Octaword_fromText(lua_tostring(state, -2));
                if (sameLongName(key, NameCopy(D_006E1FB0))) {
                    s32 table = lua_gettop(state);
                    lua_pushnil(state);
                    while (lua_next(state, table)) {
                        SubCameraEntitySettings_addArea(data, Octaword_fromText(lua_tostring(state, -1)));
                        lua_settop(state, -2);
                    }
                } else if (sameLongName(key, NameCopy(D_006E1FD0))) {
                    s32 table = lua_gettop(state);
                    lua_pushnil(state);
                    while (lua_next(state, table)) {
                        SubCameraEntitySettings_addTarget(data, Octaword_fromText(lua_tostring(state, -1)));
                        lua_settop(state, -2);
                    }
                }
            }
            lua_settop(state, -2);
        }
        SubCameraEntity_create(data);
    } else if (!strcmp(type.text(), D_006E29A8)) {
        struct Record { s128 buf[4]; } record;
        u8 *data = (u8 *)&record;
        FIELD(Key, 0x0) = name;
        StrDemoLauncherEntity_create(data);
    } else if (!strcmp(type.text(), D_006E29C8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        VehicleEntitySettings_construct(data);
        FIELD(Key, 0x0) = tag;
        script_readVehicleSpawns(state, data);
        VehicleEntity_tank_create(data);
    } else if (!strcmp(type.text(), D_006E29D8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        VehicleEntitySettings_construct(data);
        FIELD(Key, 0x0) = tag;
        script_readVehicleSpawns(state, data);
        VehicleEntity_car_create(data);
    } else if (!strcmp(type.text(), D_006E29E8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        VehicleEntitySettings_construct(data);
        FIELD(Key, 0x0) = tag;
        script_readVehicleSpawns(state, data);
        VehicleEntity_boat_create(data);
    } else if (!strcmp(type.text(), D_006E29F8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        VehicleEntitySettings_construct(data);
        FIELD(Key, 0x0) = tag;
        script_readVehicleSpawns(state, data);
        VehicleEntity_robot_create(data);
    } else if (!strcmp(type.text(), D_006E2A08)) {
        struct Record { s128 buf[10]; } record;
        u8 *data = (u8 *)&record;
        DebugEntitySettings_construct(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x40) = tag;
        FIELD(Key, 0x60) = model;
        FIELD(Key, 0x80) = script_getName(state, 2, D_006E1B50, 0);
        FIELD(Key, 0x20) = script_getName(state, 2, D_006E2A20, 0);
        DebugEntity_create(data);
    } else if (!strcmp(type.text(), D_006E2A10)) {
        struct Record { s128 buf[6]; } record;
        u8 *data = (u8 *)&record;
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = tag;
        FIELD(Key, 0x40) = script_getName(state, 2, D_006E1E00, 0);
        GalleryItemEntity_create(data);
    }
    return 0;
}
