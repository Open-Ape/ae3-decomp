/* Reaction of a configurable actor to another object. The kind name in the settings selects which contacts count.
   Layouts are inferred from the accesses here and from the constructor of the same class. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

struct Name;
struct Matrix;
struct Self;
struct Object;
struct Machine;
struct List;
struct Link;
struct LinkSource;
/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
void func_00441F40(Matrix *);
void func_0035AB88(Name *, const char *);
}

struct Key { union { u128 q[2]; char text[32]; }; };
struct Name : Key {
    Name() { q[0] = 0; q[1] = 0; }
    Name(const char *text) { func_0035AB88(this, text); }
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

#define NAME_TEST(test, field) \
    bool test(const Name &n) const { return equal(field.q[0], n.q[0]) && equal(field.q[1], n.q[1]); }
struct Params {
    u8 pad0[0x80];
    Key state;
    u8 padA0[0x20];
    Key model, clip;
    u8 pad100[0x2C0];
    Key kind;
    u8 pad3E0[0xB3];
    bool byOwner;
    u8 pad494[0xC];
    Key owner;
    u8 pad4C0[0xB0];
    Key only;
};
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
struct ObjectTable {
    void *pad[2];
    Object *(*find)(Object *, u128);
    s32 (*place)(Self *, u128, Matrix *);
    void *pad10[2];
    s32 (*hit)(Object *, Self *, Vec4 *, const Contact *);
};
struct Object {
    ObjectTable *vt;
    u8 pad4[0xC];
    Key key;
    u8 pad30[0x18];
    s32 team;
};
struct ModeTable { s32 (*mode)(Object *); };
struct Link { u32 w[3]; };
struct LinkSource { Self *owner; bool used; LinkSource(Self *s) : owner(s), used(false) {} };

/* matching device: these prototypes name the structures of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
extern const char D_0071B098[], D_0071B0A8[], D_0071B198[], D_0071B1C0[], D_0071B590[], D_0071B5A0[], D_0071B5B0[],
    D_0071B5C8[], D_0071B5D8[], D_0071B5E8[], D_0071B5F8[], D_0071B608[], D_0071B618[], D_0071B628[], D_0071B630[];
extern u128 D_0071B530, D_0071B540, D_0071B550, D_0071B560, D_0071B570, D_0071B580;
extern s32 D_0064991C;
s32 func_0037A8AC(Object *);
Object *func_00221644();
s32 func_00221668(Object *);
s32 func_00383324();
void func_003830D4(Link *, const LinkSource &, const Matrix *);
void func_00383210(const Matrix *);
void func_003787E8(Machine *, Object *, s32, u128);
void func_00375E28(List *, const Name &);
void func_00372360(Object *, Self *);
void func_00605748(Self *, Vec4 *, const Key &);
f32 func_0037A6E4(f32 *);
#ifdef VERSION_SCPS_15096
extern u128 D_JP_006F8580;
u128 func_0044BD3C(f32, f32, f32, f32);
void func_0037C384(Self *);
f32 func_0037B960(const char *, f32);
void func_0048C3A4(Contact *, u128, u128, u128, f32, s64);
#endif
}

struct Self {
    ObjectTable *vt;
    u8 pad4[0x5C];
    Params params;
    u8 pad5F0[0x1C];
    bool active;
    u8 pad60D[0x33];
    Machine *model_states, *states, *extra_states;
    void *model;
    f32 timer;
    u8 pad654[0xBC];
    f32 length;
    u8 pad714[0x14C];
    s32 count;
    u8 pad864[0x20];
    s32 enabled;
    u8 pad888[0x2C];
    u32 list[2];
    void *effect;
    s32 w8C0;
    Link *link;

    bool isEmptyKind(const Name &n) const { return equalPlain(params.kind.q[0], n.q[0]) && equalPlain(params.kind.q[1], n.q[1]); }
    NAME_TEST(isKind, params.kind)
    NAME_TEST(isState, params.state)
    bool noClip() const { return equal(params.clip.q[0], 0) && equal(params.clip.q[1], 0); }
    NAME_TEST(isModel, params.model)
    bool takes(const Object *o) const { return equal(o->key.q[0], params.only.q[0]) && equal(o->key.q[1], params.only.q[1]); }
    bool refuses(const Object *o) const { return !takes(o); }
    bool notModel(const Name &n) const { return !isModel(n); }
    bool ownedBy(const Object *o) const { return equal(o->key.q[0], params.owner.q[0]) && equal(o->key.q[1], params.owner.q[1]); }
    NAME_TEST(isOnly, params.only)

    /* The known kinds are checked first; the answer of that check is not used. */
    const Key &kind() const
    {
        const Key &k = params.kind;
#ifdef VERSION_SCPS_15096
        isEmptyKind(Name()) || isKind(Name(D_0071B5A0)) || isKind(Name(D_0071B5C8))
            || isKind(Name(D_0071B5D8)) || isKind(Name(D_0071B5E8))
            || isKind(Name(D_0071B5F8)) || isKind(Name(D_0071B590))
            || isKind(Name(D_0071B608)) || isKind(Name(D_0071B618));
#else
        isEmptyKind(Name()) || isKind(Name(D_0071B5A0)) || isKind(Name(D_0071B5B0))
            || isKind(Name(D_0071B5C8)) || isKind(Name(D_0071B5D8))
            || isKind(Name(D_0071B5E8)) || isKind(Name(D_0071B5F8))
            || isKind(Name(D_0071B590)) || isKind(Name(D_0071B608))
            || isKind(Name(D_0071B618));
#endif
        return k;
    }
    s32 lasting() const
    {
        /* matching device: hold the answer as a word and test its low bit. */
        s32 r = isState(Name(D_0071B0A8)) || isState(Name(D_0071B098)) || isState(Name(D_0071B198))
            || isState(Name(D_0071B1C0));
        return r & 1;
    }
