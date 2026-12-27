#include "game/entity/SaruCar2Entity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* matching device: -mvu0-use-vf1-vf31 enables the basis vector and matrix operations. */
typedef float Vec __attribute__((vector_size(16)));
register Vec basis asm("vf0");

/* Layout inferred from the model initialization, path calls and four 0x210-byte entries. */
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct Pose { s128 rows[7]; };
struct Config { Name first, second; s128 pad; Pose pose; s128 tail; };
struct Model { u8 data[0xE0]; };
struct Frame { s128 pos; f32 x, y, z, w; s128 other; };
struct Path;
struct Methods {
    void *slots[6];
    f32 (*duration)(Path *);
    void (*sample)(Path *, Frame *, s32, f32);
};
struct Path { Methods *vt; };
struct Emitter { u8 pad[3], enabled, rest[0x7C]; };
struct Models { Model **first, **last, **end; };
struct Points { s128 *first, *last, *end; };

struct Work {
    s128 pad;
    Matrix transform;
    s128 pad50;
    Frame frame;
    s128 pos;
    Matrix translation, rotation, temp;
    Pose pose;
    Config config;
    SaruCar2Entity *owner;
    s128 point;
};
extern "C" {
extern const char D_007198A0[], SaruCar2Entity_vtable[], boss_ColorFlashBase_vtable[];
extern f32 D_007198B0;
extern Name D_00719820, D_00719840, D_00719860, D_00719880;
extern s32 D_006999C4;
extern u8 *D_006999C0;
void Entity_construct_base(SaruCar2Entity *, const char *, s32, const Name *, s32);
void InfTransmitter_construct(Emitter *);
void Matrix_construct(Matrix *);
void SaruCar2EntityWheel_construct(SaruCar2EntityWheel *);
void ControlTowerEntity_construct(void *);
void vector_pushBack_Entity(void *, SaruCar2Entity **);
void InfTransmitter_setOwner(Emitter *, SaruCar2Entity *);
void InfTransmitter_setMonkey(Emitter *, const Name *, s32);
void *getMotionTable();
s32 MotionTable_find(void *, const Name *);
void I3dMotionHandle_construct(Path **, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
Matrix *Matrix_makeTranslation(Matrix *, s128);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void EntityTransform_construct(Pose *);
void EntityModelSettings_construct(Config *, SaruCar2Entity *);
void EntityModel_construct(Model *, Config *);
void vector_pushBack_EntityModel(Models *, Model **);
s128 *std_vector_Vector_erase(Points *, s128 *, s128 *);
s128 SaruCar2Entity_getPathPosition(SaruCar2Entity *, f32);
void std_vector_Vector_pushBack(Points *, const s128 *);
void SaruCar2Entity_findWheelMarks(SaruCar2Entity *);
void *EntityModel_getModel(Model *);
void *Model_getMarks(void *);
s32 LocatorSet_find(void *, const Name &);
void SaruCar2Entity_setLampColor(SaruCar2Entity *, const Name &);
}

static inline bool noTransmitter(const SaruCar2Entity *self) { return emptyName(self->settings.transmitterName.lo) && emptyName(self->settings.transmitterName.hi); }
static inline Path **pathOf(const SaruCar2Entity *self) { return (Path **)self->path; }
static inline f32 length(const SaruCar2Entity *self) { return (*pathOf(self))->vt->duration(*pathOf(self)); }

static inline void identity(Matrix &m)
{
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)basis));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
}

static inline f32 wrap(f32 t, f32 length)
{
    f32 periods = t / length;
    /* matching device: use the EE rounding mode without transferring to an integer register. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(periods));
    return t - periods * length;
}

static inline void setTransform(SaruCar2Entity *self, const Matrix &m)
{
    /* matching device: keep the four rows in vf2 through vf5 while vf1 receives the result. */
    register Vec x asm("vf2") = (Vec)m.x;
    register Vec y asm("vf3") = (Vec)m.y;
    register Vec z asm("vf4") = (Vec)m.z;
    register Vec w asm("vf5") = (Vec)m.w;
    Vec p;
    p = __builtin_mips5900_vmulbc(15, x, basis, 1, x);
    p = __builtin_mips5900_vmaddbc(15, p, y, basis, 2, p);
    p = __builtin_mips5900_vmaddbc(15, p, z, basis, 4, p);
    p = __builtin_mips5900_vmaddbc(15, p, w, basis, 8, p);

    ((Matrix *)self->transform)->x = (s128)x;
    ((Matrix *)self->transform)->y = (s128)y;
    ((Matrix *)self->transform)->z = (s128)z;
    self->position = self->drawPosition = (s128)p;
    ((Matrix *)self->transform)->w = (s128)w;

}

