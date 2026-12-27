/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/PersonalPhoneEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name;
extern "C" void Octaword_fromText(Name *, const char *) throw();
struct Name {
    u128 lo, hi;
    Name() {}
    Name(const char *text) { Octaword_fromText(this, text); }
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");
struct Params { Name model, clip; u128 spare; Entry entry; u8 tail[16]; };
struct Child;
/* matching device: caller types; the matched definition is "void EntityModel_construct(PersonalPhoneEntity *self, Params *p)". */
extern "C" void EntityModel_construct(Child *, const Params &) throw();
struct Child {
    u8 data[0xE0];
    Child(const Params &params) { EntityModel_construct(this, params); }
};
extern "C" {
extern const char D_0071A330[], PersonalPhoneEntity_vtable[], PersonalPhoneEvent_vtable[], D_0071A340[], D_0071A350[],
                  D_0071A360[], D_0071A370[], D_0071A380[], D_0071A398[], D_0071A3B0[],
                  D_0071A3C8[], D_0071A3E8[], D_0071A3F8[], D_0071A408[];
extern Name D_007451E0, D_007451C0, D_00745180, D_007451A0;
extern u8 gameRandom[];
extern void *D_00699A00;
extern s32 D_006999C8, D_006999CC, D_006999D0;
extern f32 D_006999E4, D_006999E8, D_006999D4, D_006999D8, D_006999DC;
void Entity_construct_base(PersonalPhoneEntity *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
Entry EntityTransform_constructFromName(const Name &, s32);
void boss_HitHistory_construct(void *);
void PersonalPhoneEntitySettings_construct(void *);
/* matching device: caller types; the matched definition is "s128 *phone_create(s32 arg0)". */
void *phone_create(const PersonalPhoneEntitySettings *);
f32 Random_float(void *, f32, f32);
/* matching device: caller types; the matched definition is "s32 TrapConfig_getInteger(s32 arg0, s32 arg1)". */
s32 TrapConfig_getInteger(void *, const char *);
/* matching device: caller types; the matched definition is "f32 TrapConfig_getNumber(s32 arg0, M2C_UNK *arg1)". */
f32 TrapConfig_getNumber(void *, const char *);
void EntityModelSettings_construct(Params *, PersonalPhoneEntity *);
/* matching device: caller types; the matched definition is "void EntityModel_construct(PersonalPhoneEntity *self, Params *p)". */
void EntityModel_construct(Child *, const Params &) throw();
/* matching device: caller types; the matched definition is "void vector_pushBack_EntityModel(vector *v, const _Tp &__x)". */
void vector_pushBack_EntityModel(void *, Child **);
/* matching device: caller types; the matched definition is "void EntityModel_playMotion(Owner *self, const Name *name, f32 scale)". */
void EntityModel_playMotion(void *, const Name &, f32);
/* matching device: caller types; the matched definition is "void EntityModel_addShadow(void **arg0, void *arg1)". */
void EntityModel_addShadow(void *, const Name &);
/* matching device: caller types; the matched definition is "M2C_UNK *getGameValues(void)". */
void *getGameValues();
/* matching device: caller types; the matched definition is "s32 Variables_getNumber(void *table, const QuadwordPair *key)". */
s32 Variables_getNumber(void *, PersonalPhoneEntitySettings *);
}

/* matching device: every comparison is expanded in place. */
static inline s32 isKind(PersonalPhoneEntity *self, const char *text) __attribute__((always_inline));
static inline s32 isKind(PersonalPhoneEntity *self, const char *text)
{
    Name name(text);
    s32 equal = 0;
    if (sameName(self->settings.kind.lo, name.lo))
        equal = sameName(self->settings.kind.hi, name.hi) != 0;
    return equal;
}

/* The original reads the result before it is set when the settings name neither of the two sorts. */
static inline s32 kind(PersonalPhoneEntity *self)
{
    s32 result;
    if (isKind(self, D_0071A3E8))
        result = 1;
    else if (isKind(self, D_0071A3F8))
        result = 0;
    return result;
}

extern "C" void PersonalPhoneEntity_construct(PersonalPhoneEntity *self, const PersonalPhoneEntitySettings *settings)
{
    /* matching device: unused quadword that keeps the parameters at their stack position. */
    u128 spare[1];
    Params params;
    Entity_construct_base(self, D_0071A330, 0x550, settings, 5);
    *(const char **)self = PersonalPhoneEntity_vtable;
    self->settings = *settings;
    self->modelsBegin = 0;
    self->modelsEnd = 0;
    self->modelsLimit = 0;
    EntityTransform_construct((Entry *)&self->transform);
    self->f164 = self->f160 = 1;
    self->hit = false;
    boss_HitHistory_construct(&self->hits);
    self->f400 = PersonalPhoneEvent_vtable;
    PersonalPhoneEntitySettings_construct(self->f410);
    self->f490 = phone_create(settings);
    self->hitPoint = basis;
    self->hitAxis = basis;
    self->f4C0 = 0;
    self->f4C4 = 0;
    self->f4E8 = 0;
    self->f4EC = 0;
    self->hitPower = 1;
    self->f4F8 = 0;
    self->f4FC = 0;
    self->f500 = basis;
    self->f510 = false;
    self->f511 = false;
    self->f514 = 0;
    self->f518 = 0;
    *(s32 *)&self->hitTime = 0;
    self->f524 = 0;
    self->inView = false;
    self->f52C = 0;
    self->f530 = 0;
    self->updates = 0;
    self->push = basis;
    self->f4E0 = 0;
    *(s32 *)&self->speed = 0;
    self->f4F0 = Random_float(gameRandom, self->f4C0, 6.283185482f);
    self->f520 = 100;
    D_006999C8 = TrapConfig_getInteger(D_00699A00, D_0071A340);
    D_006999CC = TrapConfig_getInteger(D_00699A00, D_0071A350);
    D_006999D0 = TrapConfig_getInteger(D_00699A00, D_0071A360);
    D_006999E4 = TrapConfig_getNumber(D_00699A00, D_0071A370);
    D_006999E8 = TrapConfig_getNumber(D_00699A00, D_0071A380);
    D_006999D4 = TrapConfig_getNumber(D_00699A00, D_0071A398);
    D_006999D8 = TrapConfig_getNumber(D_00699A00, D_0071A3B0);
    D_006999DC = TrapConfig_getNumber(D_00699A00, D_0071A3C8);
    EntityModelSettings_construct(&params, self);
    self->home = params.entry.pos = EntityTransform_constructFromName(Name((Name &)self->settings.place), 1).pos;
    if (kind(self) == 0) {
        params.model = D_007451E0;
        params.clip = D_007451C0;
    } else if (kind(self) == 1) {
        params.model = D_00745180;
        params.clip = D_007451A0;
    }
    Child **slot = (Child **)&self->model;
    self->model = new Child(params);
    vector_pushBack_EntityModel(&self->modelsBegin, slot);
    EntityModel_playMotion((Child *)self->model, Name(params.clip), 3.5f);
    EntityModel_addShadow((Child *)self->model, Name(D_0071A408));
    if (kind(self) == 1 && (u8)Variables_getNumber(getGameValues(), &self->settings))
        self->f510 = true;
}