#ifdef VERSION_SCPS_15096
    /* Hits the player with the power from the settings. */
    void hurtPlayer(Vec4 *where)
    {
        u128 up = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
        if (func_00221644()) {
            func_0037C384(this);
            f32 power = func_0037B960("dmgpow", 10.0f);
            Object *player = func_00221644();
            Contact contact;
            func_0048C3A4(&contact, D_JP_006F8580, up, 0, power, NextId());
            player->vt->hit(player, this, where, &contact);
        }
    }
#endif
};

extern "C" void func_005FEFE8(Self *self, Object *who, Vec4 *where, s32 event, u128 data)
{
    if (!self->enabled)
        return;
    if (!(self->isOnly(Name()))) {
        if (self->refuses(who))
            return;
    }
    if (who->vt->find(who, D_0071B530)) {
        self->active = true;
        return;
    }
    if (self->params.byOwner) {
        if (who->team == 3 && self->ownedBy(who))
            self->active = true;
        return;
    }
    if (same(self->kind(), Name(D_0071B590))) {
        if (func_0037A8AC(who) && D_0064991C == 7)
            self->active = true;
        return;
    } else if (same(self->kind(), Name(D_0071B608))) {
        if (func_0037A8AC(who) && D_0064991C == 1)
            self->active = true;
        return;
    } else if (same(self->kind(), Name(D_0071B5F8))) {
        if (func_0037A8AC(who) && D_0064991C == 7) {
            Object *game = func_00221644();
            Object *mode = game->vt->find(game, D_0071B540);
            if (((ModeTable *)mode->vt)->mode(mode) == 5)
                self->active = true;
        }
        return;
    } else if (same(self->kind(), Name(D_0071B618))) {
        if (!func_00383324())
            return;
        if (func_0037A8AC(who)) {
            if (!self->link) {
                LinkSource source(self);
                Matrix place;
                Link *link;
                if ((u8)self->vt->place(self, D_0071B550, &place)) {
                    link = (Link *)::operator new(sizeof(Link));
                    func_003830D4(link, source, &place);
                } else {
                    link = (Link *)::operator new(sizeof(Link));
                    func_003830D4(link, source, 0);
                }
                self->link = link;
            }
            Matrix place;
            if ((u8)self->vt->place(self, D_0071B560, &place))
                func_00383210(&place);
        }
    } else if (same(self->kind(), Name(D_0071B5E8))) {
        if (func_0037A8AC(who)) {
            self->active = true;
        } else {
            Object *other = who->vt->find(who, D_0071B570);
            if (other)
                func_00372360(other, self);
        }
        return;
#ifdef VERSION_SCPS_15096
    } else if (same(self->kind(), Name(D_0071B5A0))) {
        if (func_00221668(who)) {
            if (self->noClip())
                self->hurtPlayer(where);
            /* matching device: the empty branch keeps the order of the two calls' tests. */
            if (func_0037A6E4(&self->timer) == self->length && self->notModel(Name(D_0071B630)))
                ;
            else
                self->hurtPlayer(where);
        }
#else
    } else if (same(self->kind(), Name(D_0071B5A0)) || same(self->kind(), Name(D_0071B5B0))) {
        if (func_00221668(who)) {
            if (self->noClip())
                func_00605748(self, where, Key(self->kind()));
            /* matching device: the empty branch keeps the order of the two calls' tests. */
            if (func_0037A6E4(&self->timer) == self->length && self->notModel(Name(D_0071B630)))
                ;
            else
                func_00605748(self, where, Key(self->kind()));
        }
#endif
    } else if (same(self->kind(), Name(D_0071B5C8))) {
        Contact contact(Pack(0.0f, 1.0f, 0.0f, 0.0f), 0, 10.0f, D_0071B580);
        who->vt->hit(who, self, where, &contact);
        return;
    }
    if (func_0037A8AC(who) || self->lasting()) {
        if (func_0037A8AC(who) && !self->isState(Name(D_0071B1C0))) {
            self->active = true;
            self->count++;
        }
        func_003787E8(self->states, who, event, data);
        func_003787E8(self->extra_states, who, event, data);
    }
    if (func_0037A8AC(who))
        func_00375E28((List *)self->list, Name(D_0071B628));
}
