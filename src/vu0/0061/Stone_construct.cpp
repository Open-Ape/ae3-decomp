/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/Stone.h"
#include "m2c_ee_packed.h"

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
extern const char D_0071CAA0[], Stone_vtable[], D_006B6F00[], D_0071CAA8[];
extern Pool D_00772900;
void Entity_construct_base(Stone *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_00379B9C(Entry *, const Name &, s32);
void func_00626C70(void *);
void func_0037A778(void *, s32);
void *func_0025F0CC();
s32 func_0025F14C(void *, const Name *);
void func_0025F5DC(Path **, s32);
void func_00613718(Entry *, Stone *, f32);
void func_0037E7A8(Params *, Stone *);
void func_0037F5DC(void *, Params *);
void func_0037E84C(void *, const char *);
void func_005DEFEC(StoneParts *, void **);
}
static inline u64 Unequal(s128 a, s128 b) { return ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b)); }
static inline s32 Equal(s128 a, s128 b)
{
    s32 result;
    /* matching device: reduce the packed mask in a general purpose register. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(Unequal(a, b)));
    return result;
}

static inline bool PathEmpty(Stone *self, s32 low) { return low && Equal(self->settings.path.hi, 0); }
static inline bool StartEmpty(Stone *self)
{
    return Equal(self->settings.start.lo, 0) && Equal(self->settings.start.hi, 0);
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
    self->trigger.vtable = D_006B6F00;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    Set(self->trigger.time, 0);
    self->trigger.next = false;
    self->path = 0;
    self->body = 0;
    self->state = 0;
    self->grounded = false;
    (s128 &)self->ground = (s128)basis;
    ++D_00772900.refs;
    self->label = D_00772900.data;
    func_00626C70(alloc);
    func_0037A778(self->pushRequest, 0);
    (s128 &)self->playerPosition = (s128)basis;
    self->pushed = false;
    self->frames = 0;
    (s128 &)self->direction = Pack(1, 0, 0, 1);
    Timer_set(&self->pathTime, 0);
    self->stateFrames = 0;
    self->moved = true;
    Timer_set(&self->moveTime, 0);
    self->betweenPlaces = false;
    func_00379864((Entry *)&self->start);
    func_00379864((Entry *)&self->end);
    func_00379864((Entry *)&self->fallStop);
    self->placeState = 0;
    Timer_set(&self->idleTime, 0);
    Timer_set(&self->fallTime, 0);
    self->steps = 0;
    self->sign = 1;
    self->touched = false;
    self->sound = 0;
    s32 low;
    /* matching device: test the first half of the path name before the last store to y. */
    asm("sltiu %0,%1,1" : "=r"(low) : "r"(Unequal(self->settings.path.lo, 0)), "m"(self->f390));
    self->atEnd = false;
    self->time = 0;
    self->f390 = 0;
    if (!PathEmpty(self, low)) {
        int id = func_0025F14C(func_0025F0CC(), &settings->path);
        Path **path = (Path **)::operator new(4);
        func_0025F5DC(path, id);
        self->path = path;
        func_00613718(&sample, self, (*path)->vt[6](*path));
        s128 end = sample.pos;
        func_00613718(&work, self, 0);
        (s128 &)self->direction = Normalize(WithY(Sub(end, work.pos), 0.0f));
    }
    Timer_set(&time, self->settings.startTime);
    self->pathTime = time;
    func_0037E7A8(&arg.params, self);
    func_00613718(&work, self, self->pathTime);
    arg.params.transform = work;
    arg.params.transform.pos = Add(arg.params.transform.pos, Pack(0, self->settings.startHeight, 0, 0));
    arg.params.model = self->settings.model;
    arg.params.clip = self->settings.animation;
    void *model = ::operator new(0xE0);
    func_0037F5DC(model, &arg.params);
    self->body = model;
    func_0037E84C(model, D_0071CAA8);
    bool named = !StartEmpty(self);
    if (named) {
        arg.key = self->settings.start;
        func_00379B9C(&work, arg.key, 1);
        (Entry &)self->start = work;
        arg.key = self->settings.end;
        func_00379B9C(&work, arg.key, 1);
        (Entry &)self->end = work;
        arg.key = self->settings.fallStop;
        func_00379B9C(&work, arg.key, 1);
        (Entry &)self->fallStop = work;
        self->betweenPlaces = true;
    }
    func_005DEFEC(parts, obj);
}
