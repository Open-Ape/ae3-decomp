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
struct Models { Model **first, **last, **end; };
struct Settings {
    Name first, second, model, part, path;
    u8 padA0[0x20];
    f32 start;
    u8 padC4[12];
    Name effect;
    u8 padF0[0x28];
    s32 value;
    u8 pad11C[0x24];
};
struct Frame { s128 pos; f32 x, y, z, w; s128 other; };
struct Path;
struct Methods {
    void *slots[6];
    f32 (*duration)(Path *);
    void (*sample)(Path *, Frame *, s32, f32);
};
struct Path { Methods *vt; };
struct Entry { u8 data[0x210]; };
struct Target { const char *vt; s128 data; s32 index, enabled; f32 x, y; s32 a, b; };
struct Emitter { u8 pad[3], enabled, rest[0x7C]; };
struct Points { s128 *first, *last, *end; };
struct Self {
    const char *vt;
    u8 pad[0x2C];
    s128 pos;
    u8 pad40[0x20];
    Settings settings;
    Models models;
    f32 start;
    s32 elapsed;
    Path **path;
    Model *model;
    s32 pad1BC;
    Emitter emitter;
    Matrix transform;
    f32 duration;
    u8 pad284[0x1C];
    s128 origin, direction;
    u8 active;
    Points points;
    s32 index;
    f32 time;
    s32 fields[6];
    Entry entries[4];
    s128 from, to;
    s32 state;
    void *parts;
    s32 id;
    s16 left, right;
    s32 count;
    Name name;
    s32 mode;
    u8 flag;
    s32 values[5], value;
    Target target;
    u8 ready;
    s16 current, previous;
    f32 scale;
    s32 counters[2];
    bool first;
    s32 firstTime;
    bool second;
    s32 secondTime;
    s32 padC14, idA, idB, next;
    s16 indices[4];

    bool noEffect() const { return equalZero(settings.effect.lo) && equalZero(settings.effect.hi); }
    f32 length() const { return (*path)->vt->duration(*path); }
};

struct Work {
    s128 pad;
    Matrix transform;
    s128 pad50;
    Frame frame;
    s128 pos;
    Matrix translation, rotation, temp;
    Pose pose;
    Config config;
    Self *owner;
    s128 point;
};
extern "C" {
extern const char D_007198A0[], D_006B5890[], D_006A3298[];
extern f32 D_007198B0;
extern Name D_00719820, D_00719840, D_00719860, D_00719880;
extern s32 D_006999C4;
extern u8 *D_006999C0;
void func_0020AE70(Self *, const char *, s32, const Name *, s32);
void func_00377FA4(Emitter *);
void func_00441F40(Matrix *);
void func_005EA28C(Entry *);
void func_005EA210(void *);
void func_005CDDF8(void *, Self **);
void func_00377EF0(Emitter *, Self *);
void func_00377E50(Emitter *, const Name *, s32);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(Path **, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_0047DAE4(Matrix *, s128);
Matrix *func_00359E74(Matrix *, s128);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00379864(Pose *);
void func_0037E7A8(Config *, Self *);
void func_0037F5DC(Model *, Config *);
void func_005DEFEC(Models *, Model **);
s128 *func_00462128(Points *, s128 *, s128 *);
s128 func_005EB1C8(Self *, f32);
void func_00462EF0(Points *, const s128 *);
void func_005EB5D8(Self *);
void *func_0037F3E4(Model *);
void *func_00268AA4(void *);
s32 func_00256444(void *, const Name &);
void func_005EA2F4(Self *, const Name &);
}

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

static inline void setTransform(Self *self, const Matrix &m)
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

    self->transform.x = (s128)x;
    self->transform.y = (s128)y;
    self->transform.z = (s128)z;
    self->pos = self->origin = (s128)p;
    self->transform.w = (s128)w;

}

