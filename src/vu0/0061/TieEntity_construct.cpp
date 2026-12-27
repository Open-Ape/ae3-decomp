/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "game/entity/TieEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { s128 x, y, z, w; };
struct Entry { s128 pos, dir, scale; Matrix matrix; };
struct Model { u8 pad[0x30]; u8 unk30, unk31, unk32; };

typedef TieEntitySettings Settings;
struct TieEntityJoint {
    void *owner;
    TieEntityJoint *next;
    u8 pad8[8];
    s128 position;
    u8 pad20[0x10];
    bool placed;
    s128 previous;
    u8 pad50[0x20];

    void place(s128 p)
    {
        position = p;
        if (!placed) {
            previous = p;
            placed = true;
        }
    }
};
struct Place { u8 pad[0x20]; s128 position; };
static inline u32 size(TieEntity *self) { return self->joints.end - self->joints.begin; }

extern "C" {
extern const char D_0071CCB0[], D_0071CCB8[], D_0071CCC0[], D_0071CCC8[], D_0071CCD8[];
extern const char TieEntity_vtable[], TieTrigger_vtable[];
extern void *stagePlaceholders;
void Entity_construct_base(TieEntity *, const char *, u32, const Name *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void MessagePipe_construct(void *);
void boss_HitHistory_construct(void *);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void Matrix_construct(Matrix *);
void *getSceneManager();
/* matching device: the definition returns the name by value; an explicit result pointer shares one local name. */
void Octaword_fromText(Name *, const char *);
/* matching device: the definition returns a word; the result is passed on as a pointer. */
void *SceneManager_find(void *, const Name &);
Model *Scene_createModel(void *, const Name *, Matrix *, s32);
const Matrix *EntityTransform_makeUnscaledMatrix(Entry *);
s32 Model_setMatrix(Model *, const Matrix *);
void *getShapeFiles();
/* matching device: the definition uses words and returns one; the result is unused here. */
void ShapeFiles_applyTo(void *, const Name *, Model *);
void *getCollisionMeshes();
/* matching device: the definition declares only its first argument; the callers pass three. */
void CollisionMeshes_attachTo(void *, const Name *, Model *);
void *_Znwj(u32);
void TieEntityJoint_construct(TieEntityJoint *, TieEntity *, s32);
void vector_pushBack_TieEntityJoint(TieEntityJoints *, TieEntityJoint *const &);
void _ZSt20__throw_out_of_rangePKc(const char *);
void luaParam_setNamespaceFromEntity(TieEntity *);
/* matching device: the definition returns the name by value; an explicit result pointer shares one local name. */
void luaParam_getNameOrGivenName(Name *, const char *, const Name &);
/* matching device: the definition declares only the holder; the name is passed on to the lookup and the result is a pointer. */
Place *PlaceholderTable_find(void *, const Name *);
f32 luaParam_getNumber(const char *, f32);
}

static inline TieEntityJoint *&at(TieEntity *self, u32 i)
{
    if (i >= size(self))
        _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    return self->joints.begin[i];
}
static inline bool isEmpty(const Name &n) { return emptyName(n.lo) && emptyName(n.hi); }

static inline bool isSet(const Name &n) { return !isEmpty(n); }

static inline void identity(Matrix &m)
{
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.z = z;
    m.y = y;
}
/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 point(s128 p)
{
    /* matching device: supply the unit W lane using packed words. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}
static inline s128 Add(Vec a, Vec b) { b = __builtin_mips5900_vadd(15, a, b, b); return (s128)b; }

extern "C" void TieEntity_construct(TieEntity *self, const Settings *settings)
{
    /* matching device: keeps the lowest quadword of the frame unused. */
    u8 reserved[12];
    Entity_construct_base(self, D_0071CCB0, sizeof(TieEntity), &settings->name, 5);
    *(const void **)self = TieEntity_vtable;
    self->settings = *settings;
    self->model = 0;
    EntityTransform_construct((Entry *)&self->transform);
    Timer_set(&self->time, 0.0f);
    self->joints.begin = 0;
    self->joints.end = 0;
    self->joints.limit = 0;
    Timer_set(&self->hitTime, 0.0f);
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    self->trigger.value = 0.0f;
    self->trigger.next = false;
    self->trigger.vtable = (const TriggerPartMethods *)TieTrigger_vtable;
    MessagePipe_construct(self->messages);
    self->hasSensor = false;
    self->sensor = unit;
    self->sensorTime = 0.0f;
    self->forceRatio = 1.0f;
    boss_HitHistory_construct(&self->hits);
    for (s32 i = 0; i < 64; i++)
        self->bones[i] = -1;

    union { Entry entry; Matrix matrix; } work;
    Name key;
    Matrix scratch;
    key = self->settings.place;
    EntityTransform_constructFromName(&work.entry, key, 1);
    (Entry &)self->transform = work.entry;
    Matrix_construct(&scratch);
    identity(scratch);
    work.matrix = scratch;
    const Name *group = &self->settings.model;
    void *models = getSceneManager();
    Octaword_fromText(&key, D_0071CCB8);
    self->model = Scene_createModel(SceneManager_find(models, key), group, &work.matrix, 0);
    self->model->unk32 = false;
    self->model->unk30 = false;
    Model_setMatrix(self->model, EntityTransform_makeUnscaledMatrix((Entry *)&self->transform));
    ShapeFiles_applyTo(getShapeFiles(), group, self->model);
    CollisionMeshes_attachTo(getCollisionMeshes(), group, self->model);

    f32 y = 0.0f;
    for (s32 i = 0; i < self->settings.jointCount; i++) {
        TieEntityJoint *created = (TieEntityJoint *)_Znwj(sizeof(TieEntityJoint));
        TieEntityJoint_construct(created, self, i);
        TieEntityJoint *node = created;
        vector_pushBack_TieEntityJoint(&self->joints, node);
        if (i > 0)
            at(self, i - 1)->next = node;
        node->place(point(Add((Vec)((Entry &)self->transform).pos, (Vec)packLowFirst(0.0f, y, 0.0f, 1.0f))));
        y -= self->settings.jointLength;
    }
    luaParam_setNamespaceFromEntity(self);
    Name none;
    none.lo = 0;
    none.hi = 0;
    luaParam_getNameOrGivenName(&key, D_0071CCC8, none);
    if (isSet(key)) {
        Place *target = PlaceholderTable_find(stagePlaceholders, &key);
        if (target) {
            self->hasSensor = true;
            self->sensor = target->position;
        }
    }
    self->forceRatio = luaParam_getNumber(D_0071CCD8, self->forceRatio);
}
