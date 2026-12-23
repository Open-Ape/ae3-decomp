/* Reaction of a configurable actor to another object. The kind name in the settings selects which contacts count.
   Layouts are inferred from the accesses here and from the constructor of the same class. */
#include "game/entity/RangeSwitchEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

struct Name;
struct Matrix;
struct List;
struct Link;
struct LinkSource;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
void func_00441F40(Matrix *);
void Octaword_fromText(Name *, const char *);
}

struct Key { union { u128 q[2]; char text[32]; }; };
struct Name : Key {
    Name() { q[0] = 0; q[1] = 0; }
    Name(const char *text) { Octaword_fromText(this, text); }
    Name(const Key &n) { q[0] = n.q[0]; q[1] = n.q[1]; }
};

static inline s32 equal(u128 a, u128 b)
{
    u128 mask = (u128)__builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)__builtin_mips5900_pceqw((v4si)a, (v4si)b));
    u64 lanes = ~(u64)mask;
    s32 same;
    /* matching device: turn the inverted lane mask into a flag. */
    __asm__("sltiu %0,%1,1" : "=r"(same) : "r"(lanes));
    return same;
}
static inline s32 equalPlain(u128 a, u128 b)
{
    u128 mask = (u128)__builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)__builtin_mips5900_pceqw((v4si)a, (v4si)b));
    u64 lanes;
    /* matching device: invert the packed mask as one instruction. */
    __asm__("nor %0,$0,%1" : "=r"(lanes) : "r"((u64)mask));
    /* matching device: the 64-bit test and the 32-bit result share t7, so the test stays separate from the branch. */
    register s64 test asm("t7") = lanes == 0;
    register s32 result asm("t7");
    s32 same = result;
    return same;
}
static inline bool same(const Key &a, const Key &b) { return equal(a.q[0], b.q[0]) && equal(a.q[1], b.q[1]); }