extern "C" void func_005E9B78(Self *self, const Settings *settings)
{
    Work w;
    func_0020AE70(self, D_007198A0, sizeof(Self), &settings->second, 5);
    self->vt = D_006B5890;
    self->settings = *settings;
    self->models.first = 0;
    self->models.last = 0;
    self->models.end = 0;
    Emitter *emitter = &self->emitter;
    func_00377FA4(emitter);
    func_00441F40(&w.transform);
    identity(w.transform);
    self->transform = w.transform;
    self->origin = (s128)basis;
    self->direction = (s128)basis;
    self->active = 0;
    self->points.first = 0;
    self->points.last = 0;
    self->points.end = 0;
    self->index = 0;
    self->fields[0] = 0;
    self->fields[1] = 0;
    self->fields[2] = 0;
    self->fields[3] = 0;
    self->fields[4] = 0;
    self->fields[5] = 0;

    Entry *entry = self->entries;
    s32 i = 3;
    do {
        --i;
        func_005EA28C(entry++);
    } while (i != -1);
    /* matching device: retain the emitter pointer in s2 across entry initialization. */
    asm("" : : "r"(emitter));

    self->from = (s128)basis;
    self->to = (s128)basis;
    self->state = 0;
    /* The entry loop ends with the invalid index used by all four selectors. */
    self->left = i;
    self->right = i;
    self->count = 0;
    self->name.lo = 0;
    self->name.hi = 0;
    self->mode = 0;
    self->flag = 0;
    self->values[0] = 0;
    self->values[1] = 0;
    self->values[2] = 0;
    self->values[3] = 0;
    self->values[4] = 0;
    self->target.vt = D_006A3298;
    self->target.data = 0;
    self->target.index = 0;
    self->target.enabled = 1;
    self->target.x = 1.0f;
    self->target.y = 1.0f;
    self->target.a = 0;
    self->target.b = 0;
    self->ready = 0;
    self->current = i;
    self->previous = i;
    self->scale = 1.0f;

    s32 *counter = self->counters;
    s32 j = 1;
    do {
        *counter++ = 0;
        --j;
    } while (j != -1);
    self->time = D_007198B0;
    self->first = 1;
    self->firstTime = 0;
    self->second = 1;
    self->secondTime = 0;
    self->next = 0;
    self->indices[0] = -1;
    self->indices[1] = -1;
    self->indices[2] = -1;
    self->indices[3] = -1;

    if (!D_006999C4)
        func_005EA210(::operator new(0x90));
    w.owner = self;
    func_005CDDF8(D_006999C0 + 0x58, &w.owner);
    func_00377EF0(emitter, self);
    Name *effect = &self->settings.effect;
    if (!self->noEffect()) {
        self->emitter.enabled = 1;
        func_00377E50(emitter, effect, 1);
    }

    f32 t = 0.0f;
    s32 id = func_0025F14C(func_0025F0CC(), &settings->path);
    Path **handle = (Path **)::operator new(sizeof(Path *));
    func_0025F5DC(handle, id);
    Model **modelSlot = &self->model;
    /* matching device: keep the sampling time in f21 across handle construction. */
    asm("" : "+f"(t) : : "memory");
    self->path = handle;
    self->start = self->settings.start;
    self->elapsed = 0;
    /* matching device: retain the point list in s7 across the path and model calls. */
    register Points *points asm("s7") = &self->points;
    self->duration = self->length();
    f32 time = wrap(self->start, self->length());
    Path *path = *self->path;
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
    w.config.first = self->settings.model;
    w.config.second = self->settings.part;
    Model *model = new Model;
    func_0037F5DC(model, &w.config);
    *modelSlot = model;
    func_005DEFEC(&self->models, modelSlot);
    /* matching device: keep s7 live until the range erase. */
    asm("" : : "r"(points));
    s128 *last = self->points.last;
    func_00462128(points, self->points.first, last);
    while (t < self->length()) {
        w.point = func_005EB1C8(self, t);
        func_00462EF0(points, &w.point);
        t += 0.2f;
    }

    func_005EB5D8(self);
    self->parts = func_00268AA4(func_0037F3E4(self->model));
    w.config.first = D_00719820;
    self->id = func_00256444(self->parts, w.config.first);
    w.config.second = D_00719840;
    func_005EA2F4(self, w.config.second);
    self->value = self->settings.value;
    void *parts = func_00268AA4(func_0037F3E4(self->model));
    w.config.second = D_00719860;
    self->idA = func_00256444(parts, w.config.second);
    w.config.second = D_00719880;
    self->idB = func_00256444(parts, w.config.second);
    ++D_006999C4;
}
