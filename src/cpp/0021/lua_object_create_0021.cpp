/*
 * The script call that creates an object: the first argument names the type, the second is a table with its settings.
 * Each type either goes to its own reader or fills a record here and passes it on.
 */
#include "common.h"
#include "m2c_ee_packed.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline s32 equalHalf(s128 a, s128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 inv = ~(u64)packed;
    s32 same;
    /* matching device: test all four packed comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(inv));
    return same;
}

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
    bool empty() const { return equalHalf(low, 0) && equalHalf(high, 0); }
    s32 emptyLate() const
    {
        s32 same;
        s32 result;
        /* matching device: the second output keeps the clear of the result behind this test. */
        asm("sltiu %0,%2,1" : "=r"(same), "=r"(result) : "r"(firstDifference(low, 0)));
        result = 0;
        if (same)
            result = equalHalf(high, 0) != 0;
        return result;
    }
    bool emptyName() const { return equalFirst(low, 0) && equalHalf(high, 0); }
    Key(const Key &other) : low(other.low), high(other.high) {}
    bool operator==(const Key &other) const {
        return equalHalf(low, other.low) && equalHalf(high, other.high);
    }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

struct lua_State;
struct Placement { u8 pad[0x20]; s128 position, rotation, scale; };
struct Manager {
    virtual void slot0();
    virtual void slot1();
    virtual void *get(s128);
};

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
void func_00627128(String *, const char *, const Alloc *) throw();
String *func_00627718(String *, const String *) throw();
void func_00626D48(void *, const Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
void func_00626FB0(String *, const String *) throw();
void func_00627600(String *, const char *, u32) throw();
u32 strlen(const char *) throw();
extern u8 D_0072BFB4;
}
struct Alloc {
    Alloc() {}
    void destroy() { func_00626C70(this); }
} __attribute__((aligned(16)));

