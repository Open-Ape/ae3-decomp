/* Reaction of a configurable actor to another object. The kind name in the settings selects which contacts count.
   Layouts are inferred from the accesses here and from the constructor of the same class. */
#include "game/entity/RangeSwitchEntity.h"
#include "name_compare.h"
#include "game/entity/parts.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Name;
struct Matrix;
struct List;
struct Link;
struct LinkSource;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
void Matrix_construct(Matrix *);
void Octaword_fromText(Name *, const char *);
}

struct Key { union { u128 q[2]; char text[32]; }; };
struct Name : Key {
    Name() { q[0] = 0; q[1] = 0; }
    Name(const char *text) { Octaword_fromText(this, text); }
    Name(const Key &n) { q[0] = n.q[0]; q[1] = n.q[1]; }
};

static inline bool same(const Key &a, const Key &b) { return sameName(a.q[0], b.q[0]) && sameName(a.q[1], b.q[1]); }

struct Vec4 { u128 q; };
struct Matrix {
    Vec4 r[4];
    Matrix() { Matrix_construct(this); }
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
struct Link { u32 w[3]; };
struct LinkSource { RangeSwitchEntity *owner; bool used; LinkSource(RangeSwitchEntity *s) : owner(s), used(false) {} };

/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
extern const char D_0071B098[], D_0071B0A8[], D_0071B198[], D_0071B1C0[], D_0071B590[], D_0071B5A0[], D_0071B5B0[],
    D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B608[], D_0071B618[], D_0071B628[], D_0071B630[];
extern u128 D_0071B530, D_0071B540, D_0071B550, D_0071B560, D_0071B570, D_0071B580;
extern s32 D_0064991C;
s32 entity_existsAndIsPlayer(Entity *);
Entity *getPlayer();
s32 isPlayer(Entity *);
s32 snapPlayer_isReady();
void SnapPlayer_construct(Link *, const LinkSource &, const Matrix *);
void snapPlayer_hold(const Matrix *);
void EntityStateMachine_onTouch(void *, Entity *, s32, u128);
void EvInterface_raise(List *, const Name &);
void CarInterface_addTouched(void *, RangeSwitchEntity *);
void RangeSwitchEntity_hitPlayer(RangeSwitchEntity *, s32, const Key &);
f32 Timer_get(f32 *);
#ifdef VERSION_SCPS_15096
extern u128 D_JP_006F8580;
u128 simd_Vector_make(f32, f32, f32, f32);
void luaParam_setNamespaceFromEntity(RangeSwitchEntity *);
f32 luaParam_getNumber(const char *, f32);
void Hit_construct(Contact *, u128, u128, u128, f32, s64);
#endif
}

static inline bool isEmptyKind(const RangeSwitchEntity *self, const Name &n) { return sameNameAsm2(self->settings.touchMeaning.lo, n.q[0]) && sameNameAsm2(self->settings.touchMeaning.hi, n.q[1]); }
static inline bool isKind(const RangeSwitchEntity *self, const Name &n) { return sameName(self->settings.touchMeaning.lo, n.q[0]) && sameName(self->settings.touchMeaning.hi, n.q[1]); }
static inline bool isState(const RangeSwitchEntity *self, const Name &n) { return sameName(self->settings.state.lo, n.q[0]) && sameName(self->settings.state.hi, n.q[1]); }
static inline bool noAnimation(const RangeSwitchEntity *self) { return emptyName(self->settings.animation.lo) && emptyName(self->settings.animation.hi); }
static inline bool isModel(const RangeSwitchEntity *self, const Name &n) { return sameName(self->settings.model.lo, n.q[0]) && sameName(self->settings.model.hi, n.q[1]); }
static inline bool takes(const RangeSwitchEntity *self, const Entity *o) { return sameName(o->name.lo, self->settings.only.lo) && sameName(o->name.hi, self->settings.only.hi); }
static inline bool refuses(const RangeSwitchEntity *self, const Entity *o) { return !takes(self, o); }
static inline bool notModel(const RangeSwitchEntity *self, const Name &n) { return !isModel(self, n); }
static inline bool ownedBy(const RangeSwitchEntity *self, const Entity *o) { return sameName(o->name.lo, self->settings.monkey.lo) && sameName(o->name.hi, self->settings.monkey.hi); }
static inline bool isOnly(const RangeSwitchEntity *self, const Name &n) { return sameName(self->settings.only.lo, n.q[0]) && sameName(self->settings.only.hi, n.q[1]); }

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
    u128 up = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    if (getPlayer()) {
        luaParam_setNamespaceFromEntity(self);
        f32 power = luaParam_getNumber("dmgpow", 10.0f);
        Entity *player = getPlayer();
        Contact contact;
        Hit_construct(&contact, D_JP_006F8580, up, 0, power, NextId());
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
        if (entity_existsAndIsPlayer(who) && D_0064991C == 7)
            self->touched = true;
        return;
    } else if (same(kind(self), Name(D_0071B608))) {
        if (entity_existsAndIsPlayer(who) && D_0064991C == 1)
            self->touched = true;
        return;
    } else if (same(kind(self), Name(D_0071B5F8))) {
        if (entity_existsAndIsPlayer(who) && D_0064991C == 7) {
            Entity *game = getPlayer();
            PlayerPart *playerPart = (PlayerPart *)game->query(D_0071B540);
            if (playerPart->action() == 5)
                self->touched = true;
        }
        return;
    } else if (same(kind(self), Name(D_0071B618))) {
        if (!snapPlayer_isReady())
            return;
        if (entity_existsAndIsPlayer(who)) {
            if (!self->snap) {
                LinkSource source(self);
                Matrix place;
                Link *link;
                if (findMatrix(self, D_0071B550, &place)) {
                    link = (Link *)::operator new(sizeof(Link));
                    SnapPlayer_construct(link, source, &place);
                } else {
                    link = (Link *)::operator new(sizeof(Link));
                    SnapPlayer_construct(link, source, 0);
                }
                self->snap = link;
            }
            Matrix place;
            if (findMatrix(self, D_0071B560, &place))
                snapPlayer_hold(&place);
        }
    } else if (same(kind(self), Name(D_0071B5E8))) {
        if (entity_existsAndIsPlayer(who)) {
            self->touched = true;
        } else {
            CarPart *car = (CarPart *)who->query(D_0071B570);
            if (car)
                CarInterface_addTouched(car, self);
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
                RangeSwitchEntity_hitPlayer(self, where, Key(kind(self)));
            /* matching device: the empty branch keeps the order of the two calls' tests. */
            if (Timer_get(&self->time) == self->animationLength && notModel(self, Name(D_0071B630)))
                ;
            else
                RangeSwitchEntity_hitPlayer(self, where, Key(kind(self)));
        }
#endif
    } else if (same(kind(self), Name(D_0071B5C8))) {
        Contact contact(Pack(0.0f, 1.0f, 0.0f, 0.0f), 0, 10.0f, D_0071B580);
        who->onHit(self, where, (const Hit *)&contact);
        return;
    }
    if (entity_existsAndIsPlayer(who) || lasting(self)) {
        if (entity_existsAndIsPlayer(who) && !isState(self, Name(D_0071B1C0))) {
            self->touched = true;
            self->touches++;
        }
        EntityStateMachine_onTouch(self->states, who, event, data);
        EntityStateMachine_onTouch(self->extraStates, who, event, data);
    }
    if (entity_existsAndIsPlayer(who))
        EvInterface_raise((List *)self->events, Name(D_0071B628));
}
