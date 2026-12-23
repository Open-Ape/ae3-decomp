/* matching device: -mvu0-use-vf1-vf31 enables vector arithmetic. */
/* matching device: -fforce-addr keeps both kind loads relative to the actor. */
#include "game/entity/PlatformEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 provides the identity column and the normalization numerator. */
register Vec unit asm("vf0");

static inline s32 equal(s128 a, s128 b)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test the four packed words together. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Listener;
struct Switch;
struct Params { PlatformEntity *actor; u8 enabled; };
/* matching device: a Hit whose two vectors are 128-bit integers keeps the order of the loads and stores. */
struct Message {
    s128 direction, position;
    f32 power;
    u128 kind;
    s64 serial;
};
struct Reader { void (**vt)(Reader *, Matrix *, s32); };
struct Listener { void (**vt)(Listener *, Entity *, s32, s32, s128); };
struct Switch { void (**vt)(Switch *, s32); };

#ifdef VERSION_SCPS_15096
struct Work {
    Name keys[9];
    Message msg;
    Name first;
    Params params;
    Name last;
    Matrix identity, temp;

    /* Here a slot is the offset of its name. */
    Name &slot(s32 offset) { return *(Name *)((u8 *)this + offset); }
};
enum { FIRST = 0x170, LAST = 0x1A0 };
#else
struct Work {
    Name keys[10];
    Message msg;
    Name extra[3];
    Params params;
    Matrix identity, temp;

    Name &slot(s32 i) { return i < 10 ? keys[i] : extra[i - 10]; }
};
#endif

extern "C" {
extern const char D_0071A9C0[], D_0071A9D0[], D_0071A9E8[], D_0071A9F8[], D_0071AA08[], D_0071AA18[];
extern const char D_0071AA28[], D_0071AA38[], D_0071AA48[], D_0071AA58[], D_0071AA60[];
extern Name D_0071A830, D_0071A860, D_0071A880, D_0071A8A0, D_0071A8C0;
extern Name D_0071A8F0, D_0071A920, D_0071A940, D_0071A970, D_0071A990;
extern s128 D_0071A850, D_0071A8E0, D_0071A910, D_0071A960, D_0071A9B0;
extern s64 D_006A2F28;
void Octaword_fromText(Name *, const char *);
Entity *func_003391EC();
s32 func_0037A8AC(Entity *);
Entity *getPlayer();
Vec func_0037A948();
void func_0037C384(PlatformEntity *);
f32 func_0037B960(const char *, f32);
s32 func_00383324();
u8 func_0037BBAC(const char *);
void func_003830D4(void *, Params *, s32);
void func_00441F40(Matrix *);
}

/* matching device: keep all nine conditional name constructions in the caller. */
static inline __attribute__((always_inline)) bool probe(PlatformEntity *a, Name &slot, const char *text)
{
    Octaword_fromText(&slot, text);
    return equal(a->settings.touchMeaning.lo, slot.lo) && equal(a->settings.touchMeaning.hi, slot.hi);
}

/* matching device: the first test takes the low half and false result from entry. */
static inline u8 firstEmpty(PlatformEntity *a, s128 lo, s32 value)
{
    if (equal(lo, 0))
        value = equal(a->settings.touchMeaning.hi, 0) != 0;
    return (u8)value;
}

static inline bool isEmpty(PlatformEntity *a, s128 lo)
{
    return equal(lo, 0) && equal(a->settings.touchMeaning.hi, 0);
}

/* matching device: group the low-half reduction to leave the branch slot free. */
static inline bool emptyPacked(PlatformEntity *a, s128 lo)
{
    return m2c_ee_eq128(lo, 0) && equal(a->settings.touchMeaning.hi, 0);
}

static inline bool emptyAfterPower(PlatformEntity *a, s128 lo)
{
    s128 eq = m2c_ee_pceqw(lo, 0);
    s128 p = m2c_ee_ppach(0, eq);
    s32 test;
    /* matching device: keep the flag test after the power return value is saved. */
    asm volatile("sltiu %0,%1,1" : "=r"(test) : "r"(~(u64)p));
    return test && equal(a->settings.touchMeaning.hi, 0);
}

static inline bool matches(Name *name, Name &copy, const Name &key)
{
    s128 lo = name->lo;
    s128 low = key.lo;
    s128 high = key.hi;
    /* matching device: store the low half after packing its comparison mask. */
    *(volatile s128 *)&copy.lo = low;
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(lo, low));
    s32 flag;
    /* matching device: keep the high half live until its branch delay slot store. */
    asm("nor %0,$0,%2\n\tsltiu %0,%0,1" : "=r"(flag), "+r"(high) : "r"(packed), "m"(copy.lo));
    copy.hi = high;
    return flag && equal(name->hi, high);
}