extern "C" void SaruCar2Entity_construct(SaruCar2Entity *self, const SaruCar2EntitySettings *settings)
{
    Work w;
    Entity_construct_base(self, D_007198A0, sizeof(SaruCar2Entity), (const Name *)&settings->name, 5);
    *(const char **)self = SaruCar2Entity_vtable;
    self->settings = *settings;
    self->modelsBegin = 0;
    self->modelsEnd = 0;
    self->modelsLimit = 0;
    Emitter *emitter = (Emitter *)self->transmitter;
    InfTransmitter_construct(emitter);
    Matrix_construct(&w.transform);
    identity(w.transform);
    *(Matrix *)self->transform = w.transform;
    self->drawPosition = basis;
    self->velocity = basis;
    self->groundKnown = 0;
    self->pointsBegin = 0;
    self->pointsEnd = 0;
    self->pointsLimit = 0;
    self->f2D0 = 0;
    self->f2D8 = 0;
    self->f2DC = 0;
    self->f2E0 = 0;
    self->f2E4 = 0;
    *(s32 *)&self->yaw = 0;
    self->f2EC = 0;

    SaruCar2EntityWheel *entry = self->wheels;
    s32 i = 3;
    do {
        --i;
        SaruCar2EntityWheel_construct(entry++);
    } while (i != -1);
    /* matching device: retain the emitter pointer in s2 across entry initialization. */
    asm("" : : "r"(emitter));

    self->lastPosition.quad = (s128)basis;
    self->movement.quad = (s128)basis;
    *(s32 *)&self->speed = 0;
    /* The entry loop ends with the invalid index used by all four selectors. */
    self->fB5C = i;
    self->fB5E = i;
    self->fB60 = 0;
    self->fB70.lo = 0;
    self->fB70.hi = 0;
    *(s32 *)&self->hitTime = 0;
    self->hit = 0;
    self->fB98 = 0;
    *(s32 *)&self->hitTurn = 0;
    self->fBA0 = 0;
    self->hitShape = 0;
    self->updates = 0;
    self->target.vtable = boss_ColorFlashBase_vtable;
    self->target.f10 = 0;
    self->target.f20 = 0;
    self->target.f24 = 1;
    self->target.f28 = 1.0f;
    self->target.f2C = 1.0f;
    self->target.f30 = 0;
    self->target.f34 = 0;
    self->fBF0 = 0;
    self->fBF2 = i;
    self->fBF4 = i;
    self->fBF8 = 1.0f;

    s32 *counter = self->fBFC;
    s32 j = 1;
    do {
        *counter++ = 0;
        --j;
    } while (j != -1);
    self->f2D4 = D_007198B0;
    self->active = 1;
    self->fC08 = 0;
    self->fC0C = 1;
    self->fC10 = 0;
    self->fC20 = 0;
    self->fC24[0] = -1;
    self->fC24[1] = -1;
    self->fC24[2] = -1;
    self->fC24[3] = -1;

    if (!D_006999C4)
        ControlTowerEntity_construct(::operator new(0x90));
    w.owner = self;
    vector_pushBack_Entity(D_006999C0 + 0x58, &w.owner);
    InfTransmitter_setOwner(emitter, self);
    Name *effect = (Name *)&self->settings.transmitterName;
    if (!noTransmitter(self)) {
        ((Emitter *)self->transmitter)->enabled = 1;
        InfTransmitter_setMonkey(emitter, effect, 1);
    }

    f32 t = 0.0f;
    s32 id = MotionTable_find(getMotionTable(), (const Name *)&settings->path);
    Path **handle = (Path **)::operator new(sizeof(Path *));
    I3dMotionHandle_construct(handle, id);
    Model **modelSlot = (Model **)&self->model;
    /* matching device: keep the sampling time in f21 across handle construction. */
    asm("" : "+f"(t) : : "memory");
    self->path = handle;
    self->pathTime = self->settings.start;
    self->f1B0 = 0;
    /* matching device: retain the point list in s7 across the path and model calls. */
    register Points *points asm("s7") = (Points *)&self->pointsBegin;
    self->duration = length(self);
    f32 time = wrap(self->pathTime, length(self));
    Path *path = *pathOf(self);
    path->vt->sample(path, &w.frame, 0x111, time);
    s128 position = w.frame.pos;
    w.pos = position;
    s128 rotation = simd_Vector_make(w.frame.x, w.frame.y, w.frame.z, w.frame.w);
    Matrix_construct(&w.rotation);
    w.translation = *Matrix_makeTranslation(&w.rotation, position);
    Matrix_construct(&w.temp);
    w.rotation = *Matrix_fromQuaternion(&w.temp, rotation);
    Matrix_construct(&w.transform);
    Matrix_multiply(&w.transform, &w.translation, &w.rotation);
    setTransform(self, w.transform);

    EntityTransform_construct(&w.pose);
    EntityModelSettings_construct(&w.config, self);
    w.config.pose = w.pose;
    w.config.first = (Name &)self->settings.model;
    w.config.second = (Name &)self->settings.animation;
    Model *model = new Model;
    EntityModel_construct(model, &w.config);
    *modelSlot = model;
    vector_pushBack_EntityModel((Models *)&self->modelsBegin, modelSlot);
    /* matching device: keep s7 live until the range erase. */
    asm("" : : "r"(points));
    s128 *last = (s128 *)self->pointsEnd;
    std_vector_Vector_erase(points, (s128 *)self->pointsBegin, last);
    while (t < length(self)) {
        w.point = SaruCar2Entity_getPathPosition(self, t);
        std_vector_Vector_pushBack(points, &w.point);
        t += 0.2f;
    }

    SaruCar2Entity_findWheelMarks(self);
    self->bones = Model_getMarks(EntityModel_getModel((Model *)self->model));
    w.config.first = D_00719820;
    self->lampMark = LocatorSet_find(self->bones, w.config.first);
    w.config.second = D_00719840;
    SaruCar2Entity_setLampColor(self, w.config.second);
    self->fBAC = self->settings.f118;
    void *parts = Model_getMarks(EntityModel_getModel((Model *)self->model));
    w.config.second = D_00719860;
    self->leftMark = LocatorSet_find(parts, w.config.second);
    w.config.second = D_00719880;
    self->rightMark = LocatorSet_find(parts, w.config.second);
    ++D_006999C4;
}