struct Vec4 { u128 q; };
struct Matrix {
    Vec4 r[4];
    Matrix() { func_00441F40(this); }
};
static inline u128 Pair(f32 lo, f32 hi)
{
    u128 r;
    /* matching device: pack two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = Pair(x, y), zw = Pair(z, w);
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

extern "C" s64 D_006A2F28;
static inline s64 NextId() { return D_006A2F28++; }
struct Contact {
    Vec4 up, zero;
    f32 power;
    u8 pad24[0xC];
    u128 type;
    s64 id;
#ifdef VERSION_SCPS_15096
    Contact() {}
#endif
    Contact(u128 u, u128 z, f32 p, u128 t) { up.q = u; zero.q = z; power = p; type = t; id = NextId(); }
};
struct ModeTable { s32 (*mode)(void *); };
struct Link { u32 w[3]; };
struct LinkSource { RangeSwitchEntity *owner; bool used; LinkSource(RangeSwitchEntity *s) : owner(s), used(false) {} };

/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
extern const char D_0071B098[], D_0071B0A8[], D_0071B198[], D_0071B1C0[], D_0071B590[], D_0071B5A0[], D_0071B5B0[],
    D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B608[], D_0071B618[], D_0071B628[], D_0071B630[];
extern u128 D_0071B530, D_0071B540, D_0071B550, D_0071B560, D_0071B570, D_0071B580;
extern s32 D_0064991C;
s32 func_0037A8AC(Entity *);
Entity *getPlayer();
s32 isPlayer(Entity *);
s32 func_00383324();
void func_003830D4(Link *, const LinkSource &, const Matrix *);
void func_00383210(const Matrix *);
void EntityStateMachine_onTouch(void *, Entity *, s32, u128);
void func_00375E28(List *, const Name &);
void func_00372360(void *, RangeSwitchEntity *);
void func_00605748(RangeSwitchEntity *, s32, const Key &);
f32 Timer_get(f32 *);
#ifdef VERSION_SCPS_15096
extern u128 D_JP_006F8580;
u128 func_0044BD3C(f32, f32, f32, f32);
void func_0037C384(RangeSwitchEntity *);
f32 func_0037B960(const char *, f32);
void func_0048C3A4(Contact *, u128, u128, u128, f32, s64);
#endif
}

static inline bool isEmptyKind(const RangeSwitchEntity *self, const Name &n) { return equalPlain(self->settings.touchMeaning.lo, n.q[0]) && equalPlain(self->settings.touchMeaning.hi, n.q[1]); }
static inline bool isKind(const RangeSwitchEntity *self, const Name &n) { return equal(self->settings.touchMeaning.lo, n.q[0]) && equal(self->settings.touchMeaning.hi, n.q[1]); }
static inline bool isState(const RangeSwitchEntity *self, const Name &n) { return equal(self->settings.state.lo, n.q[0]) && equal(self->settings.state.hi, n.q[1]); }
static inline bool noAnimation(const RangeSwitchEntity *self) { return equal(self->settings.animation.lo, 0) && equal(self->settings.animation.hi, 0); }
static inline bool isModel(const RangeSwitchEntity *self, const Name &n) { return equal(self->settings.model.lo, n.q[0]) && equal(self->settings.model.hi, n.q[1]); }
static inline bool takes(const RangeSwitchEntity *self, const Entity *o) { return equal(o->name.lo, self->settings.only.lo) && equal(o->name.hi, self->settings.only.hi); }
static inline bool refuses(const RangeSwitchEntity *self, const Entity *o) { return !takes(self, o); }
static inline bool notModel(const RangeSwitchEntity *self, const Name &n) { return !isModel(self, n); }
static inline bool ownedBy(const RangeSwitchEntity *self, const Entity *o) { return equal(o->name.lo, self->settings.monkey.lo) && equal(o->name.hi, self->settings.monkey.hi); }
static inline bool isOnly(const RangeSwitchEntity *self, const Name &n) { return equal(self->settings.only.lo, n.q[0]) && equal(self->settings.only.hi, n.q[1]); }

/* The known kinds are checked first; the answer of that check is not used. */
static inline const Key &kind(const RangeSwitchEntity *self)
{
    const Key &k = (const Key &)self->settings.touchMeaning;
#ifdef VERSION_SCPS_15096
    isEmptyKind(self, Name()) || isKind(self, Name(D_0071B5A0)) || isKind(self, Name(D_0071B5C8))
        || isKind(self, Name(D_0071B5D8)) || isKind(self, Name(D_0071B5E8))
        || isKind(self, Name(D_0071B5F8)) || isKind(self, Name(D_0071B590))
        || isKind(self, Name(D_0071B608)) || isKind(self, Name(D_0071B618));
#else
    isEmptyKind(self, Name()) || isKind(self, Name(D_0071B5A0)) || isKind(self, Name(D_0071B5B0))
        || isKind(self, Name(D_0071B5C8)) || isKind(self, Name(D_0071B5D8))
        || isKind(self, Name(D_0071B5E8)) || isKind(self, Name(D_0071B5F8))
        || isKind(self, Name(D_0071B590)) || isKind(self, Name(D_0071B608))
        || isKind(self, Name(D_0071B618));
#endif
    return k;
}
static inline s32 lasting(const RangeSwitchEntity *self)
{
    /* matching device: hold the answer as a word and test its low bit. */
    s32 r = isState(self, Name(D_0071B0A8)) || isState(self, Name(D_0071B098)) || isState(self, Name(D_0071B198))
        || isState(self, Name(D_0071B1C0));
    return r & 1;
}
#ifdef VERSION_SCPS_15096
/* Hits the player with the power from the setting "dmgpow". */
static inline void hurtPlayer(RangeSwitchEntity *self, s32 where)
{
    u128 up = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    if (getPlayer()) {
        func_0037C384(self);
        f32 power = func_0037B960("dmgpow", 10.0f);
        Entity *player = getPlayer();
        Contact contact;
        func_0048C3A4(&contact, D_JP_006F8580, up, 0, power, NextId());
        player->onHit(self, where, (const Hit *)&contact);
    }
}
#endif

static inline bool findMatrix(Entity *object, u128 point, Matrix *out) { return object->getMatrix(point, out); }

extern "C" void RangeSwitchEntity_onTouch(RangeSwitchEntity *self, Entity *who, s32 where, s32 event, u128 data)
{
    if (!self->frames)
        return;
    if (!(isOnly(self, Name()))) {
        if (refuses(self, who))
            return;
    }
    if (who->query(D_0071B530)) {
        self->touched = true;
        return;
    }
    if (self->settings.enemyOnly) {
        if (who->kind == 3 && ownedBy(self, who))
            self->touched = true;
        return;
    }
    if (same(kind(self), Name(D_0071B590))) {
        if (func_0037A8AC(who) && D_0064991C == 7)
            self->touched = true;
        return;
    } else if (same(kind(self), Name(D_0071B608))) {
        if (func_0037A8AC(who) && D_0064991C == 1)
            self->touched = true;
        return;
    } else if (same(kind(self), Name(D_0071B5F8))) {
        if (func_0037A8AC(who) && D_0064991C == 7) {
            Entity *game = getPlayer();
            void *mode = game->query(D_0071B540);
            if ((*(ModeTable **)mode)->mode(mode) == 5)
                self->touched = true;
        }
        return;
    } else if (same(kind(self), Name(D_0071B618))) {
        if (!func_00383324())
            return;
        if (func_0037A8AC(who)) {
            if (!self->snap) {
                LinkSource source(self);
                Matrix place;
                Link *link;
                if (findMatrix(self, D_0071B550, &place)) {
                    link = (Link *)::operator new(sizeof(Link));
                    func_003830D4(link, source, &place);
                } else {
                    link = (Link *)::operator new(sizeof(Link));
                    func_003830D4(link, source, 0);
                }
                self->snap = link;
            }
            Matrix place;
            if (findMatrix(self, D_0071B560, &place))
                func_00383210(&place);
        }
    } else if (same(kind(self), Name(D_0071B5E8))) {
        if (func_0037A8AC(who)) {
            self->touched = true;
        } else {
            void *other = who->query(D_0071B570);
            if (other)
                func_00372360(other, self);
        }
        return;
#ifdef VERSION_SCPS_15096
    } else if (same(kind(self), Name(D_0071B5A0))) {
        if (isPlayer(who)) {
            if (noAnimation(self))
                hurtPlayer(self, where);
            /* matching device: the empty branch keeps the order of the two calls' tests. */
            if (Timer_get(&self->time) == self->animationLength && notModel(self, Name(D_0071B630)))
                ;
            else
                hurtPlayer(self, where);
        }
#else
    } else if (same(kind(self), Name(D_0071B5A0)) || same(kind(self), Name(D_0071B5B0))) {
        if (isPlayer(who)) {
            if (noAnimation(self))
                func_00605748(self, where, Key(kind(self)));
            /* matching device: the empty branch keeps the order of the two calls' tests. */
            if (Timer_get(&self->time) == self->animationLength && notModel(self, Name(D_0071B630)))
                ;
            else
                func_00605748(self, where, Key(kind(self)));
        }
#endif
    } else if (same(kind(self), Name(D_0071B5C8))) {
        Contact contact(Pack(0.0f, 1.0f, 0.0f, 0.0f), 0, 10.0f, D_0071B580);
        who->onHit(self, where, (const Hit *)&contact);
        return;
    }
    if (func_0037A8AC(who) || lasting(self)) {
        if (func_0037A8AC(who) && !isState(self, Name(D_0071B1C0))) {
            self->touched = true;
            self->touches++;
        }
        EntityStateMachine_onTouch(self->states, who, event, data);
        EntityStateMachine_onTouch(self->extraStates, who, event, data);
    }
    if (func_0037A8AC(who))
        func_00375E28((List *)self->events, Name(D_0071B628));
}