struct String {
    char *data;
    String(const char *text, const Alloc &a = Alloc()) throw();
    String(const String &o) { func_00626FB0(this, &o); }
    ~String()
    {
        Alloc a;
        dispose(a);
        a.destroy();
        func_00626C68(this);
    }
    void dispose(const Alloc &a) { func_00626D48(data - 12, &a); }
    String &operator=(const String &o) { func_00627718(this, &o); return *this; }
    String &append(const char *text) { func_00627600(this, text, strlen(text)); return *this; }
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
Key func_0035AB88(const char *) throw();
/* matching device: the last argument is passed as an integer here (0 or 1). */
Key func_0020D70C(lua_State *, s32, const char *, s32) throw();
Key func_0020D7F4(lua_State *, s32, const char *, Key) throw();
f32 func_0020D9C8(lua_State *, s32, const char *, f32) throw();
u8 func_0020D8FC(lua_State *, s32, const char *, u8) throw();
Placement *func_0020D514(const Key &) throw();
s128 func_0020D49C(s128) throw();
void func_00315A0C(const Key &, s128, s128, s32, const char *, const char *, const char *) throw();
void func_00310FEC(const Key &, s128, s128, const Key &) throw();
void func_00180F28(const Key &, const Key &, const Key &, s128, s128, s128) throw();
void func_00372A78(const Key &, Placement *, Placement *, const Key &, const Key &, const Key &, const Key &, u8) throw();
void *func_0038209C(void *) throw();
void *func_00382144(void *) throw();
Manager *func_00376720(void *) throw();
Manager *func_00375AC0(void *) throw();
void func_0038219C(void *, const Key &) throw();
void func_003822B8(void *, const Key &) throw();
void func_00376164(void *, const Key &) throw();
void func_00376220(void *, const Key &) throw();
void func_00375870(void *, void *) throw();
void func_003837D8(void *, const Key &) throw();
void func_00383800(void *, const Key &) throw();
void func_00213B34(lua_State *, void *) throw();
extern s32 D_00649910;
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
void func_00111A8C(const char *) throw();
void func_0020A47C(void *) throw();
void func_0020A4E0(void *) throw();
void func_0020DAA4(lua_State *, const char *, const char *, const char *) throw();
void func_0020DB18(lua_State *, const char *, const char *, const char *) throw();
void func_0020DB8C(lua_State *, const char *, const char *) throw();
void func_0020DC00(lua_State *, const char *, const char *, const char *) throw();
void func_0020DD88(lua_State *) throw();
void func_0020DE58(lua_State *) throw();
void func_0020DFFC(lua_State *) throw();
void func_0020E22C(lua_State *) throw();
void func_0020E388(lua_State *) throw();
void func_0020E4C8(lua_State *) throw();
void func_0020E5D8(lua_State *) throw();
void func_0020E7C8(lua_State *) throw();
void func_0020E958(lua_State *) throw();
void func_0020EF04(lua_State *) throw();
void func_0020F080(lua_State *) throw();
void func_0020F230(lua_State *) throw();
void func_0020F678(lua_State *) throw();
void func_0020F988(lua_State *) throw();
void func_0020FAC4(lua_State *) throw();
void func_00210180(lua_State *) throw();
void func_002103A8(lua_State *) throw();
void func_002105A8(lua_State *) throw();
void func_002106F8(lua_State *) throw();
void func_00210D20(lua_State *, const char *, const char *, const char *, const char *) throw();
void func_00210E68(lua_State *, const char *) throw();
void func_00211310(lua_State *, const char *) throw();
void func_00211504(lua_State *, const char *) throw();
void func_002115B0(lua_State *, const char *) throw();
void func_002115E4(lua_State *, const char *) throw();
void func_002117C4(lua_State *, const char *) throw();
void func_0021189C(lua_State *, const char *) throw();
void func_002118E4(lua_State *, const char *) throw();
void func_00211988(lua_State *, const Key &, const Key &, const Key &, const Key &) throw();
void func_00212BA4(lua_State *, const char *, const char *, const char *) throw();
void func_00213194(lua_State *, const char *, const char *, const char *) throw();
void func_002133E8(lua_State *, const char *, const char *, const char *) throw();
void func_002135A8(lua_State *, const char *, const char *, const char *) throw();
void func_00213914(lua_State *, const char *, const char *, const char *) throw();
void func_00213DB0(lua_State *) throw();
void func_00213DE0(lua_State *) throw();
void func_00213E70(lua_State *) throw();
void func_00213EA8(lua_State *) throw();
void func_00213FF4(lua_State *) throw();
void func_002141DC(lua_State *) throw();
void func_00214374(lua_State *) throw();
void func_00214588(lua_State *, const char *) throw();
void func_0022D144(void *) throw();
void func_00371684(const Key &) throw();
void func_00371820(void *) throw();
void func_00371950(void *) throw();
void func_00371EC8(void *) throw();
void func_00373EFC(void *) throw();
void func_00373FC8(void *) throw();
void func_003756B4(void *) throw();
void func_00377248(void *) throw();
void func_00377364(void *) throw();
void func_00379864(void *) throw();
void func_0037B724(void *) throw();
void func_003813EC(void *) throw();
void func_00381D98(void *) throw();
void func_003828C0(void *) throw();
void func_00382904(void *) throw();
void func_0038371C(void *) throw();
void func_0038395C(void *) throw();
void func_00394248(void *) throw();
void func_0039A8E8(void *) throw();
void func_0039F9CC(void *) throw();
void func_003A4604(void *) throw();
void func_003A57F4(void *) throw();
void func_004748D0(void *) throw();
void func_004E0484(void *) throw();
void func_004E0D1C(void *) throw();
void func_004E1208(void *) throw();
void func_004E126C(void *) throw();
void func_004E12D4(void *) throw();
void func_004E1418(void *) throw();
void func_004E148C(void *) throw();
void func_004E14FC(void *) throw();
void func_004E16AC(void *) throw();
void func_004E16F4(void *) throw();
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
static inline bool sameName(const Key &a, const NameCopy &b)
{
    return equalHalf(a.low, (s128)b.low) && equalHalf(a.high, (s128)b.high);
}

extern "C" s32 func_0021498C(lua_State *state)
{
    Key name, model, tag;
    Key type = func_0035AB88(lua_tostring(state, 1));
    name = func_0020D70C(state, 2, D_006E0AB8, 0);
    tag = func_0020D70C(state, 2, D_006E0AC0, 0);
    model = func_0020D70C(state, 2, D_006E0AE0, 0);

    if (!strcmp(type.text(), D_006E1FF0)) {
        func_0020DC00(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2000)) {
        func_0020FAC4(state);
    } else if (!strcmp(type.text(), D_006E2010)) {
        func_0020E388(state);
    } else if (!strcmp(type.text(), D_006E2018)) {
        func_0020E22C(state);
    } else if (!strcmp(type.text(), D_006E2020)) {
        func_0020DFFC(state);
    } else if (!strcmp(type.text(), D_006E2028)) {
        func_0020DE58(state);
    } else if (!strcmp(type.text(), D_006E2030)) {
        func_0020E4C8(state);
    } else if (!strcmp(type.text(), D_006E2040)) {
        func_0020E958(state);
    } else if (!strcmp(type.text(), D_006E2050)) {
        func_00213FF4(state);
    } else if (!strcmp(type.text(), D_006E2060)) {
        func_00213EA8(state);
    } else if (!strcmp(type.text(), D_006E2068)) {
        func_00213E70(state);
    } else if (!strcmp(type.text(), D_006E2078)) {
        func_00213DE0(state);
    } else if (!strcmp(type.text(), D_006E2088)) {
        func_00214374(state);
    } else if (!strcmp(type.text(), D_006E2098)) {
        func_002141DC(state);
    } else if (!strcmp(type.text(), D_006E20A8)) {
        func_00213DB0(state);
    } else if (!strcmp(type.text(), D_006E1EE8) ||
               !strcmp(type.text(), D_006E1F30) ||
               !strcmp(type.text(), D_006E1F08) ||
               !strcmp(type.text(), D_006E1F60) ||
               !strcmp(type.text(), D_006E1EF8) ||
               !strcmp(type.text(), D_006E1F48) ||
               !strcmp(type.text(), D_006E1F10) ||
               !strcmp(type.text(), D_006E1F70) ||
               !strcmp(type.text(), D_006E1F20)) {
        func_00214588(state, type.text());
    } else if (!strcmp(type.text(), D_006E20C0)) {
        func_0020E7C8(state);
    } else if (!strcmp(type.text(), D_006E20D0)) {
        func_0020E5D8(state);
    } else if (!strcmp(type.text(), D_006E20E0)) {
        func_0020DD88(state);
    } else if (!strcmp(type.text(), D_006E20E8)) {
        func_0020EF04(state);
    } else if (!strcmp(type.text(), D_006E20F8)) {
        func_0020F080(state);
    } else if (!strcmp(type.text(), D_006E2100)) {
        func_0020F230(state);
    } else if (!strcmp(type.text(), D_006E2108)) {
        func_0020F678(state);
    } else if (!strcmp(type.text(), D_006E2118)) {
        func_0020F988(state);
    } else if (!strcmp(type.text(), D_006E2120)) {
        func_002106F8(state);
    } else if (!strcmp(type.text(), D_006E2128)) {
        func_002105A8(state);
    } else if (!strcmp(type.text(), D_006E2138)) {
        func_002103A8(state);
    } else if (!strcmp(type.text(), D_006E2140)) {
        func_00210180(state);
    } else if (!strcmp(type.text(), D_006E2150)) {
        func_002135A8(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2158)) {
        func_002133E8(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2168)) {
        func_00213194(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2178)) {
        func_0020DAA4(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2180)) {
        func_0020DB18(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2190)) {
        func_0020DB8C(state, name.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E21A0)) {
        func_00213914(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E21B0)) {
        Key source = func_0020D70C(state, 2, D_006E0AC0, 0);
        Placement *p = func_0020D514(source);
        Key a = func_0020D70C(state, 2, D_006E21C0, 0);
        Key b = func_0020D70C(state, 2, D_006E21D0, 0);
        Key c = func_0020D70C(state, 2, D_006E21E0, 0);
        const char *third = c.emptyLate() ? 0 : c.text();
        const char *second = b.emptyName() ? 0 : b.text();
        const char *first = a.emptyName() ? 0 : a.text();
        s128 rotation = func_0020D49C(p->rotation);
        s128 position = p->position;
        Key target = func_0020D70C(state, 2, D_006E0AB8, 0);
        s32 index = (s32)func_0020D9C8(state, 2, D_006E21E8, 0.0f);
        func_00315A0C(target, position, rotation, index, first, second, third);
    } else if (!strcmp(type.text(), D_006E21B8)) {
        Key source = func_0020D70C(state, 2, D_006E0AC0, 0);
        Placement *p = func_0020D514(source);
        s128 rotation = func_0020D49C(p->rotation);
        s128 position = p->position;
        Key target = func_0020D70C(state, 2, D_006E0AB8, 0);
        Key snap = func_0020D70C(state, 2, D_006E1A28, 0);
        func_00310FEC(target, position, rotation, snap);
    } else if (!strcmp(type.text(), D_006E21F0)) {
        Key cls = func_0020D70C(state, 2, D_006E1210, 0);
        Key option = func_0020D70C(state, 2, D_006E2208, 0);
        Placement *p = func_0020D514(tag);
        s128 scale = p->scale;
        s128 rotation = func_0020D49C(p->rotation);
        func_00180F28(name, cls, option, p->position, rotation, scale);
    } else if (!strcmp(type.text(), D_006E21F8)) {
        func_00210D20(state, name.text(), model.text(), tag.text(), type.text());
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
        func_00211988(state, name, model, tag, type);
    } else if (!strcmp(type.text(), D_006E2240)) {
        func_002118E4(state, name.text());
    } else if (!strcmp(type.text(), D_006E2248)) {
        func_0021189C(state, name.text());
    } else if (!strcmp(type.text(), D_006E2250)) {
        func_00211504(state, name.text());
    } else if (!strcmp(type.text(), D_006E2268)) {
        func_002115E4(state, name.text());
    } else if (!strcmp(type.text(), D_006E2278)) {
        func_002115B0(state, name.text());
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
        alert = func_0020D70C(state, 2, D_006E0AB8, 0);
        func_00371684(alert);
    } else if (!strcmp(type.text(), D_006E2298)) {
        func_00211310(state, name.text());
    } else if (!strcmp(type.text(), D_006E22A8)) {
        func_002117C4(state, name.text());
    } else if (!strcmp(type.text(), D_006E22B8)) {
        func_00210E68(state, name.text());
    } else if (!strcmp(type.text(), D_006E22D0)) {
        struct Phone { Key name, tag, number, target; } record;
        func_004E16F4(&record);
        record.name = func_0020D7F4(state, 2, D_006E0AB8, record.name);
        record.tag = func_0020D7F4(state, 2, D_006E0AC0, record.tag);
        String prefix(D_006E22F0);
        if (!D_00649910)
            prefix = String(D_006E22F0);
        else if (D_00649910 == 1)
            prefix = String(D_006E2310);
        String full = prefix + func_0020D7F4(state, 2, D_006E22F8, record.name).text();
        record.number = func_0035AB88(full.text());
        record.target = func_0020D7F4(state, 2, D_006E2300, record.target);
        func_003813EC(&record);
    } else if (!strcmp(type.text(), D_006E22E0)) {
        Key box = func_0020D70C(state, 2, D_006E0C88, 1);
        Key other = func_0020D7F4(state, 2, D_006E2328, Key((s128)0));
        Placement *start = func_0020D514(box);
        Placement *end = other.empty() ? 0 : func_0020D514(other);
        if (start) {
            Key a = func_0020D70C(state, 2, D_006E2340, 1);
            Key b = func_0020D70C(state, 2, D_006E2350, 1);
            Key c = func_0020D70C(state, 2, D_006E2360, 0);
            Key until = func_0020D70C(state, 2, D_006E17F0, 0);
            u8 flag = func_0020D8FC(state, 2, D_006E2370, 0);
            Key target = func_0020D70C(state, 2, D_006E0AB8, 0);
            func_00372A78(target, start, end, a, b, c, until, flag);
        }
    } else if (!strcmp(type.text(), D_006E2318)) {
        func_00212BA4(state, name.text(), model.text(), tag.text());
    } else if (!strcmp(type.text(), D_006E2380)) {
        struct Record { s128 buf[11]; } record;
        u8 *data = (u8 *)&record;
        func_00379864(data + 0x40);
        Key empty((s128)0);
        FIELD(f32, 0x20) = FIELD(f32, 0x24) = FIELD(f32, 0x28) = FIELD(f32, 0x2C) =
            FIELD(f32, 0x30) = FIELD(f32, 0x34) = FIELD(f32, 0x38) = 0.0f;
        FIELD(Key, 0x0) = name;
        FIELD(f32, 0x20) = func_0020D9C8(state, 2, D_006E23A0, 0.0f);
        FIELD(f32, 0x24) = func_0020D9C8(state, 2, D_006E23B0, 0.0f);
        FIELD(f32, 0x28) = func_0020D9C8(state, 2, D_006E23C0, 0.0f);
        FIELD(f32, 0x2C) = func_0020D9C8(state, 2, D_006E23D0, 0.0f);
        FIELD(f32, 0x30) = func_0020D9C8(state, 2, D_006E23E0, 0.0f);
        FIELD(f32, 0x34) = func_0020D9C8(state, 2, D_006E23F8, 0.0f);
        FIELD(f32, 0x38) = func_0020D9C8(state, 2, D_006E2410, 0.0f);
        func_003828C0(data);
    } else if (!strcmp(type.text(), D_006E2390)) {
        struct Record { s128 buf[9]; } record;
        u8 *data = (u8 *)&record;
        func_004E126C(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0C88, 0);
        FIELD(u8, 0x40) = func_0020D8FC(state, 2, D_006E2440, FIELD(u8, 0x40));
        FIELD(u8, 0x41) = func_0020D8FC(state, 2, D_006E2448, FIELD(u8, 0x41));
        FIELD(u8, 0x42) = func_0020D8FC(state, 2, D_006E2450, FIELD(u8, 0x42));
        FIELD(f32, 0x44) = func_0020D9C8(state, 2, D_006E0CB8, FIELD(f32, 0x44));
        FIELD(f32, 0x48) = func_0020D9C8(state, 2, D_006E0CC8, FIELD(f32, 0x48));
        FIELD(f32, 0x4C) = func_0020D9C8(state, 2, D_006E0CD8, FIELD(f32, 0x4C));
        FIELD(f32, 0x50) = func_0020D9C8(state, 2, D_006E0CE8, FIELD(f32, 0x50));
        FIELD(f32, 0x54) = func_0020D9C8(state, 2, D_006E0CF8, FIELD(f32, 0x54));
        FIELD(f32, 0x58) = func_0020D9C8(state, 2, D_006E0D08, FIELD(f32, 0x58));
        FIELD(Key, 0x60) = func_0020D7F4(state, 2, D_006E2458, FIELD(Key, 0x60));
        FIELD(f32, 0x80) = func_0020D9C8(state, 2, D_006E0D18, FIELD(f32, 0x80));
        FIELD(f32, 0x84) = func_0020D9C8(state, 2, D_006E0D28, FIELD(f32, 0x84));
        func_0037B724(data);
    } else if (!strcmp(type.text(), D_006E2428)) {
        struct Record { s128 buf[9]; } record;
        u8 *data = (u8 *)&record;
        func_004E1208(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = func_0020D7F4(state, 2, D_006E0AD0, FIELD(Key, 0x20));
        FIELD(Key, 0x40) = func_0020D7F4(state, 2, D_006E0B50, FIELD(Key, 0x40));
        FIELD(f32, 0x60) = func_0020D9C8(state, 2, D_006E0D18, FIELD(f32, 0x60));
        FIELD(f32, 0x64) = func_0020D9C8(state, 2, D_006E0D28, FIELD(f32, 0x64));
        f32 x0 = func_0020D9C8(state, 2, D_006E2480, low(FIELD(s128, 0x70)));
        f32 y0 = func_0020D9C8(state, 2, D_006E2490, low(m2c_ee_prot3w(FIELD(s128, 0x70))));
        f32 z0 = func_0020D9C8(state, 2, D_006E24A0, low(m2c_ee_pcpyud(FIELD(s128, 0x70), 0)));
        FIELD(s128, 0x70) = m2c_ee_vec4_bits(x0, y0, z0, 1.0f);
        f32 x1 = func_0020D9C8(state, 2, D_006E24B0, low(FIELD(s128, 0x80)));
        f32 y1 = func_0020D9C8(state, 2, D_006E24C0, low(m2c_ee_prot3w(FIELD(s128, 0x80))));
        f32 z1 = func_0020D9C8(state, 2, D_006E24D0, low(m2c_ee_pcpyud(FIELD(s128, 0x80), 0)));
        FIELD(s128, 0x80) = packVector(x1, y1, z1, 1.0f);
        func_00382904(data);
    } else if (!strcmp(type.text(), D_006E2470)) {
        struct Record { s128 buf[238]; } record;
        u8 *data = (u8 *)&record;
        func_004E12D4(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E1210, 0);
        FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0C88, 0);
        FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E1EB0, 0);
        FIELD(Key, 0xA0) = func_0020D70C(state, 2, D_006E24F0, 0);
        FIELD(u8, 0xC0) = func_0020D8FC(state, 2, D_006E2500, 0);
        FIELD(f32, 0xC4) = func_0020D9C8(state, 2, D_006E1CF0, 0.1f);
        FIELD(u8, 0xED0) = func_0020D8FC(state, 2, D_006E2518, FIELD(u8, 0xED0));
        FIELD(f32, 0xED4) = func_0020D9C8(state, 2, D_006E0D18, FIELD(f32, 0xED4));
        FIELD(f32, 0xED8) = func_0020D9C8(state, 2, D_006E0D28, FIELD(f32, 0xED8));
        FIELD(Key, 0xC50) = func_0020D70C(state, 2, D_006E2530, 0);
        FIELD(Key, 0xC70) = func_0020D70C(state, 2, D_006E2540, 0);
        FIELD(Key, 0xC90) = func_0020D70C(state, 2, D_006E2558, 0);
        FIELD(Key, 0xCB0) = func_0020D70C(state, 2, D_006E2570, 0);
        FIELD(Key, 0xCD0) = func_0020D70C(state, 2, D_006E2588, 0);
        FIELD(Key, 0xCF0) = func_0020D70C(state, 2, D_006E25A0, 0);
        FIELD(Key, 0xD10) = func_0020D70C(state, 2, D_006E25B0, 0);
        FIELD(Key, 0xD30) = func_0020D70C(state, 2, D_006E25C8, 0);
        FIELD(Key, 0xD50) = func_0020D70C(state, 2, D_006E25E0, 0);
        FIELD(Key, 0xD70) = func_0020D70C(state, 2, D_006E25F8, 0);
        FIELD(Key, 0xD90) = func_0020D70C(state, 2, D_006E2610, 0);
        FIELD(Key, 0xDB0) = func_0020D70C(state, 2, D_006E2620, 0);
        FIELD(Key, 0xDD0) = func_0020D70C(state, 2, D_006E2638, 0);
        FIELD(Key, 0xDF0) = func_0020D70C(state, 2, D_006E2650, 0);
        FIELD(Key, 0xE10) = func_0020D70C(state, 2, D_006E2668, 0);
        FIELD(Key, 0xE30) = func_0020D70C(state, 2, D_006E2680, 0);
        FIELD(Key, 0xE50) = func_0020D70C(state, 2, D_006E2690, 0);
        FIELD(Key, 0xE70) = func_0020D70C(state, 2, D_006E26A8, 0);
        FIELD(Key, 0xE90) = func_0020D70C(state, 2, D_006E26C0, 0);
        FIELD(Key, 0xEB0) = func_0020D70C(state, 2, D_006E26D8, 0);
        func_00381D98(data);
    } else if (!strcmp(type.text(), D_006E24E0)) {
        func_00111A8C(name.text());
    } else if (!strcmp(type.text(), D_006E26F0)) {
        struct Record { s128 buf[23]; } record;
        u8 *data = (u8 *)&record;
        func_004E16AC(data);
        FIELD(Key, 0x0) = func_0020D70C(state, 2, D_006E0AB8, 0);
        FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E2710, 0);
        FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E2728, 0);
        FIELD(u8, 0x60) = func_0020D8FC(state, 2, D_006E18B0, 0);
        FIELD(u8, 0x90) = func_0020D8FC(state, 2, D_006E2730, FIELD(u8, 0x90));
        if (FIELD(Key, 0x40) == func_0035AB88(D_006E21B0)) {
            FIELD(Key, 0xA0) = func_0020D70C(state, 3, D_006E0AB8, 0);
            FIELD(Key, 0xC0) = func_0020D70C(state, 3, D_006E0AC0, 0);
            FIELD(s32, 0xE0) = (s32)func_0020D9C8(state, 3, D_006E21E8, 0.0f);
            FIELD(Key, 0xF0) = func_0020D70C(state, 3, D_006E21C0, 0);
            FIELD(Key, 0x110) = func_0020D70C(state, 3, D_006E21D0, 0);
            FIELD(Key, 0x130) = func_0020D70C(state, 3, D_006E21E0, 0);
        } else if (FIELD(Key, 0x40) == func_0035AB88(D_006E2740)) {
            FIELD(Key, 0x70) = func_0020D70C(state, 3, D_006E1040, 0);
        } else if (FIELD(Key, 0x40) == func_0035AB88(D_006E21F0)) {
            FIELD(Key, 0x150) = func_0020D70C(state, 3, D_006E0AC0, 0);
        }
        func_00377364(data);
    } else if (!strcmp(type.text(), D_006E2700)) {
        struct Record { s128 buf[21]; } record;
        u8 *data = (u8 *)&record;
        func_004E1418(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = tag;
        FIELD(Key, 0xA0) = func_0020D70C(state, 2, D_006E2750, 0);
        FIELD(Key, 0x60) = model;
        FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E1B50, 0);
        FIELD(Key, 0xC0) = func_0020D7F4(state, 2, D_006E2760, FIELD(Key, 0xC0));
        FIELD(Key, 0xE0) = func_0020D7F4(state, 2, D_006E2770, FIELD(Key, 0xE0));
        FIELD(Key, 0x100) = func_0020D7F4(state, 2, D_006E2780, FIELD(Key, 0x100));
        FIELD(Key, 0x120) = func_0020D7F4(state, 2, D_006E2790, FIELD(Key, 0x120));
        FIELD(f32, 0x140) = func_0020D9C8(state, 2, D_006E27A0, FIELD(f32, 0x140));
        func_00373FC8(data);
    } else if (!strcmp(type.text(), D_006E2748)) {
        struct Record { s128 buf[19]; } record;
        u8 *data = (u8 *)&record;
        func_004E148C(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = model;
        FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E1B50, 0);
        FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E0AD0, 0);
        FIELD(Key, 0xA0) = func_0020D70C(state, 2, D_006E27C0, 0);
        FIELD(Key, 0xC0) = func_0020D70C(state, 2, D_006E27C8, 0);
        FIELD(Key, 0xE0) = func_0020D70C(state, 2, D_006E27D0, 0);
        FIELD(Key, 0x100) = func_0020D70C(state, 2, D_006E27D8, 0);
        FIELD(void *, 0x120) = lua_touserdata(state, 3);
        FIELD(u8, 0x124) = func_0020D8FC(state, 2, D_006E27E8, 0);
        FIELD(f32, 0x128) = func_0020D9C8(state, 2, D_006E27F8, FIELD(f32, 0x128));
        FIELD(f32, 0x12C) = func_0020D9C8(state, 2, D_006E2808, FIELD(f32, 0x12C));
        func_00371EC8(data);
    } else if (!strcmp(type.text(), D_006E27B0)) {
        struct Record { s128 buf[27]; } record;
        u8 *data = (u8 *)&record;
        func_004E0D1C(data);
        FIELD(void *, 0x20) = lua_touserdata(state, 3);
        FIELD(Key, 0x30) = name;
        FIELD(Key, 0x70) = model;
        FIELD(Key, 0x90) = func_0020D70C(state, 2, D_006E0A80, 0);
        FIELD(Key, 0x50) = func_0020D70C(state, 2, D_006E2830, 0);
        FIELD(Key, 0xB0) = func_0020D70C(state, 2, D_006E2840, 0);
        FIELD(Key, 0xD0) = func_0020D70C(state, 2, D_006E2858, 0);
        FIELD(u8, 0x170) = func_0020D8FC(state, 2, D_006E0F90, FIELD(u8, 0x170));
        FIELD(Key, 0x180) = func_0020D70C(state, 2, D_006E2710, 0);
        FIELD(Key, 0xF0) = func_0020D7F4(state, 2, D_006E2870, FIELD(Key, 0xF0));
        FIELD(Key, 0x110) = func_0020D7F4(state, 2, D_006E2888, FIELD(Key, 0x110));
        FIELD(Key, 0x130) = func_0020D7F4(state, 2, D_006E28A0, FIELD(Key, 0x130));
        FIELD(Key, 0x150) = func_0020D7F4(state, 2, D_006E28B8, FIELD(Key, 0x150));
        FIELD(f32, 0x1A0) = func_0020D9C8(state, 2, D_006E28D0, FIELD(f32, 0x1A0));
        func_00371820(data);
    } else if (!strcmp(type.text(), D_006E2820)) {
        u8 data[0x330] __attribute__((aligned(16)));
        func_004E0484(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0C88, 0);
        FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E2710, 0);
        FIELD(u8, 0xE0) = func_0020D8FC(state, 2, D_006E28F0, FIELD(u8, 0xE0));
        FIELD(f32, 0x2F0) = func_0020D9C8(state, 2, D_006E0D18, FIELD(f32, 0x2F0));
        FIELD(f32, 0x2F4) = func_0020D9C8(state, 2, D_006E0D28, FIELD(f32, 0x2F4));
        FIELD(u8, 0x321) = func_0020D8FC(state, 2, D_006E28F8, FIELD(u8, 0x321));
        FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AD0, 0);
        FIELD(Key, 0x80) = func_0020D7F4(state, 2, D_006E2900, FIELD(Key, 0x80));
        FIELD(Key, 0xA0) = func_0020D7F4(state, 2, D_006E2908, FIELD(Key, 0xA0));
        FIELD(Key, 0xC0) = func_0020D7F4(state, 2, D_006E2910, FIELD(Key, 0xC0));
        FIELD(u8, 0x2F8) = func_0020D8FC(state, 2, D_006E18C0, FIELD(u8, 0x2F8));
        FIELD(Key, 0x300) = func_0020D7F4(state, 2, D_006E1040, FIELD(Key, 0));
        FIELD(u8, 0x320) = func_0020D8FC(state, 2, D_006E2918, FIELD(u8, 0x320));
        FIELD(u8, 0x322) = func_0020D8FC(state, 2, D_006E2928, FIELD(u8, 0x322));
        if (lua_gettop(state) >= 3) {
            lua_pushnil(state);
            while (lua_next(state, 3)) {
                if (lua_type(state, -1) == 4) {
                    Key value = func_0035AB88(lua_tostring(state, -1));
                    Key &entry = FIELD(Key, 0xF0 + (FIELD(s32, 0xE4)++ << 5));
                    entry.high = value.high;
                    entry.low = value.low;
                }
                lua_settop(state, -2);
            }
        }
        if (FIELD(u8, 0x321))
            func_0020A4E0(data);
        else
            func_0020A47C(data);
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
        void *object = func_00382144(func_0038209C(&keys));
        /* matching device: the extra use gives the index the first saved register. */
        asm("" : "+r"(i));
        for (; i < lua_gettop(state) - 1; ++i) {
            lua_pushnil(state);
            s32 index = 0;
            while (lua_next(state, i)) {
                if (lua_type(state, -1) == 4) {
                    if (index == 0)
                        func_0038219C(object, func_0035AB88(lua_tostring(state, -1)));
                    else
                        func_003822B8(object, func_0035AB88(lua_tostring(state, -1)));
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
        void *object = func_00376720(&keys)->get(D_006E1F90);
        for (s32 i = 3; i < lua_gettop(state) - 1; ++i) {
            lua_pushnil(state);
            s32 index = 0;
            while (lua_next(state, i)) {
                if (lua_type(state, -1) == 4) {
                    if (index == 0)
                        func_00376164(object, func_0035AB88(lua_tostring(state, -1)));
                    else if (index > 0)
                        func_00376220(object, func_0035AB88(lua_tostring(state, -1)));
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
        void *object = func_00375AC0(&holder)->get(D_006E1FA0);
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
            func_003756B4(&record);
            while (lua_next(state, i)) {
                if (index == 0)
                    record.first = func_0035AB88(lua_tostring(state, -1));
                else if (index == 1)
                    record.second = func_0035AB88(lua_tostring(state, -1));
                else if (index == 2)
                    record.index = (s32)lua_tonumber(state, -1);
                else if (index == 3)
                    record.limit = record.value = lua_tonumber(state, -1);
                else if (index == 4)
                    record.limit = lua_tonumber(state, -1);
                ++index;
                lua_settop(state, -2);
            }
            func_00375870(object, &record);
        }
    } else if (!strcmp(type.text(), D_006E2960)) {
        struct Record { s128 buf[11]; } record;
        u8 *data = (u8 *)&record;
        func_004748D0(data);
        FIELD(Key, 0x20) = name;
        FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0C88, 0);
        FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0AE0, 0);
        FIELD(Key, 0x80) = func_0020D7F4(state, 2, D_006E1280, FIELD(Key, 0x80));
        FIELD(f32, 0xA0) = func_0020D9C8(state, 2, D_006E2978, FIELD(f32, 0xA0));
        FIELD(f32, 0xA4) = func_0020D9C8(state, 2, D_006E2988, FIELD(f32, 0xA4));
        FIELD(f32, 0xA8) = func_0020D9C8(state, 2, D_006E2998, FIELD(f32, 0xA8));
        func_00371950(data);
    } else if (!strcmp(type.text(), D_006E2968)) {
        u8 data[0x170] __attribute__((aligned(16)));
        func_0038371C(data);
        FIELD(Key, 0x10) = name;
        FIELD(Key, 0x30) = tag;
        FIELD(Key, 0x50) = func_0020D70C(state, 2, D_006E29B8, 0);
        lua_pushnil(state);
        while (lua_next(state, 2)) {
            if (lua_type(state, -2) == 4) {
                Key key = func_0035AB88(lua_tostring(state, -2));
                if (sameName(key, NameCopy(D_006E1FB0))) {
                    s32 table = lua_gettop(state);
                    lua_pushnil(state);
                    while (lua_next(state, table)) {
                        func_003837D8(data, func_0035AB88(lua_tostring(state, -1)));
                        lua_settop(state, -2);
                    }
                } else if (sameName(key, NameCopy(D_006E1FD0))) {
                    s32 table = lua_gettop(state);
                    lua_pushnil(state);
                    while (lua_next(state, table)) {
                        func_00383800(data, func_0035AB88(lua_tostring(state, -1)));
                        lua_settop(state, -2);
                    }
                }
            }
            lua_settop(state, -2);
        }
        func_0038395C(data);
    } else if (!strcmp(type.text(), D_006E29A8)) {
        struct Record { s128 buf[4]; } record;
        u8 *data = (u8 *)&record;
        FIELD(Key, 0x0) = name;
        func_0022D144(data);
    } else if (!strcmp(type.text(), D_006E29C8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        func_003A57F4(data);
        FIELD(Key, 0x0) = tag;
        func_00213B34(state, data);
        func_003A4604(data);
    } else if (!strcmp(type.text(), D_006E29D8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        func_003A57F4(data);
        FIELD(Key, 0x0) = tag;
        func_00213B34(state, data);
        func_0039A8E8(data);
    } else if (!strcmp(type.text(), D_006E29E8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        func_003A57F4(data);
        FIELD(Key, 0x0) = tag;
        func_00213B34(state, data);
        func_00394248(data);
    } else if (!strcmp(type.text(), D_006E29F8)) {
        Vehicle record;
        u8 *data = (u8 *)&record;
        func_003A57F4(data);
        FIELD(Key, 0x0) = tag;
        func_00213B34(state, data);
        func_0039F9CC(data);
    } else if (!strcmp(type.text(), D_006E2A08)) {
        struct Record { s128 buf[10]; } record;
        u8 *data = (u8 *)&record;
        func_004E14FC(data);
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x40) = tag;
        FIELD(Key, 0x60) = model;
        FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E1B50, 0);
        FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E2A20, 0);
        func_00373EFC(data);
    } else if (!strcmp(type.text(), D_006E2A10)) {
        struct Record { s128 buf[6]; } record;
        u8 *data = (u8 *)&record;
        FIELD(Key, 0x0) = name;
        FIELD(Key, 0x20) = tag;
        FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E1E00, 0);
        func_00377248(data);
    }
    return 0;
}