/* Each probe constructs a name. Stop at the first match, even though the
   caller only needs the side effects. Empty, First and Last are slot indices.
   The seven middle names start at Base + Step and advance by Step. */
/* matching device: inline each scan so the names share the caller's stack slots. */
template<int Empty, int First, int Step, int Last, int Base>
static inline __attribute__((always_inline)) void scan(PlatformEntity *a, Work &w, s128 initial = 0,
                                                      s128 zero = 0, s32 test = 0)
{
    Name &none = w.slot(Empty);
    if (Empty) {
        none.lo = 0;
        /* matching device: interleave the second clear with the packed comparison. */
        *(volatile s128 *)&none.hi = 0;
    } else {
        /* matching device: use the zero prepared with the first action pointer. */
        *(volatile s128 *)&none.hi = zero;
        none.lo = zero;
    }
    s128 lo = Empty ? a->settings.touchMeaning.lo : initial;
#ifdef VERSION_SCPS_15096
    /* This version does not have the name "damage2player.fire". */
    (void)((Last == LAST ? emptyPacked(a, lo) :
            Empty == 0 ? firstEmpty(a, lo, test) : isEmpty(a, lo)) ||
          probe(a, w.slot(First), D_0071A9C0) ||
          probe(a, w.slot(Base + Step), D_0071A9E8) ||
          probe(a, w.slot(Base + 2 * Step), D_0071A9F8) ||
          probe(a, w.slot(Base + 3 * Step), D_0071AA08) ||
          probe(a, w.slot(Base + 4 * Step), D_0071AA18) ||
          probe(a, w.slot(Base + 5 * Step), D_0071AA28) ||
          probe(a, w.slot(Base + 6 * Step), D_0071AA38) ||
          probe(a, w.slot(Last), D_0071AA48));
#else
    (void)(((Last == 10 || (Empty == 11 && Last == 0)) ? emptyPacked(a, lo) :
            Last == 11 ? emptyAfterPower(a, lo) :
            Empty == 0 ? firstEmpty(a, lo, test) : isEmpty(a, lo)) ||
          probe(a, w.slot(First), D_0071A9C0) ||
          probe(a, w.slot(Base + Step), D_0071A9D0) ||
          probe(a, w.slot(Base + 2 * Step), D_0071A9E8) ||
          probe(a, w.slot(Base + 3 * Step), D_0071A9F8) ||
          probe(a, w.slot(Base + 4 * Step), D_0071AA08) ||
          probe(a, w.slot(Base + 5 * Step), D_0071AA18) ||
          probe(a, w.slot(Base + 6 * Step), D_0071AA28) ||
          probe(a, w.slot(Base + 7 * Step), D_0071AA38) ||
          probe(a, w.slot(Last), D_0071AA48));
#endif
}

