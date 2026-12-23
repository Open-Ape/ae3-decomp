#include "game/entity/SaruCar2Entity.h"
#include "m2c_ee_packed.h"

/* matching device: test the packed comparison in the low 64 bits. */
static inline s32 equalZero(s128 v)
{
    u64 inv = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(v, 0));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(inv));
    return result;
}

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
extern const char D_007198A0[], SaruCar2Entity_vtable[], D_006A3298[];
extern f32 D_007198B0;
extern Name D_00719820, D_00719840, D_00719860, D_00719880;
extern s32 D_006999C4;
extern u8 *D_006999C0;
void Entity_construct_base(SaruCar2Entity *, const char *, s32, const Name *, s32);
void func_00377FA4(Emitter *);
void func_00441F40(Matrix *);
void func_005EA28C(SaruCar2EntityWheel *);
void ControlTowerEntity_construct(void *);
void func_005CDDF8(void *, SaruCar2Entity **);
void func_00377EF0(Emitter *, SaruCar2Entity *);
void func_00377E50(Emitter *, const Name *, s32);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(Path **, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_0047DAE4(Matrix *, s128);
Matrix *func_00359E74(Matrix *, s128);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00379864(Pose *);
void func_0037E7A8(Config *, SaruCar2Entity *);
void func_0037F5DC(Model *, Config *);
void func_005DEFEC(Models *, Model **);
s128 *func_00462128(Points *, s128 *, s128 *);
s128 func_005EB1C8(SaruCar2Entity *, f32);
void func_00462EF0(Points *, const s128 *);
void func_005EB5D8(SaruCar2Entity *);
void *func_0037F3E4(Model *);
void *func_00268AA4(void *);
s32 func_00256444(void *, const Name &);
void func_005EA2F4(SaruCar2Entity *, const Name &);
}

static inline bool noTransmitter(const SaruCar2Entity *self) { return equalZero(self->settings.transmitterName.lo) && equalZero(self->settings.transmitterName.hi); }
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
    *(s128 *)&self->position = *(s128 *)&self->drawPosition = (s128)p;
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
    func_00377FA4(emitter);
    func_00441F40(&w.transform);
    identity(w.transform);
    *(Matrix *)self->transform = w.transform;
    *(s128 *)&self->drawPosition = (s128)basis;
    *(s128 *)&self->velocity = (s128)basis;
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
        func_005EA28C(entry++);
    } while (i != -1);
    /* matching device: retain the emitter pointer in s2 across entry initialization. */
    asm("" : : "r"(emitter));

    *(s128 *)&self->lastPosition = (s128)basis;
    *(s128 *)&self->movement = (s128)basis;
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
    self->target.vtable = D_006A3298;
    *(s128 *)&self->target.f10 = 0;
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
    func_005CDDF8(D_006999C0 + 0x58, &w.owner);
    func_00377EF0(emitter, self);
    Name *effect = (Name *)&self->settings.transmitterName;
    if (!noTransmitter(self)) {
        ((Emitter *)self->transmitter)->enabled = 1;
        func_00377E50(emitter, effect, 1);
    }

    f32 t = 0.0f;
    s32 id = func_0025F14C(func_0025F0CC(), (const Name *)&settings->path);
    Path **handle = (Path **)::operator new(sizeof(Path *));
    func_0025F5DC(handle, id);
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
    s128 rotation = func_0044BD3C(w.frame.x, w.frame.y, w.frame.z, w.frame.w);
    func_00441F40(&w.rotation);
    w.translation = *func_0047DAE4(&w.rotation, position);
    func_00441F40(&w.temp);
    w.rotation = *func_00359E74(&w.temp, rotation);
    func_00441F40(&w.transform);
    func_00441F70(&w.transform, &w.translation, &w.rotation);
    setTransform(self, w.transform);

    func_00379864(&w.pose);
    func_0037E7A8(&w.config, self);
    w.config.pose = w.pose;
    w.config.first = (Name &)self->settings.model;
    w.config.second = (Name &)self->settings.animation;
    Model *model = new Model;
    func_0037F5DC(model, &w.config);
    *modelSlot = model;
    func_005DEFEC((Models *)&self->modelsBegin, modelSlot);
    /* matching device: keep s7 live until the range erase. */
    asm("" : : "r"(points));
    s128 *last = (s128 *)self->pointsEnd;
    func_00462128(points, (s128 *)self->pointsBegin, last);
    while (t < length(self)) {
        w.point = func_005EB1C8(self, t);
        func_00462EF0(points, &w.point);
        t += 0.2f;
    }

    func_005EB5D8(self);
    self->bones = func_00268AA4(func_0037F3E4((Model *)self->model));
    w.config.first = D_00719820;
    self->lampMark = func_00256444(self->bones, w.config.first);
    w.config.second = D_00719840;
    func_005EA2F4(self, w.config.second);
    self->fBAC = self->settings.f118;
    void *parts = func_00268AA4(func_0037F3E4((Model *)self->model));
    w.config.second = D_00719860;
    self->leftMark = func_00256444(parts, w.config.second);
    w.config.second = D_00719880;
    self->rightMark = func_00256444(parts, w.config.second);
    ++D_006999C4;
}
