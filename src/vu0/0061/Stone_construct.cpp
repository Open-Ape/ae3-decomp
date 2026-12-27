/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/Stone.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
typedef simd::Octaword Name;
struct Matrix { s128 x, y, z, w; };
struct Entry { s128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

typedef StoneSettings Settings;
struct Path { f32 (**vt)(Path *); };
struct Pool { u8 pad[8]; s32 refs; u8 data[1]; };
struct Params {
    Name model, clip;
    u8 pad[16];
    Entry transform;
    u8 tail[16];
};
extern "C" {
extern const char D_0071CAA0[], Stone_vtable[], StoneTrigger_vtable[], D_0071CAA8[];
extern Pool D_00772900;
void Entity_construct_base(Stone *, const char *, s32, const void *, s32);
void EntityTransform_construct(Entry *);
void Timer_set(f32 *, f32);
void EntityTransform_constructFromName(Entry *, const Name &, s32);
void allocator_destruct_Char(void *);
void RequestFlag_construct(void *, s32);
void *getMotionTable();
s32 MotionTable_find(void *, const Name *);
void I3dMotionHandle_construct(Path **, s32);
void Stone_samplePath(Entry *, Stone *, f32);
void EntityModelSettings_construct(Params *, Stone *);
void EntityModel_construct(void *, Params *);
void EntityModel_noteCreator(void *, const char *);
void vector_pushBack_EntityModel(StoneParts *, void **);
}

static inline bool PathEmpty(Stone *self, s32 low) { return low && emptyName(self->settings.path.hi); }
static inline bool StartEmpty(Stone *self)
{
    return emptyName(self->settings.start.lo) && emptyName(self->settings.start.hi);
}
static inline void Set(f32 &t, f32 v) { t = v; }
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Add(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 Sub(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline s128 WithY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}
static inline s128 Normalize(s128 v)
{
    /* The squared length and the result share one variable. */
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, t);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(basis, 8, r, 1)), r);
    return (s128)r;
}

extern "C" void Stone_construct(Stone *self, const Settings *settings)
{
    Name scratch;
    u8 alloc[16];
    Entry sample, work;
    union { Params params; Name key; } arg;
    f32 time;
    Entity_construct_base(self, D_0071CAA0, 0x3A0, settings, 5);
    *(const char **)self = Stone_vtable;
    self->settings = *settings;
    /* matching device: form both member addresses before the field stores. */
    StoneParts *parts = &self->parts;
    void **obj = &self->body;
    self->parts.begin = 0;
    self->parts.end = 0;
    self->parts.limit = 0;
    self->moreParts.begin = 0;
    self->moreParts.end = 0;
    self->moreParts.limit = 0;
    self->trigger.vtable = (const TriggerPartMethods *)StoneTrigger_vtable;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    Set(self->trigger.value, 0);
    self->trigger.next = false;
    self->path = 0;
    self->body = 0;
    self->state = 0;
    self->grounded = false;
    self->ground = (s128)basis;
    ++D_00772900.refs;
    self->label = D_00772900.data;
    allocator_destruct_Char(alloc);
    RequestFlag_construct(self->pushRequest, 0);
    self->playerPosition = basis;
    self->pushed = false;
    self->frames = 0;
    self->direction = Pack(1, 0, 0, 1);
    Timer_set(&self->pathTime, 0);
    self->stateFrames = 0;
    self->moved = true;
    Timer_set(&self->moveTime, 0);
    self->betweenPlaces = false;
    EntityTransform_construct((Entry *)&self->start);
    EntityTransform_construct((Entry *)&self->end);
    EntityTransform_construct((Entry *)&self->fallStop);
    self->placeState = 0;
    Timer_set(&self->idleTime, 0);
    Timer_set(&self->fallTime, 0);
    self->steps = 0;
    self->sign = 1;
    self->touched = false;
    self->sound = 0;
    s32 low;
    /* matching device: test the first half of the path name before the last store to y. */
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(nameDifference(self->settings.path.lo, 0)), "m"(self->f390));
    self->atEnd = false;
    self->time = 0;
    self->f390 = 0;
    if (!PathEmpty(self, low)) {
        int id = MotionTable_find(getMotionTable(), &settings->path);
        Path **path = (Path **)::operator new(4);
        I3dMotionHandle_construct(path, id);
        self->path = path;
        Stone_samplePath(&sample, self, (*path)->vt[6](*path));
        s128 end = sample.pos;
        Stone_samplePath(&work, self, 0);
        self->direction = Normalize(WithY(Sub(end, work.pos), 0.0f));
    }
    Timer_set(&time, self->settings.startTime);
    self->pathTime = time;
    EntityModelSettings_construct(&arg.params, self);
    Stone_samplePath(&work, self, self->pathTime);
    arg.params.transform = work;
    arg.params.transform.pos = Add(arg.params.transform.pos, Pack(0, self->settings.startHeight, 0, 0));
    arg.params.model = self->settings.model;
    arg.params.clip = self->settings.animation;
    void *model = ::operator new(0xE0);
    EntityModel_construct(model, &arg.params);
    self->body = model;
    EntityModel_noteCreator(model, D_0071CAA8);
    bool named = !StartEmpty(self);
    if (named) {
        arg.key = self->settings.start;
        EntityTransform_constructFromName(&work, arg.key, 1);
        (Entry &)self->start = work;
        arg.key = self->settings.end;
        EntityTransform_constructFromName(&work, arg.key, 1);
        (Entry &)self->end = work;
        arg.key = self->settings.fallStop;
        EntityTransform_constructFromName(&work, arg.key, 1);
        (Entry &)self->fallStop = work;
        self->betweenPlaces = true;
    }
    vector_pushBack_EntityModel(parts, obj);
}