static inline Vec lengthSquared(Vec v)
{
    Vec t = __builtin_mips5900_vmul(15, v, v, v);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    return __builtin_mips5900_vaddbc(15, t, t, 4, t);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: transfer the low word of a packed register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline bool nonzero(s128 v)
{
    return getX((Vec)v) != 0 || getX((Vec)m2c_ee_prot3w(v)) != 0 || getX((Vec)m2c_ee_pcpyud(v, 0)) != 0;
}

static inline void reset(PlatformEntity *self, Work &w)
{
    func_00441F40(&w.temp);
    s128 origin = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(origin, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    w.temp.w = origin;
    w.temp.x = x;
    w.temp.y = y;
    w.temp.z = z;
    w.identity = w.temp;
    *(Matrix *)self->change = w.identity;
}

static inline void turnOn(PlatformEntity *self) { ((Switch *)&self->trigger)->vt[0]((Switch *)&self->trigger, 1); }

static inline s64 nextSerial() { return D_006A2F28++; }

static inline void send(PlatformEntity *self, Entity *target, s32 otherShape, Message &m, s128 dir, f32 power, s128 key)
{
    m.direction = dir;
    m.position = 0;
    m.power = power;
    m.kind = key;
    m.serial = nextSerial();
    target->onHit(self, otherShape, (const Hit *)&m);
}

#ifdef VERSION_SCPS_15096
extern "C" void PlatformEntity_onTouch(PlatformEntity *self, Entity *other, s32 otherShape, s32 shape, s128 key)
{
    Work w;
    if (self->snap)
        return;

    Name *action;
    s32 valid;
    s128 initial = self->settings.touchMeaning.lo;
    /* matching device: keep the scratch clear in t4 through the first test. */
    register s128 zero asm("t4") = 0;
    /* matching device: form &self->settings.touchMeaning after the low load and start with a false flag. */
    asm volatile("addiu %0,%3,512\n\tmove %2,$0"
                 : "=r"(action), "+r"(zero), "=r"(valid) : "r"(self), "r"(initial));
    scan<0, 0x20, 0x20, 0x100, 0x20>(self, w, initial, zero, valid);
    if (matches(action, w.keys[8], D_0071A830)) {
        /* matching device: stage the unit Y component in t6 before packing ZW. */
        register f32 one asm("t6") = 1.0f;
        s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 xy = m2c_ee_ppacw_bits(one, 0.0f);
        s128 dir = m2c_ee_ppacw(zw, xy);
        send(self, other, otherShape, w.msg, dir, 10.0f, D_0071A850);
        return;
    }

    s32 special = 0;
    scan<0x100, 0xE0, -0x20, 0, 0xE0>(self, w);
    if (matches(action, w.keys[8], D_0071A860))
        special = other == func_003391EC();
    if (func_0037A8AC(other) || special) {
        scan<0x100, 0xE0, -0x20, 0, 0xE0>(self, w);
        if (matches(action, w.keys[8], D_0071A880)) {
            if (getPlayer()) {
                s128 dir = (s128)self->movement;
                if (__builtin_sqrtf(getX(lengthSquared((Vec)dir))) < 0.01f) {
                    Vec p = func_0037A948();
                    Vec v = __builtin_mips5900_vsub(15, p, self->position, p);
                    Vec len = lengthSquared(v);
                    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, len, 1));
                    dir = (s128)__builtin_mips5900_vmulf(15, v, q, v);
                }
                func_0037C384(self);
                f32 power = func_0037B960(D_0071AA58, 10.0f);
                Entity *target = getPlayer();
                w.msg.direction = dir;
                w.msg.position = 0;
                w.msg.power = power;
                w.msg.kind = D_0071A8E0;
                w.msg.serial = nextSerial();
                target->onHit(self, otherShape, (const Hit *)&w.msg);
            }
        } else {
            scan<0xE0, 0xC0, -0x20, FIRST, 0xC0>(self, w);
            if (matches(action, w.first, D_0071A920)) {
                if (!func_00383324())
                    return;
                if (!self->snap) {
                    func_0037C384(self);
                    w.params.actor = self;
                    w.params.enabled = 0;
                    w.params.enabled = func_0037BBAC(D_0071AA60);
                    void *task = ::operator new(12);
                    func_003830D4(task, &w.params, 0);
                    self->snap = task;
                    turnOn(self);
                    return;
                }
            } else {
                scan<0xE0, 0xC0, -0x20, LAST, 0xC0>(self, w);
                if (matches(action, w.last, D_0071A940)) {
                    Reader *reader = (Reader *)other->query(D_0071A960);
                    if (other == func_003391EC()) {
                        reader->vt[0](reader, (Matrix *)self->dragBase, 2);
                    } else {
                        reader->vt[0](reader, (Matrix *)self->change, 2);
                        if (nonzero(((Matrix *)self->change)->w))
                            *(Matrix *)self->dragBase = *(Matrix *)self->change;
                    }
                    reset(self, w);
                }
            }
        }
        action = (Name *)&self->settings.touchMeaning;
        scan<LAST, FIRST, -0x20, 0x40, 0x120>(self, w);
        s32 trigger = !matches(action, w.last, D_0071A970);
        if (trigger)
            turnOn(self);
        if (other == getPlayer())
            self->touchTime = 0.0f;
        if (matches((Name *)&self->settings.touchKind, w.last, D_0071A990)) {
            s128 dir = m2c_ee_vec4_bits(0, 1, 0, 0);
            if (getPlayer()) {
                Entity *target = getPlayer();
                w.msg.direction = dir;
                w.msg.position = 0;
                w.msg.power = 10.0f;
                w.msg.kind = D_0071A9B0;
                /* matching device: keep the serial store after the virtual method load. */
                *(volatile s64 *)&w.msg.serial = nextSerial();
                target->onHit(self, otherShape, (const Hit *)&w.msg);
            }
        }
    }
    Listener *listener = (Listener *)self->plugin;
    listener->vt[4](listener, other, otherShape, shape, key);
}
#else
extern "C" void PlatformEntity_onTouch(PlatformEntity *self, Entity *other, s32 otherShape, s32 shape, s128 key)
{
    Work w;
    if (self->snap)
        return;

    Name *action;
    s32 valid;
    s128 initial = self->settings.touchMeaning.lo;
    /* matching device: keep the scratch clear in t4 through the first test. */
    register s128 zero asm("t4") = 0;
    /* matching device: form &self->settings.touchMeaning after the low load and start with a false flag. */
    asm volatile("addiu %0,%3,512\n\tmove %2,$0"
                 : "=r"(action), "+r"(zero), "=r"(valid) : "r"(self), "r"(initial));
    scan<0, 1, 1, 9, 1>(self, w, initial, zero, valid);
    if (matches(action, w.keys[9], D_0071A830)) {
        /* matching device: stage the unit Y component in t6 before packing ZW. */
        register f32 one asm("t6") = 1.0f;
        s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
        s128 xy = m2c_ee_ppacw_bits(one, 0.0f);
        s128 dir = m2c_ee_ppacw(zw, xy);
        send(self, other, otherShape, w.msg, dir, 10.0f, D_0071A850);
        return;
    }

    s32 special = 0;
    scan<9, 8, -1, 0, 8>(self, w);
    if (matches(action, w.keys[9], D_0071A860))
        special = other == func_003391EC();
    if (func_0037A8AC(other) || special) {
        s32 reacts = false;
        scan<9, 8, -1, 0, 8>(self, w);
        if (matches(action, w.keys[9], D_0071A880) ||
            (scan<8, 7, -1, 10, 7>(self, w), matches(action, w.extra[0], D_0071A8A0)))
            reacts = true;
        /* matching device: narrow the combined result at the branch. */
        if ((u8)reacts) {
            if (getPlayer()) {
                s128 dir = (s128)self->movement;
                if (__builtin_sqrtf(getX(lengthSquared((Vec)dir))) < 0.01f) {
                    Vec p = func_0037A948();
                    Vec v = __builtin_mips5900_vsub(15, p, self->position, p);
                    Vec len = lengthSquared(v);
                    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, len, 1));
                    dir = (s128)__builtin_mips5900_vmulf(15, v, q, v);
                }
                Name *type = (Name *)&self->settings.touchMeaning;
                func_0037C384(self);
                f32 power = func_0037B960(D_0071AA58, 10.0f);
                scan<8, 7, -1, 11, 7>(self, w);
                if (matches(type, w.extra[1], D_0071A8C0)) {
                    send(self, getPlayer(), otherShape, w.msg, dir, power, D_0071A8E0);
                } else {
                    scan<8, 7, -1, 12, 7>(self, w);
                    if (matches(type, w.extra[2], D_0071A8F0))
                        send(self, getPlayer(), otherShape, w.msg, dir, power, D_0071A910);
                }
            }
        } else {
            action = (Name *)&self->settings.touchMeaning;
            scan<12, 11, -1, 1, 9>(self, w);
            if (matches(action, w.extra[2], D_0071A920)) {
                if (!func_00383324())
                    return;
                if (!self->snap) {
                    func_0037C384(self);
                    w.params.actor = self;
                    w.params.enabled = 0;
                    w.params.enabled = func_0037BBAC(D_0071AA60);
                    void *task = ::operator new(12);
                    func_003830D4(task, &w.params, 0);
                    self->snap = task;
                    turnOn(self);
                    return;
                }
            } else {
                scan<11, 8, -1, 0, 8>(self, w);
                if (matches(action, w.extra[1], D_0071A940)) {
                    Reader *reader = (Reader *)other->query(D_0071A960);
                    if (other == func_003391EC()) {
                        reader->vt[0](reader, (Matrix *)self->dragBase, 2);
                    } else {
                        reader->vt[0](reader, (Matrix *)self->change, 2);
                        if (nonzero(((Matrix *)self->change)->w))
                            *(Matrix *)self->dragBase = *(Matrix *)self->change;
                    }
                    reset(self, w);
                }
            }
        }
        action = (Name *)&self->settings.touchMeaning;
        scan<12, 11, -1, 3, 11>(self, w);
        s32 trigger = !matches(action, w.extra[2], D_0071A970);
        if (trigger)
            turnOn(self);
        if (other == getPlayer())
            self->touchTime = 0.0f;
        if (matches((Name *)&self->settings.touchKind, w.extra[2], D_0071A990)) {
            s128 dir = m2c_ee_vec4_bits(0, 1, 0, 0);
            if (getPlayer()) {
                Entity *target = getPlayer();
                w.msg.direction = dir;
                w.msg.position = 0;
                w.msg.power = 10.0f;
                w.msg.kind = D_0071A9B0;
                /* matching device: keep the serial store after the virtual method load. */
                *(volatile s64 *)&w.msg.serial = nextSerial();
                target->onHit(self, otherShape, (const Hit *)&w.msg);
            }
        }
    }
    Listener *listener = (Listener *)self->plugin;
    listener->vt[4](listener, other, otherShape, shape, key);
}
#endif
